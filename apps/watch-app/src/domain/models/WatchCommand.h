#pragma once

#include <QMetaType>
#include <QString>

struct WatchCommand {
    enum Type {
        SendQuickMessage,
        SendAlertMessage,
        RequestNodeList,
        RequestNodeDetails,
        RequestTelemetry,
        MarkMessageRead,
        SetFavoriteNode,
        SwitchModeIntent
    };

    QString correlationId;
    Type type = SendQuickMessage;
    QString targetNodeId;
    QString targetNodeName;
    QString textPayload;
    QString modeIntent;
    bool favoriteState = false;
};

Q_DECLARE_METATYPE(WatchCommand)
