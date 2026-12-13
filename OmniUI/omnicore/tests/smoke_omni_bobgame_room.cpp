// smoke_omni_bobgame_room.cpp
// Live two-client room smoke for the BQt native bridge C++ stack.
//
// Drives OmniBobGameSession.h over a real SChannel WebSocket transport against
// wss://ws.bobsgame.com — the same room flow as
// bobsgameweb/scripts/native-bridge-room-smoke.ts, but from the native code
// path so the codec/session layers are proven end-to-end, not just the wire
// format reimplemented in TypeScript.
//
// Transport notes: WinHTTP's WinHttpWebSocketCompleteUpgrade cannot complete a
// WebSocket upgrade against this server on the current Windows build
// (WinHttpReceiveResponse dies with ERROR_WINHTTP_INVALID_SERVER_RESPONSE on
// the valid 101). This file therefore does TLS via SChannel (SSPI) and owns
// the RFC 6455 handshake/framing directly. .NET ClientWebSocket and curl both
// complete the same handshake fine, so the endpoint is healthy.
//
// Windows-only. Build (w64devkit):
//   g++.exe -std=c++17 -Wall -Wextra -I <omnicore/include> -o smoke_room.exe
//       smoke_omni_bobgame_room.cpp -lws2_32 -lsecur32
//
// Flow (one-shot guards on every send):
//   A: setName BqtHost  -> createRoom "BqtNativeSmoke"
//   B: setName BqtGuest -> joinRoom <id>
//   A: frame {x:1,y:2,level:3} -> B opponentFrame
//   A: garbage 3              -> B garbage
//   both close. PASS when B saw opponentFrame + garbage.
//
// Creates one short-lived public room on the live server; it evaporates on
// disconnect. Scoped read-write on lobby state; no reportScore.

#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef SECURITY_WIN32
#define SECURITY_WIN32
#endif
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <security.h>
#include <sspi.h>
#include <schannel.h>

#include <atomic>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "OmniBobGameSession.h"

namespace {

constexpr int kPollTimeoutMs = 250;

void logf(const char* fmt, ...) {
	va_list args;
	va_start(args, fmt);
	std::vfprintf(stdout, fmt, args);
	va_end(args);
	std::fflush(stdout);
}

// ---------------------------------------------------------------------------
// SChannel + RFC 6455 WebSocket transport.
// ---------------------------------------------------------------------------

class SchannelWs {
public:
	~SchannelWs() { close(); }

	bool connect(const std::string& host, int port, const std::string& path) {
		host_ = host;

		WSADATA wsa{};
		if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return false;
		started_ = true;

		addrinfo hints{};
		hints.ai_family = AF_INET;
		hints.ai_socktype = SOCK_STREAM;
		hints.ai_protocol = IPPROTO_TCP;
		addrinfo* res = nullptr;
		char portStr[16];
		std::snprintf(portStr, sizeof(portStr), "%d", port);
		if (getaddrinfo(host.c_str(), portStr, &hints, &res) != 0 || !res) {
			logf("  getaddrinfo(%s) failed err=%d\n", host.c_str(), WSAGetLastError());
			return false;
		}
		sock_ = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
		if (sock_ == INVALID_SOCKET) {
			freeaddrinfo(res);
			return false;
		}
		if (::connect(sock_, res->ai_addr, (int)res->ai_addrlen) != 0) {
			logf("  tcp connect failed err=%d\n", WSAGetLastError());
			freeaddrinfo(res);
			return false;
		}
		freeaddrinfo(res);

		if (!tlsHandshake()) return false;
		if (!httpUpgrade(path)) return false;
		return true;
	}

	bool sendText(const std::string& text) {
		std::vector<unsigned char> frame;
		frame.push_back(0x81);  // FIN + TEXT
		const size_t n = text.size();
		if (n < 126) {
			frame.push_back((unsigned char)(0x80 | n));
		} else if (n <= 0xFFFF) {
			frame.push_back(0x80 | 126);
			frame.push_back((unsigned char)((n >> 8) & 0xFF));
			frame.push_back((unsigned char)(n & 0xFF));
		} else {
			frame.push_back(0x80 | 127);
			for (int i = 7; i >= 0; --i)
				frame.push_back((unsigned char)((n >> (8 * i)) & 0xFF));
		}
		unsigned char mask[4] = {0x12, 0x34, 0x56, 0x78};
		frame.insert(frame.end(), mask, mask + 4);
		for (size_t i = 0; i < n; ++i)
			frame.push_back((unsigned char)text[i] ^ mask[i % 4]);
		logf("  ws TX op=1 len=%zu payload='%s'\n", n, text.substr(0, 40).c_str());
		return tlsSend(frame.data(), (int)frame.size());
	}

	// Returns: 1 = text message, 0 = nothing yet (timeout), -1 = closed/error.
	int recvText(std::string& out) {
		out.clear();
		for (;;) {
			const int r = tryComplete(out);
			if (r != 0) return r;

			// Drain any complete TLS records already buffered before waiting
			// on the socket — select() reports no readability when the bytes
			// are sitting in enc_ from an earlier read.
			if (!enc_.empty()) {
				if (!decryptBuffered()) return -1;
				continue;
			}

			fd_set rfds;
			FD_ZERO(&rfds);
			FD_SET(sock_, &rfds);
			timeval tv{};
			tv.tv_sec = 0;
			tv.tv_usec = kPollTimeoutMs * 1000;
			const int sel = select(0, &rfds, nullptr, nullptr, &tv);
			if (sel == 0) return 0;
			if (sel < 0) return -1;
			if (!readAndDecrypt()) return -1;
		}
	}

	void close() {
		if (sock_ != INVALID_SOCKET) {
			shutdown(sock_, SD_BOTH);
			closesocket(sock_);
			sock_ = INVALID_SOCKET;
		}
		if (haveCtxt_) {
			DeleteSecurityContext(&ctxt_);
			haveCtxt_ = false;
		}
		if (haveCred_) {
			FreeCredentialsHandle(&cred_);
			haveCred_ = false;
		}
		if (started_) {
			WSACleanup();
			started_ = false;
		}
	}

private:
	bool tlsHandshake() {
		SCHANNEL_CRED cred{};
		cred.dwVersion = SCHANNEL_CRED_VERSION;
		// 0 = let Schannel pick protocols. Forcing SP_PROT_TLS1_2_CLIENT alone
		// produced SEC_E_ILLEGAL_MESSAGE (0x80090326) against this endpoint.
		cred.grbitEnabledProtocols = 0;
		cred.dwFlags = SCH_CRED_NO_DEFAULT_CREDS;

		TimeStamp expiry{};
		// UNISP_NAME_A ("Microsoft Unified Security Protocol Provider") is the
		// package name SChannel samples use; the literal "Schannel" is an alias.
		SECURITY_STATUS st = AcquireCredentialsHandleA(
		    nullptr, (SEC_CHAR*)UNISP_NAME_A, SECPKG_CRED_OUTBOUND, nullptr, &cred,
		    nullptr, nullptr, &cred_, &expiry);
		if (st != SEC_E_OK) {
			logf("  AcquireCredentialsHandle 0x%08lx\n", st);
			return false;
		}
		haveCred_ = true;

		std::vector<char> target(host_.begin(), host_.end());
		target.push_back('\0');

		std::vector<unsigned char> inbuf;
		CtxtHandle* pInCtxt = nullptr;

		for (int iter = 0; iter < 8; ++iter) {
			SecBuffer outBuf{};
			outBuf.BufferType = SECBUFFER_TOKEN;
			outBuf.pvBuffer = nullptr;
			outBuf.cbBuffer = 0;
			SecBufferDesc outDesc{};
			outDesc.ulVersion = SECBUFFER_VERSION;
			outDesc.cBuffers = 1;
			outDesc.pBuffers = &outBuf;

			SecBuffer inBufArr[1];
			SecBufferDesc inDesc{};
			SecBufferDesc* pInDesc = nullptr;
			if (!inbuf.empty()) {
				inBufArr[0].BufferType = SECBUFFER_TOKEN;
				inBufArr[0].pvBuffer = inbuf.data();
				inBufArr[0].cbBuffer = (unsigned long)inbuf.size();
				inDesc.ulVersion = SECBUFFER_VERSION;
				inDesc.cBuffers = 1;
				inDesc.pBuffers = inBufArr;
				pInDesc = &inDesc;
			}

			DWORD ctxAttr = 0;
			st = InitializeSecurityContextA(
			    &cred_, pInCtxt, target.data(),
			    ISC_REQ_ALLOCATE_MEMORY | ISC_REQ_CONFIDENTIALITY |
			        ISC_REQ_REPLAY_DETECT | ISC_REQ_SEQUENCE_DETECT | ISC_REQ_STREAM,
			    0, SECURITY_NATIVE_DREP, pInDesc, 0, &ctxt_, &outDesc, &ctxAttr,
			    &expiry);
			haveCtxt_ = true;
			pInCtxt = &ctxt_;
			logf("  ISC iter=%d st=0x%08lx out=%lu in=%zu\n", iter, st,
			     outBuf.cbBuffer, inbuf.size());

			// SChannel consumes the input it was given. Any remainder comes
			// back as SECBUFFER_EXTRA — keep ONLY that. Re-feeding already
			// processed handshake bytes is SEC_E_ILLEGAL_MESSAGE.
			{
				size_t consumed = inbuf.size();
				for (int i = 0; i < 1; ++i) {
					// pInDesc has a single buffer; check it for EXTRA.
					if (pInDesc && pInDesc->pBuffers &&
					    pInDesc->pBuffers[0].BufferType == SECBUFFER_EXTRA) {
						consumed = inbuf.size() - pInDesc->pBuffers[0].cbBuffer;
					}
				}
				if (consumed >= inbuf.size()) {
					inbuf.clear();
				} else if (consumed > 0) {
					inbuf.erase(inbuf.begin(), inbuf.begin() + (ptrdiff_t)consumed);
				}
			}

			if (outBuf.cbBuffer > 0 && outBuf.pvBuffer) {
				const int sent =
				    send(sock_, (const char*)outBuf.pvBuffer, (int)outBuf.cbBuffer, 0);
				FreeContextBuffer(outBuf.pvBuffer);
				if (sent <= 0) return false;
			}

			if (st == SEC_E_OK) {
				QueryContextAttributes(&ctxt_, SECPKG_ATTR_STREAM_SIZES, &streamSizes_);
				return true;
			}
			if (st == SEC_I_COMPLETE_NEEDED || st == SEC_I_COMPLETE_AND_CONTINUE) {
				CompleteAuthToken(&ctxt_, &outDesc);
				if (st == SEC_I_COMPLETE_NEEDED) {
					QueryContextAttributes(&ctxt_, SECPKG_ATTR_STREAM_SIZES, &streamSizes_);
					return true;
				}
			} else if (st != SEC_I_CONTINUE_NEEDED) {
				if (st == SEC_E_INCOMPLETE_MESSAGE) {
					if (!recvRaw(inbuf)) return false;
					continue;
				}
				logf("  InitializeSecurityContext 0x%08lx\n", st);
				return false;
			}
			if (!recvRaw(inbuf)) return false;
		}
		return false;
	}

	bool recvRaw(std::vector<unsigned char>& buf) {
		unsigned char tmp[8192];
		const int n = recv(sock_, (char*)tmp, sizeof(tmp), 0);
		if (n <= 0) return false;
		if (buf.empty()) {
			// First flight from the server: dump the record headers so a TLS
			// alert or a truncated record is obvious in the log.
			char hex[160];
			int m = 0;
			const int show = n > 24 ? 24 : n;
			for (int i = 0; i < show; ++i)
				m += std::snprintf(hex + m, sizeof(hex) - m, "%02x ", tmp[i]);
			logf("  tls first flight %d bytes: %s\n", n, hex);
		}
		buf.insert(buf.end(), tmp, tmp + n);
		return true;
	}

	bool httpUpgrade(const std::string& path) {
		// RFC 6455 client handshake, written by hand because WinHTTP's
		// WebSocket upgrade path is broken against this server.
		const unsigned char keyRaw[16] = {0x0a, 0x1b, 0x2c, 0x3d, 0x4e, 0x5f, 0x60, 0x71,
		                                  0x82, 0x93, 0xa4, 0xb5, 0xc6, 0xd7, 0xe8, 0xf9};
		static const char* b64 =
		    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
		char key[32] = {0};
		for (int i = 0, j = 0; i < 16; i += 3) {
			unsigned int n = (unsigned int)keyRaw[i] << 16;
			if (i + 1 < 16) n |= (unsigned int)keyRaw[i + 1] << 8;
			if (i + 2 < 16) n |= (unsigned int)keyRaw[i + 2];
			key[j++] = b64[(n >> 18) & 63];
			key[j++] = b64[(n >> 12) & 63];
			key[j++] = (i + 1 < 16) ? b64[(n >> 6) & 63] : '=';
			key[j++] = (i + 2 < 16) ? b64[n & 63] : '=';
			key[j] = 0;
		}

		char req[1024];
		const int m = std::snprintf(
		    req, sizeof(req),
		    "GET %s HTTP/1.1\r\n"
		    "Host: %s\r\n"
		    "Connection: Upgrade\r\n"
		    "Upgrade: websocket\r\n"
		    "Sec-WebSocket-Version: 13\r\n"
		    "Sec-WebSocket-Key: %s\r\n"
		    "Origin: https://bobsgame.com\r\n"
		    "\r\n",
		    path.c_str(), host_.c_str(), key);
		if (!tlsSend((const unsigned char*)req, m)) return false;

		// Read until the blank line. The Engine.IO OPEN frame may already be
		// sitting right behind it — leave anything past the terminator in
		// pending_ so the session layer sees it.
		std::string resp;
		for (int i = 0; i < 64; ++i) {
			if (!readAndDecrypt()) return false;
			resp.append(pending_);
			pending_.clear();
			const size_t cut = resp.find("\r\n\r\n");
			if (cut != std::string::npos) {
				// Status line only — the full 101 header block is Cloudflare
				// boilerplate and bloats the smoke log.
				const size_t eol = resp.find("\r\n");
				logf("  upgrade response: %s\n", resp.substr(0, eol).c_str());
				if (resp.find(" 101") == std::string::npos) {
					logf("  full reject: %s\n", resp.substr(0, 400).c_str());
					return false;
				}
				// Anything after the header terminator is already WS frames.
				pending_ = resp.substr(cut + 4);
				return true;
			}
			if (resp.size() > 16384) {
				logf("  upgrade response too large\n");
				return false;
			}
		}
		return false;
	}

	// 1 = complete text message in out, -1 = closed, 0 = need more bytes.
	int tryComplete(std::string& out) {
		for (;;) {
			if (pending_.size() < 2) return 0;
			const unsigned char b0 = (unsigned char)pending_[0];
			const unsigned char b1 = (unsigned char)pending_[1];
			const bool fin = (b0 & 0x80) != 0;
			const unsigned char opcode = b0 & 0x0F;
			const bool masked = (b1 & 0x80) != 0;
			uint64_t len = b1 & 0x7F;
			size_t hdr = 2;
			if (len == 126) {
				if (pending_.size() < 4) return 0;
				len = ((unsigned char)pending_[2] << 8) | (unsigned char)pending_[3];
				hdr = 4;
			} else if (len == 127) {
				if (pending_.size() < 10) return 0;
				len = 0;
				for (int i = 0; i < 8; ++i)
					len = (len << 8) | (unsigned char)pending_[2 + i];
				hdr = 10;
			}
			const size_t maskLen = masked ? 4 : 0;
			if (pending_.size() < hdr + maskLen + len) return 0;

			const unsigned char* mask =
			    masked ? (const unsigned char*)pending_.data() + hdr : nullptr;
			const unsigned char* data =
			    (const unsigned char*)pending_.data() + hdr + maskLen;
			std::string payload;
			payload.reserve((size_t)len);
			for (uint64_t i = 0; i < len; ++i) {
				unsigned char b = data[i];
				if (mask) b ^= mask[i % 4];
				payload.push_back((char)b);
			}
			pending_.erase(0, hdr + maskLen + (size_t)len);
			logf("  ws RX op=%u fin=%d len=%llu payload='%s'\n", opcode, (int)fin,
			     (unsigned long long)len, payload.substr(0, 40).c_str());

			if (opcode == 0x8) return -1;  // WS close
			if (opcode == 0x9) {           // WS ping -> pong
				sendControl(0xA, payload);
				continue;
			}
			if (opcode == 0xA) continue;  // WS pong
			// TEXT (0x1) / CONTINUATION (0x0): deliver when FIN.
			if (fin) {
				// Fragment reassembly is not needed for this server's
				// Engine.IO text packets; it always sends unfragmented
				// messages. If a fragment shows up, treat it as complete.
				out = payload;
				return 1;
			}
			// Non-FIN text fragment: accumulate and keep reading.
			frag_ += payload;
			if (frag_.size() > 1u << 20) return -1;
		}
	}

	bool sendControl(unsigned char opcode, const std::string& payload) {
		if (payload.size() > 125) return false;
		std::vector<unsigned char> frame;
		frame.push_back((unsigned char)(0x80 | (opcode & 0x0F)));
		frame.push_back((unsigned char)(0x80 | payload.size()));
		unsigned char mask[4] = {0x12, 0x34, 0x56, 0x78};
		frame.insert(frame.end(), mask, mask + 4);
		for (size_t i = 0; i < payload.size(); ++i)
			frame.push_back((unsigned char)payload[i] ^ mask[i % 4]);
		return tlsSend(frame.data(), (int)frame.size());
	}

	bool tlsSend(const unsigned char* data, int len) {
		if (len <= 0) return true;
		std::vector<unsigned char> wrap(streamSizes_.cbHeader + (size_t)len +
		                               streamSizes_.cbTrailer);
		std::memcpy(wrap.data() + streamSizes_.cbHeader, data, (size_t)len);

		SecBuffer buffers[3];
		SecBufferDesc desc;
		desc.ulVersion = SECBUFFER_VERSION;
		desc.cBuffers = 3;
		desc.pBuffers = buffers;
		buffers[0].BufferType = SECBUFFER_STREAM_HEADER;
		buffers[0].pvBuffer = wrap.data();
		buffers[0].cbBuffer = streamSizes_.cbHeader;
		buffers[1].BufferType = SECBUFFER_DATA;
		buffers[1].pvBuffer = wrap.data() + streamSizes_.cbHeader;
		buffers[1].cbBuffer = (unsigned long)len;
		buffers[2].BufferType = SECBUFFER_STREAM_TRAILER;
		buffers[2].pvBuffer = wrap.data() + streamSizes_.cbHeader + len;
		buffers[2].cbBuffer = streamSizes_.cbTrailer;

		if (EncryptMessage(&ctxt_, 0, &desc, 0) != SEC_E_OK) return false;

		int total = (int)(buffers[0].cbBuffer + buffers[1].cbBuffer + buffers[2].cbBuffer);
		const char* p = (const char*)wrap.data();
		while (total > 0) {
			const int n = send(sock_, p, total, 0);
			if (n <= 0) return false;
			p += n;
			total -= n;
		}
		return true;
	}

	// One TCP read + decrypt of any complete TLS records into pending_.
	bool readAndDecrypt() {
		unsigned char tmp[16384];
		const int n = recv(sock_, (char*)tmp, sizeof(tmp), 0);
		if (n <= 0) return false;
		enc_.insert(enc_.end(), tmp, tmp + n);
		return decryptBuffered();
	}

	// Decrypt every complete TLS record currently in enc_. Returns false on a
	// fatal TLS error; a partial record just leaves bytes in enc_.
	bool decryptBuffered() {
		while (enc_.size() >= 5) {
			SecBuffer buffers[4];
			SecBufferDesc desc;
			desc.ulVersion = SECBUFFER_VERSION;
			desc.cBuffers = 4;
			desc.pBuffers = buffers;
			buffers[0].BufferType = SECBUFFER_DATA;
			buffers[0].pvBuffer = enc_.data();
			buffers[0].cbBuffer = (unsigned long)enc_.size();
			buffers[1].BufferType = SECBUFFER_EMPTY;
			buffers[2].BufferType = SECBUFFER_EMPTY;
			buffers[3].BufferType = SECBUFFER_EMPTY;

			const SECURITY_STATUS st = DecryptMessage(&ctxt_, &desc, 0, nullptr);
			if (st == SEC_E_INCOMPLETE_MESSAGE) break;
			if (st == SEC_I_CONTEXT_EXPIRED) return false;
			if (st != SEC_E_OK && st != SEC_I_RENEGOTIATE) {
				logf("  DecryptMessage 0x%08lx\n", st);
				return false;
			}
			for (int i = 0; i < 4; ++i) {
				if (buffers[i].BufferType == SECBUFFER_DATA && buffers[i].cbBuffer > 0) {
					pending_.append((const char*)buffers[i].pvBuffer, buffers[i].cbBuffer);
				}
			}
			size_t consumed = enc_.size();
			for (int i = 0; i < 4; ++i) {
				if (buffers[i].BufferType == SECBUFFER_EXTRA) {
					consumed = enc_.size() - buffers[i].cbBuffer;
					break;
				}
			}
			if (consumed == 0 || consumed > enc_.size()) consumed = enc_.size();
			enc_.erase(enc_.begin(), enc_.begin() + (ptrdiff_t)consumed);
			// Do NOT break on SEC_E_OK: another complete record may follow in
			// the same buffer, and leaving it unprocessed stalls the pump loop.
		}
		return true;
	}

	std::string host_;
	SOCKET sock_ = INVALID_SOCKET;
	bool started_ = false;
	CredHandle cred_{};
	CtxtHandle ctxt_{};
	bool haveCred_ = false;
	bool haveCtxt_ = false;
	SecPkgContext_StreamSizes streamSizes_{};
	std::vector<unsigned char> enc_;
	std::string pending_;
	std::string frag_;
};

// ---------------------------------------------------------------------------
// Bridge client: transport + BobGameSession state machine.
// ---------------------------------------------------------------------------

struct Shared {
	std::mutex mu;
	std::string roomId;
	std::atomic<bool> aReady{false};
	std::atomic<bool> bReady{false};
	std::atomic<bool> aGotRoomCreated{false};
	std::atomic<bool> bGotJoined{false};
	std::atomic<bool> aGotJoined{false};
	std::atomic<bool> bGotOpponentFrame{false};
	std::atomic<bool> bGotGarbage{false};
	std::atomic<bool> failed{false};
};

struct Client {
	const char* label = "";
	bool isHost = false;
	SchannelWs ws;
	omni::bobgame::BobGameSession session;
	std::atomic<bool> nameSent{false};
	std::atomic<bool> createSent{false};
	std::atomic<bool> joinSent{false};
	std::atomic<bool> exchangeSent{false};
};

void installSinks(Client& c, Shared& shared) {
	c.session.setSendSink([&c](const std::string& frame) {
		if (!c.ws.sendText(frame)) {
			logf("  FAIL %s send failed (len=%zu)\n", c.label, frame.size());
		}
	});
	c.session.setStateSink([&c, &shared](omni::bobgame::SessionState s) {
		const char* n = s == omni::bobgame::SessionState::Idle ? "Idle"
		                : s == omni::bobgame::SessionState::TransportUp ? "TransportUp"
		                : s == omni::bobgame::SessionState::AwaitingConnect
		                    ? "AwaitingConnect"
		                : s == omni::bobgame::SessionState::Ready ? "Ready" : "Closed";
		logf("  %s state -> %s\n", c.label, n);
		if (s == omni::bobgame::SessionState::Ready) {
			if (c.isHost) shared.aReady = true; else shared.bReady = true;
		}
	});
	c.session.setEventSink([&c, &shared](const std::string& ev, const std::string& data) {
		const std::string brief = data.size() > 80 ? data.substr(0, 80) + "..." : data;
		logf("  %s event %s %s\n", c.label, ev.c_str(), brief.c_str());

		if (ev == "roomCreated") {
			size_t k = data.find("\"id\"");
			std::string id;
			if (k != std::string::npos) {
				size_t q1 = data.find('"', data.find(':', k) + 1);
				size_t q2 = (q1 == std::string::npos) ? std::string::npos
				                                      : data.find('"', q1 + 1);
				if (q1 != std::string::npos && q2 != std::string::npos)
					id = data.substr(q1 + 1, q2 - q1 - 1);
			}
			{
				std::lock_guard<std::mutex> lk(shared.mu);
				shared.roomId = id;
			}
			shared.aGotRoomCreated = true;
			logf("  %s roomCreated id=%s\n", c.label, id.c_str());
		} else if (ev == "joinedRoom") {
			if (c.isHost) shared.aGotJoined = true; else shared.bGotJoined = true;
		} else if (ev == "opponentFrame") {
			if (!c.isHost) shared.bGotOpponentFrame = true;
		} else if (ev == "garbage") {
			if (!c.isHost) shared.bGotGarbage = true;
		} else if (ev == "error") {
			logf("  FAIL %s server error %s\n", c.label, brief.c_str());
			shared.failed = true;
		}
	});
}

bool connectClient(Client& c, const std::string& host, const std::string& path) {
	if (!c.ws.connect(host, 443, path)) {
		logf("  FAIL %s transport connect failed\n", c.label);
		return false;
	}
	logf("  %s transport up\n", c.label);
	c.session.onTransportOpen();
	return true;
}

void pumpOnce(Client& c) {
	std::string frame;
	const int r = c.ws.recvText(frame);
	if (r == 1) c.session.onTransportText(frame);
	else if (r < 0 && c.session.state() != omni::bobgame::SessionState::Closed)
		c.session.onTransportClose();
}

void closeFrame(Client& c) {
	c.ws.sendText(std::string(1, static_cast<char>(omni::bobgame::EnginePacket::Close)));
	c.ws.close();
}

}  // namespace

int main() {
	logf("native-bridge ROOM smoke (C++ / SChannel) -> wss://ws.bobsgame.com room=BqtNativeSmoke\n");

	Shared shared;
	Client A;
	A.label = "A";
	A.isHost = true;
	Client B;
	B.label = "B";
	B.isHost = false;
	installSinks(A, shared);
	installSinks(B, shared);

	const std::string host = "ws.bobsgame.com";
	const std::string path = "/socket.io/?EIO=4&transport=websocket";

	if (!connectClient(A, host, path)) return 1;
	if (!connectClient(B, host, path)) return 1;

	const auto deadline =
	    std::chrono::steady_clock::now() + std::chrono::milliseconds(25000);

	while (std::chrono::steady_clock::now() < deadline) {
		pumpOnce(A);
		pumpOnce(B);

		if (shared.failed) break;

		if (shared.aReady && !A.nameSent.exchange(true)) {
			A.session.setName("BqtHost");
			logf("  A setName BqtHost\n");
		}
		if (shared.bReady && !B.nameSent.exchange(true)) {
			B.session.setName("BqtGuest");
			logf("  B setName BqtGuest\n");
		}
		if (shared.aReady && shared.bReady && !A.createSent.exchange(true)) {
			A.session.createRoom(
			    "{\"name\":\"BqtNativeSmoke\",\"isPrivate\":false,"
			    "\"gameMode\":\"marathon\",\"startLevel\":1}");
			logf("  A createRoom BqtNativeSmoke\n");
		}
		if (shared.aGotRoomCreated && !B.joinSent.exchange(true)) {
			std::string id;
			{ std::lock_guard<std::mutex> lk(shared.mu); id = shared.roomId; }
			B.session.joinRoom(id);
			logf("  B joinRoom %s\n", id.c_str());
		}
		if (shared.bGotJoined && shared.aGotRoomCreated &&
		    !A.exchangeSent.exchange(true)) {
			std::this_thread::sleep_for(std::chrono::milliseconds(200));
			pumpOnce(A);
			pumpOnce(B);
			A.session.sendFrame("{\"x\":1,\"y\":2,\"level\":3,\"source\":\"BqtNativeSmoke\"}");
			A.session.sendGarbage(3);
			logf("  A sendFrame + sendGarbage 3\n");
		}
		if (shared.bGotOpponentFrame && shared.bGotGarbage) break;
	}

	const bool pass = shared.bGotOpponentFrame && shared.bGotGarbage && !shared.failed;

	std::this_thread::sleep_for(std::chrono::milliseconds(200));
	pumpOnce(A);
	pumpOnce(B);

	closeFrame(A);
	closeFrame(B);

	if (pass) {
		logf("\nROOM SMOKE PASS (native C++ clients)\n");
		logf("steps: A connected, A roomCreated, B joinedRoom, B opponentFrame, B garbage\n");
		return 0;
	}
	logf("\nROOM SMOKE FAIL (A roomCreated=%d, B joined=%d, B opponentFrame=%d, "
	     "B garbage=%d, failed=%d)\n",
	     (int)shared.aGotRoomCreated, (int)shared.bGotJoined,
	     (int)shared.bGotOpponentFrame, (int)shared.bGotGarbage, (int)shared.failed);
	return 1;
}

#else  // !_WIN32
#include <cstdio>
int main() {
	std::fprintf(stderr, "smoke_omni_bobgame_room: Windows-only (SChannel transport)\n");
	return 77;
}
#endif
