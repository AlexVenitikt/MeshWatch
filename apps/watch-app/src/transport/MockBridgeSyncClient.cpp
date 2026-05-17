#include "MockBridgeSyncClient.h"

#include <QTimer>

#include "../domain/models/AppTypes.h"
#include "../domain/models/NodeSummary.h"

MockBridgeSyncClient::MockBridgeSyncClient(QObject *parent)
    : BridgeSyncClient(parent) {}

void MockBridgeSyncClient::start() {
    QTimer::singleShot(250, this, [this]() {
        emitMockSnapshot();
    });

    QTimer::singleShot(2400, this, [this]() {
        emit connectionStateChanged(ConnectionUpdate{
            AppTypes::SyncingState,
            QStringLiteral("Syncing"),
            false,
            QStringLiteral("Just now")
        });
    });

    QTimer::singleShot(4200, this, [this]() {
        emit messageReceived(
            MessageSummary{
                QStringLiteral("msg-base-2"),
                QStringLiteral("Base-Alpha"),
                QStringLiteral("Battery check complete"),
                true
            },
            QStringLiteral("Just now"));
    });
}

void MockBridgeSyncClient::submitCommand(const WatchCommand &command) {
    QTimer::singleShot(850, this, [this, command]() {
        CommandResult result;
        result.correlationId = command.correlationId;
        result.commandType = command.type;

        switch (command.type) {
        case WatchCommand::SendQuickMessage:
            result.success = true;
            result.title = QStringLiteral("Delivered");
            result.message = QStringLiteral("\"%1\" sent to %2")
                .arg(command.textPayload, command.targetNodeName);
            break;
        case WatchCommand::SendAlertMessage:
            result.success = true;
            result.alert = true;
            result.title = QStringLiteral("Alert sent");
            result.message = QStringLiteral("SOS alert sent to %1").arg(command.targetNodeName);
            break;
        case WatchCommand::MarkMessageRead:
            result.success = true;
            result.title = QStringLiteral("Marked read");
            result.message = QStringLiteral("Message synced to bridge cache.");
            break;
        case WatchCommand::SetFavoriteNode:
            result.success = true;
            result.title = QStringLiteral("Favorite updated");
            result.message = command.favoriteState
                ? QStringLiteral("%1 pinned").arg(command.targetNodeName)
                : QStringLiteral("%1 unpinned").arg(command.targetNodeName);
            break;
        case WatchCommand::RequestNodeDetails:
            result.success = true;
            result.title = QStringLiteral("Node refreshed");
            result.message = QStringLiteral("%1 details updated").arg(command.targetNodeName);
            emit nodeUpdated(NodeSummary{
                command.targetNodeId,
                command.targetNodeName,
                QStringLiteral("Router"),
                QStringLiteral("Fresh details  just now"),
                91,
                QStringLiteral("just now"),
                QStringLiteral("1 hop"),
                QStringLiteral("RSSI -71  SNR 10.2"),
                QStringLiteral("55.75, 37.61"),
                AppTypes::HealthyNode,
                false
            }, QStringLiteral("Just now"));
            break;
        case WatchCommand::RequestTelemetry:
            result.success = true;
            result.title = QStringLiteral("Telemetry updated");
            result.message = QStringLiteral("%1 telemetry synced").arg(command.targetNodeName);
            emit nodeUpdated(NodeSummary{
                command.targetNodeId,
                command.targetNodeName,
                QStringLiteral("Router"),
                QStringLiteral("Battery 89%  just now"),
                89,
                QStringLiteral("just now"),
                QStringLiteral("1 hop"),
                QStringLiteral("RSSI -69  SNR 10.8"),
                QStringLiteral("55.75, 37.61"),
                AppTypes::HealthyNode,
                false
            }, QStringLiteral("Just now"));
            break;
        case WatchCommand::SwitchModeIntent:
            result.success = true;
            result.title = QStringLiteral("Mode ready");
            result.message = QStringLiteral("%1 active").arg(command.targetNodeName);
            result.mode = AppTypes::PhoneBridgeMode;
            result.modeLabel = QStringLiteral("Bridge Mode");
            result.modeValue = QStringLiteral("Phone");
            result.connectionState = AppTypes::ConnectedState;
            result.connectionLabel = QStringLiteral("Connected");
            result.staleData = false;
            emit connectionStateChanged(ConnectionUpdate{
                AppTypes::ConnectedState,
                QStringLiteral("Connected"),
                false,
                QStringLiteral("Just now")
            });
            break;
        default:
            result.success = true;
            result.title = QStringLiteral("Command sent");
            result.message = QStringLiteral("Bridge accepted the request.");
            break;
        }

        emit commandResultReady(result);
    });
}

void MockBridgeSyncClient::emitMockSnapshot() {
    const QVector<NodeSummary> nodes{
        NodeSummary{
            QStringLiteral("node-ranger-2"),
            QStringLiteral("Ranger-2"),
            QStringLiteral("Router"),
            QStringLiteral("Good signal  12s"),
            92,
            QStringLiteral("12s ago"),
            QStringLiteral("1 hop"),
            QStringLiteral("RSSI -74  SNR 9.5"),
            QStringLiteral("55.75, 37.61"),
            AppTypes::HealthyNode,
            false
        },
        NodeSummary{
            QStringLiteral("node-base-alpha"),
            QStringLiteral("Base-Alpha"),
            QStringLiteral("Base"),
            QStringLiteral("Battery 87%  34s"),
            87,
            QStringLiteral("34s ago"),
            QStringLiteral("0 hops"),
            QStringLiteral("RSSI -61  SNR 11.2"),
            QStringLiteral("55.76, 37.64"),
            AppTypes::HealthyNode,
            true
        },
        NodeSummary{
            QStringLiteral("node-scout-7"),
            QStringLiteral("Scout-7"),
            QStringLiteral("Client"),
            QStringLiteral("1 hop  1m"),
            54,
            QStringLiteral("1m ago"),
            QStringLiteral("1 hop"),
            QStringLiteral("RSSI -89  SNR 3.1"),
            QStringLiteral("Unavailable"),
            AppTypes::AttentionNode,
            false
        }
    };

    const QVector<MessageSummary> messages{
        MessageSummary{
            QStringLiteral("msg-ranger-1"),
            QStringLiteral("Ranger-2"),
            QStringLiteral("Need link check"),
            true
        }
    };

    emit initialSnapshotReady(SyncSnapshot{
        AppTypes::PhoneBridgeMode,
        QStringLiteral("Bridge Mode"),
        QStringLiteral("Phone"),
        ConnectionUpdate{
            AppTypes::ConnectedState,
            QStringLiteral("Connected"),
            false,
            QStringLiteral("12s ago")
        },
        nodes,
        messages
    });
}
