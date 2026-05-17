#pragma once

#include <QString>
#include <QMetaType>

#include "AppTypes.h"

struct NodeSummary {
    QString id;
    QString name;
    QString roleLabel;
    QString metaLine;
    int batteryPercent = 0;
    QString lastHeardLabel;
    QString hopsLabel;
    QString signalLabel;
    QString positionLabel;
    AppTypes::NodeStatus status = AppTypes::HealthyNode;
    bool favorite = false;
};

Q_DECLARE_METATYPE(NodeSummary)
