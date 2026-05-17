#include "MockDirectBleClient.h"

#include <QTimer>

MockDirectBleClient::MockDirectBleClient(QObject *parent)
    : DirectBleClient(parent) {}

void MockDirectBleClient::pairNode(const DirectPairingRequest &request) {
    QTimer::singleShot(1400, this, [this, request]() {
        DirectPairingResult result;
        result.nodeName = request.nodeName;

        if (request.pinCode == QStringLiteral("123456")) {
            result.success = true;
            result.title = QStringLiteral("Connected");
            result.message = QStringLiteral("%1 ready").arg(request.nodeName);
        } else {
            result.success = false;
            result.title = QStringLiteral("PIN rejected");
            result.message = QStringLiteral("Check the 6-digit BLE PIN and try again.");
        }

        emit pairingFinished(result);
    });
}
