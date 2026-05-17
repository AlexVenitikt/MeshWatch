#pragma once

#include <QString>
#include <QMetaType>

struct MessageSummary {
    QString id;
    QString fromNodeName;
    QString text;
    bool unread = false;
};

Q_DECLARE_METATYPE(MessageSummary)
