#pragma once

#include <QMetaType>
#include <QString>

struct DirectPairingRequest {
    QString nodeName;
    QString pinCode;
};

Q_DECLARE_METATYPE(DirectPairingRequest)
