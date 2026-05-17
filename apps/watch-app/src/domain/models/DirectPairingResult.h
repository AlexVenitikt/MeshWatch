#pragma once

#include <QMetaType>
#include <QString>

struct DirectPairingResult {
    bool success = false;
    QString nodeName;
    QString title;
    QString message;
};

Q_DECLARE_METATYPE(DirectPairingResult)
