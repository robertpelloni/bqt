// OmniBobGameProtocol.h
// Engine.IO v4 + Socket.IO v5 packet codec for the BQt native bridge to
// wss://ws.bobsgame.com. Header-only, no Qt / no third-party JSON dependency
// for framing. Payload bodies are opaque UTF-8 JSON strings.
//
// Contract source of truth: bobsgameweb/src/shared/NativeBridgeProtocol.ts
// (locked by src/__tests__/native-bridge-protocol.test.ts).

#ifndef OMNI_BOB_GAME_PROTOCOL_H
#define OMNI_BOB_GAME_PROTOCOL_H

#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace omni {
namespace bobgame {

// Engine.IO packet type codes (v4) — first character of a frame.
enum class EnginePacket : char {
	Open = '0',
	Close = '1',
	Ping = '2',
	Pong = '3',
	Message = '4',
	Upgrade = '5',
	Noop = '6',
};

// Socket.IO packet type digits — second character of a MESSAGE frame.
enum class SocketPacket : char {
	Connect = '0',
	Disconnect = '1',
	Event = '2',
	Ack = '3',
	ConnectError = '4',
	BinaryEvent = '5',
	BinaryAck = '6',
};

struct EventFrame {
	std::string event;       // Socket.IO event name, e.g. "setName"
	std::string dataJson;    // JSON value of the first argument ("" if none)
};

// ---------------------------------------------------------------------------
// Framing helpers
// ---------------------------------------------------------------------------

/// True when `frame` is an Engine.IO MESSAGE carrying a Socket.IO EVENT
/// (i.e. starts with "42").
inline bool isEventFrame(const std::string& frame) {
	return frame.size() >= 2 && frame[0] == static_cast<char>(EnginePacket::Message)
	       && frame[1] == static_cast<char>(SocketPacket::Event);
}

/// Build an Engine.IO PING frame ("2") / PONG frame ("3").
inline std::string makePing() { return std::string(1, static_cast<char>(EnginePacket::Ping)); }
inline std::string makePong() { return std::string(1, static_cast<char>(EnginePacket::Pong)); }

/// Engine.IO CONNECT (Socket.IO namespace connect, default "/"): "40".
inline std::string makeConnect() {
	std::string s;
	s += static_cast<char>(EnginePacket::Message);
	s += static_cast<char>(SocketPacket::Connect);
	return s;
}

// Minimal JSON string escape (event names are ASCII identifiers in practice,
// but we still escape control chars / quote / backslash).
// ---------------------------------------------------------------------------
inline std::string jsonEscapeMinimal(const std::string& s) {
	std::string out;
	out.reserve(s.size() + 8);
	for (unsigned char c : s) {
		switch (c) {
			case '"': out += "\\\""; break;
			case '\\': out += "\\\\"; break;
			case '\b': out += "\\b"; break;
			case '\f': out += "\\f"; break;
			case '\n': out += "\\n"; break;
			case '\r': out += "\\r"; break;
			case '\t': out += "\\t"; break;
			default:
				if (c < 0x20) {
					char buf[8];
					std::snprintf(buf, sizeof(buf), "\\u%04x", c);
					out += buf;
				} else {
					out += static_cast<char>(c);
				}
		}
	}
	return out;
}

/// Encode a Socket.IO EVENT frame: "42" + JSON array of [event, dataJson].
/// `dataJson` must be a complete JSON value (object, array, string, number,
/// bool, or "null"). Pass "" to omit the argument (server treats as undefined).
inline std::string encodeEvent(const std::string& event, const std::string& dataJson) {
	std::string out;
	out += static_cast<char>(EnginePacket::Message);
	out += static_cast<char>(SocketPacket::Event);
	out += "[\"";
	out += jsonEscapeMinimal(event);
	out += "\"";
	if (!dataJson.empty()) {
		out += ",";
		out += dataJson;
	}
	out += "]";
	return out;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Decode
// ---------------------------------------------------------------------------

namespace detail {

/// Skip whitespace starting at i; returns new index.
inline size_t skipWs(const std::string& s, size_t i) {
	while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')) {
		++i;
	}
	return i;
}

/// Scan a JSON value starting at i (must point at a value start).
/// Returns the index just past the value, or npos on failure.
inline size_t scanJsonValue(const std::string& s, size_t i) {
	if (i >= s.size()) return std::string::npos;
	const char c = s[i];
	if (c == '"' ) {
		++i;
		while (i < s.size()) {
			if (s[i] == '\\') {
				i += 2;
				continue;
			}
			if (s[i] == '"') return i + 1;
			++i;
		}
		return std::string::npos;
	}
	if (c == '{' || c == '[') {
		const char open = c;
		const char close = (c == '{') ? '}' : ']';
		int depth = 0;
		bool inStr = false;
		while (i < s.size()) {
			const char d = s[i];
			if (inStr) {
				if (d == '\\') {
					i += 2;
					continue;
				}
				if (d == '"') inStr = false;
				++i;
				continue;
			}
			if (d == '"') {
				inStr = true;
				++i;
				continue;
			}
			if (d == open) ++depth;
			else if (d == close) {
				--depth;
				if (depth == 0) return i + 1;
			}
			++i;
		}
		return std::string::npos;
	}
	// true / false / null / number
	size_t j = i;
	while (j < s.size() && s[j] != ',' && s[j] != ']' && s[j] != '}' && s[j] != ' '
	       && s[j] != '\t' && s[j] != '\n' && s[j] != '\r') {
		++j;
	}
	if (j == i) return std::string::npos;
	return j;
}

}  // namespace detail

/// Decode an Engine.IO MESSAGE / Socket.IO EVENT frame ("42[\"ev\",data]").
/// Returns false when the frame is not a well-formed event.
inline bool decodeEvent(const std::string& frame, EventFrame& out) {
	if (!isEventFrame(frame)) return false;
	const std::string body = frame.substr(2);
	size_t i = detail::skipWs(body, 0);
	if (i >= body.size() || body[i] != '[') return false;
	++i;
	i = detail::skipWs(body, i);
	if (i >= body.size() || body[i] != '"') return false;
	// event name string
	++i;
	std::string event;
	while (i < body.size()) {
		const char c = body[i];
		if (c == '\\') {
			if (i + 1 >= body.size()) return false;
			const char n = body[i + 1];
			if (n == 'n') event += '\n';
			else if (n == 't') event += '\t';
			else if (n == 'r') event += '\r';
			else if (n == 'b') event += '\b';
			else if (n == 'f') event += '\f';
			else event += n;
			i += 2;
			continue;
		}
		if (c == '"') {
			++i;
			break;
		}
		event += c;
		++i;
	}
	i = detail::skipWs(body, i);
	out.event = event;
	out.dataJson.clear();
	if (i >= body.size()) return false;
	if (body[i] == ']') {
		// no data argument
		return true;
	}
	if (body[i] != ',') return false;
	++i;
	i = detail::skipWs(body, i);
	const size_t end = detail::scanJsonValue(body, i);
	if (end == std::string::npos) return false;
	out.dataJson = body.substr(i, end - i);
	return true;
}

/// Convenience wrappers matching the NativeBridgeProtocol.ts catalog.
namespace events {
inline std::string setName(const std::string& name) {
	return encodeEvent("setName", "\"" + jsonEscapeMinimal(name) + "\"");
}
inline std::string listRooms() { return encodeEvent("listRooms", ""); }
inline std::string frameState(const std::string& stateJson) {
	return encodeEvent("frame", stateJson);
}
inline std::string garbage(int amount) {
	return encodeEvent("garbage", std::to_string(amount));
}
}  // namespace events

}  // namespace bobgame
}  // namespace omni

#endif  // OMNI_BOB_GAME_PROTOCOL_H
