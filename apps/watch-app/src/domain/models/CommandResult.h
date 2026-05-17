#pragma once

#include <QMetaType>
#include <QString>

#include "AppTypes.h"
#include "WatchCommand.h"

struct CommandResult {
    QString correlationId;
    WatchCommand::Type commandType = WatchCommand::SendQuickMessage;
    bool success = false;
    bool alert = false;
    QString title;
    QString message;
    AppTypes::Mode mode = AppTypes::DisconnectedMode;
    QString modeLabel;
    QString modeValue;
    AppTypes::ConnectionState connectionState = AppTypes::DisconnectedState;
    QString connectionLabel;
    bool staleData = true;
};

Q_DECLARE_METATYPE(CommandResult)
