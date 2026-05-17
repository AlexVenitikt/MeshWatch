#pragma once

#include "DirectBleClient.h"

class MockDirectBleClient : public DirectBleClient {
    Q_OBJECT

public:
    explicit MockDirectBleClient(QObject *parent = nullptr);

public slots:
    void pairNode(const DirectPairingRequest &request) override;
};
