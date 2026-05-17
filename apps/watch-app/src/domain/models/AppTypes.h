#pragma once

#include <QObject>

class AppTypes {
    Q_GADGET

public:
    enum Mode {
        DisconnectedMode,
        PhoneBridgeMode,
        DirectNodeMode
    };
    Q_ENUM(Mode)

    enum ConnectionState {
        DisconnectedState,
        ConnectingState,
        ConnectedState,
        SyncingState,
        StaleState,
        DegradedState,
        ErrorState
    };
    Q_ENUM(ConnectionState)

    enum NodeStatus {
        HealthyNode,
        AttentionNode,
        StaleNode
    };
    Q_ENUM(NodeStatus)
};
