#pragma once

#include "BridgeSyncClient.h"

class MockBridgeSyncClient : public BridgeSyncClient {
    Q_OBJECT

public:
    explicit MockBridgeSyncClient(QObject *parent = nullptr);

    void start() override;

public slots:
    void submitCommand(const WatchCommand &command) override;

private:
    void emitMockSnapshot();
};
