// test_omni_bobgame_session.cpp
// Unit tests for OmniBobGameSession.h (engine.io handshake + lobby session).
// Build:  g++ -std=c++17 -I../omnicore/include -o test_omni_bobgame_session test_omni_bobgame_session.cpp
// Run:    ./test_omni_bobgame_session

#include "OmniBobGameSession.h"

#include <cstdio>
#include <string>
#include <vector>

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
	std::printf("parseOpen\n");
	{
		OpenInfo info;
		ok(parseOpen("0{\"sid\":\"abc123\",\"upgrades\":[],\"pingInterval\":25000,\"pingTimeout\":20000}", info),
		   "parse open packet");
		eq(info.sid, "abc123", "open sid");
		ok(info.pingIntervalMs == 25000, "open pingInterval 25000");
		ok(info.pingTimeoutMs == 20000, "open pingTimeout 20000");
	}
	{
		OpenInfo info;
		ok(!parseOpen("2", info), "ping is not open");
		ok(!parseOpen("42[\"x\"]", info), "event is not open");
		ok(!parseOpen("", info), "empty is not open");
	}

	std::printf("\nclassifiers\n");
	ok(isPingFrame("2"), "isPingFrame 2");
	ok(!isPingFrame("22"), "isPingFrame 22 false");
	ok(isPongFrame("3"), "isPongFrame 3");
	ok(isCloseFrame("1"), "isCloseFrame 1");
	ok(isOpenFrame("0{"), "isOpenFrame");
	ok(isConnectFrame("40"), "isConnectFrame 40");
	ok(isConnectFrame("40{\"sid\":\"x\"}"), "isConnectFrame 40{...}");
	ok(isConnectErrorFrame("44"), "isConnectErrorFrame 44");
	ok(isEventFrame("42[\"setName\",\"A\"]"), "isEventFrame");

	std::printf("\nhandshake sequence\n");
	{
		BobGameSession s;
		std::vector<std::string> sent;
		std::vector<std::string> states;
		s.setSendSink([&](const std::string& f) { sent.push_back(f); });
		s.setStateSink([&](SessionState st) {
			states.push_back(std::to_string(static_cast<int>(st)));
		});

		ok(s.state() == SessionState::Idle, "initial state Idle");
		s.onTransportOpen();
		ok(s.state() == SessionState::TransportUp, "transport open -> TransportUp");
		ok(sent.empty(), "no frames sent before OPEN");

		s.onTransportText("0{\"sid\":\"s1\",\"pingInterval\":25000,\"pingTimeout\":20000}");
		ok(s.state() == SessionState::AwaitingConnect, "OPEN -> AwaitingConnect");
		ok(s.openInfo().sid == "s1", "sid captured");
		ok(sent.size() == 1, "one frame sent after OPEN");
		eq(sent.at(0), "40", "sent CONNECT 40");

		s.onTransportText("40{\"sid\":\"s1\"}");
		ok(s.state() == SessionState::Ready, "40 -> Ready");
	}

	std::printf("\nping/pong keepalive\n");
	{
		BobGameSession s;
		std::vector<std::string> sent;
		s.setSendSink([&](const std::string& f) { sent.push_back(f); });
		s.onTransportOpen();
		s.onTransportText("0{\"sid\":\"s\"}");
		sent.clear();
		s.onTransportText("2");
		ok(sent.size() == 1, "ping produced one reply");
		eq(sent.at(0), "3", "replied with pong 3");
		s.onTransportText("3");
		ok(sent.size() == 1, "server pong ignored");
	}

	std::printf("\nevent dispatch\n");
	{
		BobGameSession s;
		std::vector<std::string> sent;
		std::vector<std::pair<std::string, std::string>> events;
		s.setSendSink([&](const std::string& f) { sent.push_back(f); });
		s.setEventSink([&](const std::string& e, const std::string& d) {
			events.emplace_back(e, d);
		});
		s.onTransportOpen();
		s.onTransportText("0{\"sid\":\"s\"}");
		s.onTransportText("40");

		s.onTransportText("42[\"profile\",{\"name\":\"Ada\",\"elo\":1000}]");
		ok(events.size() == 1, "one event delivered");
		eq(events.at(0).first, "profile", "event name profile");
		eq(events.at(0).second, "{\"name\":\"Ada\",\"elo\":1000}", "event data");

		s.onTransportText("42[\"roomList\",[]]");
		ok(events.size() == 2, "second event delivered");
		eq(events.at(0).first, "profile", "first event preserved");
		eq(events.at(1).first, "roomList", "second event name");
	}

	std::printf("\nlobby commands (only after Ready)\n");
	{
		BobGameSession s;
		std::vector<std::string> sent;
		s.setSendSink([&](const std::string& f) { sent.push_back(f); });

		ok(!s.setName("Ada"), "setName rejected before handshake");

		s.onTransportOpen();
		s.onTransportText("0{\"sid\":\"s\"}");
		s.onTransportText("40");
		sent.clear();

		ok(s.setName("Ada"), "setName accepted in Ready");
		eq(sent.at(0), "42[\"setName\",\"Ada\"]", "setName frame");

		sent.clear();
		ok(s.listRooms(), "listRooms accepted");
		eq(sent.at(0), "42[\"listRooms\"]", "listRooms frame");

		sent.clear();
		ok(s.joinRoom("r1", "pw", false), "joinRoom accepted");
		eq(sent.at(0), "42[\"joinRoom\",{\"id\":\"r1\",\"password\":\"pw\"}]", "joinRoom frame");

		sent.clear();
		ok(s.joinRoom("r2", "", true), "joinRoom spectator accepted");
		eq(sent.at(0), "42[\"joinRoom\",{\"id\":\"r2\",\"spectator\":true}]", "joinRoom spectator frame");

		sent.clear();
		ok(s.sendFrame("{\"x\":1}"), "sendFrame accepted");
		eq(sent.at(0), "42[\"frame\",{\"x\":1}]", "sendFrame frame");

		sent.clear();
		ok(s.sendGarbage(4), "sendGarbage accepted");
		eq(sent.at(0), "42[\"garbage\",4]", "sendGarbage frame");

		sent.clear();
		ok(s.sendChat("hi", "global"), "sendChat accepted");
		eq(sent.at(0), "42[\"chatMessage\",{\"channel\":\"global\",\"message\":\"hi\"}]",
		   "sendChat frame");
	}

	std::printf("\nclose / errors\n");
	{
		BobGameSession s;
		std::vector<std::string> sent;
		s.setSendSink([&](const std::string& f) { sent.push_back(f); });
		s.onTransportOpen();
		s.onTransportText("0{\"sid\":\"s\"}");
		s.onTransportText("40");
		ok(s.state() == SessionState::Ready, "ready before close");
		s.onTransportText("1");
		ok(s.state() == SessionState::Closed, "close frame -> Closed");
		ok(!s.setName("Ada"), "setName rejected after close");
		s.onTransportText("42[\"profile\",{}]");
		// No crash; event sink not called after close (no sink set anyway).
		ok(s.state() == SessionState::Closed, "stays closed");
	}
	{
		BobGameSession s;
		s.onTransportOpen();
		s.onTransportText("0{\"sid\":\"s\"}");
		s.onTransportText("44{\"message\":\"auth\"}");
		ok(s.state() == SessionState::Closed, "connect_error -> Closed");
	}
	{
		BobGameSession s;
		s.onTransportClose();
		ok(s.state() == SessionState::Closed, "transport close -> Closed");
	}

	std::printf("\nclient ping\n");
	{
		BobGameSession s;
		std::vector<std::string> sent;
		s.setSendSink([&](const std::string& f) { sent.push_back(f); });
		s.onTransportOpen();
		s.onTransportText("0{\"sid\":\"s\"}");
		s.onTransportText("40");
		sent.clear();
		s.ping();
		eq(sent.at(0), "2", "client ping is 2");
	}

	std::printf("\n%d passed, %d failed\n", passed, failed);
	return failed > 0 ? 1 : 0;
}
