#pragma once

#include <QMetaType>
#include <QVector>

#include "AppTypes.h"
#include "ConnectionUpdate.h"
#include "MessageSummary.h"
#include "NodeSummary.h"

struct SyncSnapshot {
    AppTypes::Mode mode = AppTypes::DisconnectedMode;
    QString modeLabel;
    QString modeValue;
    ConnectionUpdate connection;
    QVector<NodeSummary> nodes;
    QVector<MessageSummary> messages;
};

Q_DECLARE_METATYPE(SyncSnapshot)
