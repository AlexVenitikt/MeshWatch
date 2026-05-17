#pragma once

#include <QObject>

#include "../domain/models/CommandResult.h"
#include "../domain/models/ConnectionUpdate.h"
#include "../domain/models/MessageSummary.h"
#include "../domain/models/NodeSummary.h"
#include "../domain/models/SyncSnapshot.h"
#include "../domain/models/WatchCommand.h"

class BridgeSyncClient : public QObject {
    Q_OBJECT

public:
    explicit BridgeSyncClient(QObject *parent = nullptr)
        : QObject(parent) {}
    ~BridgeSyncClient() override = default;

    virtual void start() = 0;

public slots:
    virtual void submitCommand(const WatchCommand &command) = 0;

signals:
    void initialSnapshotReady(const SyncSnapshot &snapshot);
    void connectionStateChanged(const ConnectionUpdate &update);
    void messageReceived(const MessageSummary &message, const QString &lastSyncLabel);
    void nodeUpdated(const NodeSummary &node, const QString &lastSyncLabel);
    void commandResultReady(const CommandResult &result);
};
