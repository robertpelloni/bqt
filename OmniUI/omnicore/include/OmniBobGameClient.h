// OmniBobGameClient.h
// Qt adapter: wires OmniWebSocket (QWebSocket text transport) to
// BobGameSession (engine.io handshake + lobby commands). This is the
// native-bridge client the BQt desktop app embeds.
//
// Layering:
//   OmniWebSocket  <->  OmniBobGameClient  <->  BobGameSession  <->  server
//   (QWebSocket)        (Qt glue)              (pure C++, tested)
//
// Build this TU only when Qt / BobUIWebSockets is available. The session and
// protocol headers stay Qt-free and are unit-tested standalone.

#ifndef OMNI_BOB_GAME_CLIENT_H
#define OMNI_BOB_GAME_CLIENT_H

#include "OmniBobGameSession.h"
#include "OmniWebSocket.h"

#include <QObject>
#include <QString>
#include <functional>

namespace omni {
namespace bobgame {

/// Qt-facing native bridge client for wss://ws.bobsgame.com.
///
/// Usage:
///   auto* client = new OmniBobGameClient(this);
///   connect(client, &OmniBobGameClient::serverEvent, this, &MyScene::onNet);
///   client->connectToServer("wss://ws.bobsgame.com");
///   client->setName("Ada");
///   client->listRooms();
class OmniBobGameClient : public QObject {
	Q_OBJECT
	Q_PROPERTY(bool isReady READ isReady NOTIFY readyChanged)
	Q_PROPERTY(QString sid READ sid NOTIFY readyChanged)

public:
	explicit OmniBobGameClient(QObject* parent = nullptr)
		: QObject(parent) {
		setObjectName("OmniBobGameClient");

		session_.setSendSink([this](const std::string& frame) {
			// BobGameSession only produces complete text frames.
			websocket_.sendMessage(QString::fromStdString(frame));
		});
		session_.setEventSink([this](const std::string& event, const std::string& dataJson) {
			emit serverEvent(QString::fromStdString(event),
			                 QString::fromStdString(dataJson));
		});
		session_.setStateSink([this](SessionState st) {
			Q_UNUSED(st);
			emit readyChanged();
		});

		connect(&websocket_, &OmniWebSocket::isConnectedChanged, this,
		        &OmniBobGameClient::onTransportToggled);
		connect(&websocket_, &OmniWebSocket::messageReceived, this,
		        &OmniBobGameClient::onTransportText);
		connect(&websocket_, &OmniWebSocket::errorOccurred, this,
		        &OmniBobGameClient::onTransportError);
	}

	/// Open the WebSocket. Handshake completes asynchronously; watch
	/// `readyChanged` / `isReady` before calling lobby commands.
	void connectToServer(const QString& url) {
		websocket_.connectToServer(url);
	}

	void disconnectFromServer() {
		websocket_.disconnectFromServer();
		session_.onTransportClose();
		emit readyChanged();
	}

	bool isReady() const { return session_.state() == SessionState::Ready; }

	QString sid() const {
		return QString::fromStdString(session_.openInfo().sid);
	}

	long pingIntervalMs() const { return session_.openInfo().pingIntervalMs; }

	// ---- Lobby / identity commands (no-ops unless Ready) ----

	bool setName(const QString& name) {
		return session_.setName(name.toStdString());
	}
	bool listRooms() { return session_.listRooms(); }
	bool createRoom(const QString& optionsJson) {
		return session_.createRoom(optionsJson.toStdString());
	}
	bool joinRoom(const QString& id, const QString& password = QString(),
	              bool spectator = false) {
		return session_.joinRoom(id.toStdString(), password.toStdString(), spectator);
	}
	bool sendFrame(const QString& stateJson) {
		return session_.sendFrame(stateJson.toStdString());
	}
	bool sendGarbage(int amount) { return session_.sendGarbage(amount); }
	bool reportScore(const QString& reportJson) {
		return session_.reportScore(reportJson.toStdString());
	}
	bool sendChat(const QString& message, const QString& channel = QStringLiteral("room")) {
		return session_.sendChat(message.toStdString(), channel.toStdString());
	}

	/// Client-initiated liveness probe (Engine.IO ping).
	void ping() { session_.ping(); }

signals:
	/// Fired for every Socket.IO server event. `dataJson` is the raw JSON
	/// argument (empty string when the event had no payload).
	void serverEvent(const QString& event, const QString& dataJson);
	void readyChanged();
	void transportError(const QString& message);

private slots:
	void onTransportToggled() {
		if (websocket_.isConnected()) {
			session_.onTransportOpen();
		} else {
			session_.onTransportClose();
		}
		emit readyChanged();
	}

	void onTransportText(const QString& message) {
		session_.onTransportText(message.toStdString());
	}

	void onTransportError(const QString& message) {
		session_.onTransportClose();
		emit readyChanged();
		emit transportError(message);
	}

private:
	OmniWebSocket websocket_;
	BobGameSession session_;
};

}  // namespace bobgame
}  // namespace omni

#endif  // OMNI_BOB_GAME_CLIENT_H
