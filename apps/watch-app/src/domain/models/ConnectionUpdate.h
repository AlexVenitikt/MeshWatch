#pragma once

#include <QMetaType>
#include <QString>

#include "AppTypes.h"

struct ConnectionUpdate {
    AppTypes::ConnectionState state = AppTypes::DisconnectedState;
    QString label;
    bool staleData = true;
    QString lastSyncLabel;
};

Q_DECLARE_METATYPE(ConnectionUpdate)
