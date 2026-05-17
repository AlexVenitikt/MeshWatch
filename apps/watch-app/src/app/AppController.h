#pragma once

#include <QObject>

#include "../domain/models/CommandResult.h"
#include "../domain/models/ConnectionUpdate.h"
#include "../domain/models/DirectPairingRequest.h"
#include "../domain/models/DirectPairingResult.h"
#include "../domain/models/MessageSummary.h"
#include "../domain/models/SyncSnapshot.h"
#include "../domain/models/WatchCommand.h"

class BridgeSyncClient;
class DirectBleClient;

class AppController : public QObject {
    Q_OBJECT

public:
    explicit AppController(QObject *parent = nullptr);

    void startMockFlow();

public slots:
    void submitCommand(const WatchCommand &command);
    void pairDirectNode(const DirectPairingRequest &request);

signals:
    void initialSnapshotReady(const SyncSnapshot &snapshot);
    void connectionStateChanged(const ConnectionUpdate &update);
    void messageReceived(const MessageSummary &message, const QString &lastSyncLabel);
    void nodeUpdated(const NodeSummary &node, const QString &lastSyncLabel);
    void commandResultReady(const CommandResult &result);
    void directPairingFinished(const DirectPairingResult &result);

private:
    BridgeSyncClient *m_bridgeClient;
    DirectBleClient *m_directBleClient;
};
