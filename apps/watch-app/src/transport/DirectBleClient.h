#pragma once

#include <QObject>

#include "../domain/models/DirectPairingRequest.h"
#include "../domain/models/DirectPairingResult.h"

class DirectBleClient : public QObject {
    Q_OBJECT

public:
    explicit DirectBleClient(QObject *parent = nullptr)
        : QObject(parent) {}
    ~DirectBleClient() override = default;

public slots:
    virtual void pairNode(const DirectPairingRequest &request) = 0;

signals:
    void pairingFinished(const DirectPairingResult &result);
};
