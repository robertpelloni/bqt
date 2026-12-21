// OmniBobGameSession.h
// Engine.IO handshake + Socket.IO session + lobby command layer for the BQt
// native bridge to wss://ws.bobsgame.com. Header-only, no Qt dependency —
// feed text frames in, receive send-frames / events out via callbacks.
//
// Contract: bobsgameweb/src/shared/NativeBridgeProtocol.ts
// Framing:  OmniBobGameProtocol.h
//
// Handshake sequence this state machine implements:
//   1. WebSocket opens (transport).
//   2. Server sends Engine.IO OPEN:  0{"sid":"...","pingInterval":25000,"pingTimeout":20000}
//   3. Client sends Socket.IO CONNECT: 40
//   4. Server may send 40{"sid":"..."} (namespace connected).
//   5. Keepalive: server pings ("2"), client pongs ("3").
//   6. Application events both ways: 42["event",data].

#ifndef OMNI_BOB_GAME_SESSION_H
#define OMNI_BOB_GAME_SESSION_H

#include "OmniBobGameProtocol.h"

#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace omni {
namespace bobgame {

// ---------------------------------------------------------------------------
// Engine.IO OPEN packet payload
// ---------------------------------------------------------------------------

struct OpenInfo {
	std::string sid;
	long pingIntervalMs = 25000;
	long pingTimeoutMs = 20000;
};

namespace detail {

/// Tiny extractor for a top-level JSON string/number field. Good enough for
/// the OPEN payload; not a general JSON parser.
inline bool jsonFindString(const std::string& json, const char* key, std::string& out) {
	const std::string needle = std::string("\"") + key + "\"";
	size_t k = json.find(needle);
	if (k == std::string::npos) return false;
	k = json.find(':', k + needle.size());
	if (k == std::string::npos) return false;
	k = skipWs(json, k + 1);
	if (k >= json.size() || json[k] != '"') return false;
	++k;
	out.clear();
	while (k < json.size()) {
		if (json[k] == '\\' && k + 1 < json.size()) {
			out += json[k + 1];
			k += 2;
			continue;
		}
		if (json[k] == '"') return true;
		out += json[k];
		++k;
	}
	return false;
}

inline bool jsonFindNumber(const std::string& json, const char* key, long& out) {
	const std::string needle = std::string("\"") + key + "\"";
	size_t k = json.find(needle);
	if (k == std::string::npos) return false;
	k = json.find(':', k + needle.size());
	if (k == std::string::npos) return false;
	k = skipWs(json, k + 1);
	if (k >= json.size()) return false;
	bool neg = false;
	if (json[k] == '-') {
		neg = true;
		++k;
	}
	long v = 0;
	bool any = false;
	while (k < json.size() && json[k] >= '0' && json[k] <= '9') {
		v = v * 10 + (json[k] - '0');
		++k;
		any = true;
	}
	if (!any) return false;
	out = neg ? -v : v;
	return true;
}

}  // namespace detail

/// Decode an Engine.IO OPEN frame ("0{...}"). Returns false if not an open.
inline bool parseOpen(const std::string& frame, OpenInfo& out) {
	if (frame.empty() || frame[0] != static_cast<char>(EnginePacket::Open)) return false;
	const std::string body = frame.substr(1);
	if (body.empty() || body[0] != '{') return false;
	detail::jsonFindString(body, "sid", out.sid);
	detail::jsonFindNumber(body, "pingInterval", out.pingIntervalMs);
	detail::jsonFindNumber(body, "pingTimeout", out.pingTimeoutMs);
	if (out.pingIntervalMs <= 0) out.pingIntervalMs = 25000;
	if (out.pingTimeoutMs <= 0) out.pingTimeoutMs = 20000;
	return true;
}

inline bool isPingFrame(const std::string& f) {
	return f.size() == 1 && f[0] == static_cast<char>(EnginePacket::Ping);
}
inline bool isPongFrame(const std::string& f) {
	return f.size() == 1 && f[0] == static_cast<char>(EnginePacket::Pong);
}
inline bool isCloseFrame(const std::string& f) {
	return f.size() >= 1 && f[0] == static_cast<char>(EnginePacket::Close);
}
inline bool isOpenFrame(const std::string& f) {
	return f.size() >= 1 && f[0] == static_cast<char>(EnginePacket::Open);
}
inline bool isConnectFrame(const std::string& f) {
	return f.size() >= 2 && f[0] == static_cast<char>(EnginePacket::Message)
	       && f[1] == static_cast<char>(SocketPacket::Connect);
}
inline bool isConnectErrorFrame(const std::string& f) {
	return f.size() >= 2 && f[0] == static_cast<char>(EnginePacket::Message)
	       && f[1] == static_cast<char>(SocketPacket::ConnectError);
}

// ---------------------------------------------------------------------------
// Session state machine
// ---------------------------------------------------------------------------

enum class SessionState {
	Idle,          // constructed, transport not up
	TransportUp,  // WebSocket open, waiting for Engine.IO OPEN
	AwaitingConnect,  // OPEN received, CONNECT sent, waiting for 40
	Ready,         // namespace connected; events flow
	Closed,
};

/// Pure session layer. Call `onTransportText` for every inbound WebSocket text
/// frame; send whatever `sendSink` receives on the WebSocket. `onEvent` fires
/// for Socket.IO EVENT frames. No Qt, no sockets — fully unit-testable.
class BobGameSession {
public:
	using SendSink = std::function<void(const std::string&)>;
	using EventSink = std::function<void(const std::string& event, const std::string& dataJson)>;
	using StateSink = std::function<void(SessionState)>;

	void setSendSink(SendSink sink) { send_ = std::move(sink); }
	void setEventSink(EventSink sink) { onEvent_ = std::move(sink); }
	void setStateSink(StateSink sink) { onState_ = std::move(sink); }

	SessionState state() const { return state_; }
	const OpenInfo& openInfo() const { return open_; }

	/// Transport (WebSocket) finished opening. Does NOT send anything yet —
	/// we wait for the Engine.IO OPEN packet first.
	void onTransportOpen() {
		if (state_ == SessionState::Idle) setState(SessionState::TransportUp);
	}

	/// Transport dropped / closed.
	void onTransportClose() { setState(SessionState::Closed); }

	/// Feed one inbound WebSocket text frame.
	void onTransportText(const std::string& frame) {
		if (state_ == SessionState::Closed) return;

		if (isOpenFrame(frame)) {
			OpenInfo info;
			if (!parseOpen(frame, info)) return;
			open_ = info;
			// Namespace CONNECT after OPEN.
			sendRaw(makeConnect());
			setState(SessionState::AwaitingConnect);
			return;
		}

		if (isPingFrame(frame)) {
			// Engine.IO v4: server pings, client pongs.
			sendRaw(makePong());
			return;
		}

		if (isPongFrame(frame)) {
			// Server ponged our ping (we don't initiate, but be tolerant).
			return;
		}

		if (isCloseFrame(frame)) {
			setState(SessionState::Closed);
			return;
		}

		if (isConnectErrorFrame(frame)) {
			setState(SessionState::Closed);
			return;
		}

		if (isConnectFrame(frame)) {
			// "40" or "40{...}" — namespace connected.
			if (state_ == SessionState::AwaitingConnect || state_ == SessionState::TransportUp) {
				setState(SessionState::Ready);
			}
			return;
		}

		if (isEventFrame(frame)) {
			EventFrame ev;
			if (decodeEvent(frame, ev) && onEvent_) {
				onEvent_(ev.event, ev.dataJson);
			}
			return;
		}
		// Ignore ACK / BINARY / unknown.
	}

	/// Send a Socket.IO event. Only valid in Ready (or AwaitingConnect — the
	/// server accepts events right after CONNECT).
	bool sendEvent(const std::string& event, const std::string& dataJson) {
		if (state_ != SessionState::Ready && state_ != SessionState::AwaitingConnect) {
			return false;
		}
		sendRaw(encodeEvent(event, dataJson));
		return true;
	}

	// ---- Lobby / identity commands (NativeBridgeProtocol catalog) ----

	bool setName(const std::string& name) {
		return sendEvent("setName", "\"" + jsonEscapeMinimal(name) + "\"");
	}
	bool listRooms() { return sendEvent("listRooms", ""); }
	bool createRoom(const std::string& optionsJson) {
		return sendEvent("createRoom", optionsJson.empty() ? "null" : optionsJson);
	}
	bool joinRoom(const std::string& id, const std::string& password = "",
	              bool spectator = false) {
		std::string json = "{\"id\":\"" + jsonEscapeMinimal(id) + "\"";
		if (!password.empty()) {
			json += ",\"password\":\"" + jsonEscapeMinimal(password) + "\"";
		}
		if (spectator) json += ",\"spectator\":true";
		json += "}";
		return sendEvent("joinRoom", json);
	}
	bool sendFrame(const std::string& stateJson) {
		return sendEvent("frame", stateJson.empty() ? "{}" : stateJson);
	}
	bool sendGarbage(int amount) {
		return sendEvent("garbage", std::to_string(amount));
	}
	bool reportScore(const std::string& reportJson) {
		return sendEvent("reportScore", reportJson);
	}
	bool sendChat(const std::string& message, const std::string& channel = "room") {
		std::string json = "{\"channel\":\"" + jsonEscapeMinimal(channel) + "\",\"message\":\""
		                   + jsonEscapeMinimal(message) + "\"}";
		return sendEvent("chatMessage", json);
	}

	/// Fire an Engine.IO ping (client-initiated keepalive / liveness probe).
	void ping() { sendRaw(makePing()); }

private:
	void setState(SessionState s) {
		if (state_ == s) return;
		state_ = s;
		if (onState_) onState_(s);
	}
	void sendRaw(const std::string& frame) {
		if (send_) send_(frame);
	}

	SessionState state_ = SessionState::Idle;
	OpenInfo open_;
	SendSink send_;
	EventSink onEvent_;
	StateSink onState_;
};

}  // namespace bobgame
}  // namespace omni

#endif  // OMNI_BOB_GAME_SESSION_H
