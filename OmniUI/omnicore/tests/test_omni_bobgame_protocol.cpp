// test_omni_bobgame_protocol.cpp
// Unit tests for OmniBobGameProtocol.h (BQt native bridge packet codec).
// Build:  g++ -std=c++17 -I../omnicore/include -o test_omni_bobgame_protocol test_omni_bobgame_protocol.cpp
// Run:    ./test_omni_bobgame_protocol

#include "OmniBobGameProtocol.h"

#include <cstdio>
#include <cstdlib>
#include <string>

using namespace omni::bobgame;

static int passed = 0;
static int failed = 0;

static void ok(bool cond, const char* msg) {
	if (cond) {
		++passed;
		std::printf("  ok %s\n", msg);
	} else {
		++failed;
		std::printf("  FAIL %s\n", msg);
	}
}

static void eq(const std::string& actual, const std::string& expected, const char* msg) {
	if (actual == expected) {
		++passed;
		std::printf("  ok %s\n", msg);
	} else {
		++failed;
		std::printf("  FAIL %s — expected '%s', got '%s'\n", msg, expected.c_str(), actual.c_str());
	}
}

int main() {
	std::printf("Engine.IO / Socket.IO framing\n");
	eq(makePing(), "2", "makePing is 2");
	eq(makePong(), "3", "makePong is 3");
	eq(makeConnect(), "40", "makeConnect is 40");

	std::printf("\nencodeEvent\n");
	eq(encodeEvent("setName", "\"Ada\""), "42[\"setName\",\"Ada\"]", "encode setName");
	eq(encodeEvent("createRoom", "{\"name\":\"R1\"}"), "42[\"createRoom\",{\"name\":\"R1\"}]",
	   "encode createRoom");
	eq(encodeEvent("listRooms", ""), "42[\"listRooms\"]", "encode listRooms (no args)");
	eq(encodeEvent("garbage", "3"), "42[\"garbage\",3]", "encode garbage int");

	std::printf("\ndecodeEvent\n");
	{
		EventFrame f;
		ok(decodeEvent("42[\"setName\",\"Ada\"]", f), "decode setName ok");
		eq(f.event, "setName", "setName event name");
		eq(f.dataJson, "\"Ada\"", "setName data");
	}
	{
		EventFrame f;
		ok(decodeEvent("42[\"createRoom\",{\"name\":\"R1\",\"gameMode\":\"sprint\"}]", f),
		   "decode createRoom ok");
		eq(f.event, "createRoom", "createRoom event name");
		eq(f.dataJson, "{\"name\":\"R1\",\"gameMode\":\"sprint\"}", "createRoom data");
	}
	{
		EventFrame f;
		ok(decodeEvent("42[\"listRooms\"]", f), "decode listRooms ok");
		eq(f.event, "listRooms", "listRooms event name");
		eq(f.dataJson, "", "listRooms has no data");
	}
	{
		EventFrame f;
		ok(decodeEvent("42[\"frame\",{\"grid\":[1,2,3],\"level\":4}]", f), "decode frame ok");
		eq(f.event, "frame", "frame event name");
		eq(f.dataJson, "{\"grid\":[1,2,3],\"level\":4}", "frame data");
	}

	std::printf("\nreject non-event frames\n");
	{
		EventFrame f;
		ok(!decodeEvent("2", f), "ping rejected");
		ok(!decodeEvent("3", f), "pong rejected");
		ok(!decodeEvent("40", f), "connect rejected");
		ok(!decodeEvent("42not-json", f), "malformed rejected");
		ok(!decodeEvent("42[]", f), "empty array rejected");
		ok(!decodeEvent("", f), "empty string rejected");
		ok(!isEventFrame("2"), "isEventFrame ping false");
		ok(isEventFrame("42[\"x\"]"), "isEventFrame event true");
	}

	std::printf("\nconvenience wrappers\n");
	eq(events::setName("Ada"), "42[\"setName\",\"Ada\"]", "events::setName");
	eq(events::listRooms(), "42[\"listRooms\"]", "events::listRooms");
	eq(events::garbage(5), "42[\"garbage\",5]", "events::garbage");
	eq(events::frameState("{\"x\":1}"), "42[\"frame\",{\"x\":1}]", "events::frameState");

	std::printf("\nescape\n");
	eq(jsonEscapeMinimal("a\"b"), "a\\\"b", "escape quote");
	eq(jsonEscapeMinimal("a\\b"), "a\\\\b", "escape backslash");
	eq(encodeEvent("setName", "\"Ada\""), "42[\"setName\",\"Ada\"]", "escape roundtrip");

	std::printf("\n%d passed, %d failed\n", passed, failed);
	return failed > 0 ? 1 : 0;
}
