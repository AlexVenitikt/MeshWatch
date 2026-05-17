#pragma once

#include <QAbstractListModel>
#include <QVector>

#include "../domain/models/NodeSummary.h"

class NodeListModel : public QAbstractListModel {
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        RoleLabelRole,
        MetaRole,
        StatusRole,
        StatusColorRole,
        FavoriteRole
    };

    explicit NodeListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setNodes(QVector<NodeSummary> nodes);
    bool setFavorite(const QString &nodeId, bool favorite);
    bool updateNode(const NodeSummary &node);
    const QVector<NodeSummary> &nodes() const;

private:
    QVector<NodeSummary> m_nodes;
};
