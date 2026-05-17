#include "AppController.h"

#include "../transport/BridgeSyncClient.h"
#include "../transport/DirectBleClient.h"
#include "../transport/MockDirectBleClient.h"
#include "../transport/MockBridgeSyncClient.h"

AppController::AppController(QObject *parent)
    : QObject(parent),
      m_bridgeClient(new MockBridgeSyncClient(this)),
      m_directBleClient(new MockDirectBleClient(this)) {
    QObject::connect(m_bridgeClient, &BridgeSyncClient::initialSnapshotReady,
                     this, &AppController::initialSnapshotReady);
    QObject::connect(m_bridgeClient, &BridgeSyncClient::connectionStateChanged,
                     this, &AppController::connectionStateChanged);
    QObject::connect(m_bridgeClient, &BridgeSyncClient::messageReceived,
                     this, &AppController::messageReceived);
    QObject::connect(m_bridgeClient, &BridgeSyncClient::commandResultReady,
                     this, &AppController::commandResultReady);
    QObject::connect(m_directBleClient, &DirectBleClient::pairingFinished,
                     this, &AppController::directPairingFinished);
}

void AppController::startMockFlow() {
    m_bridgeClient->start();
}

void AppController::submitCommand(const WatchCommand &command) {
    m_bridgeClient->submitCommand(command);
}

void AppController::pairDirectNode(const DirectPairingRequest &request) {
    m_directBleClient->pairNode(request);
}
