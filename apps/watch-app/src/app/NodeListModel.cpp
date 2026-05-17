#include "NodeListModel.h"

#include <utility>

NodeListModel::NodeListModel(QObject *parent)
    : QAbstractListModel(parent) {}

int NodeListModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) {
        return 0;
    }

    return m_nodes.size();
}

QVariant NodeListModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_nodes.size()) {
        return {};
    }

    const NodeSummary &node = m_nodes.at(index.row());
    switch (role) {
    case IdRole:
        return node.id;
    case NameRole:
        return node.name;
    case RoleLabelRole:
        return node.roleLabel;
    case MetaRole:
        return node.metaLine;
    case StatusRole:
        return static_cast<int>(node.status);
    case StatusColorRole:
        switch (node.status) {
        case AppTypes::HealthyNode:
            return QStringLiteral("#63f5bb");
        case AppTypes::AttentionNode:
            return QStringLiteral("#ffd166");
        case AppTypes::StaleNode:
            return QStringLiteral("#ff6b6b");
        }
        return QStringLiteral("#8eb2c2");
    case FavoriteRole:
        return node.favorite;
    default:
        return {};
    }
}

QHash<int, QByteArray> NodeListModel::roleNames() const {
    return {
        {IdRole, "nodeId"},
        {NameRole, "name"},
        {RoleLabelRole, "roleLabel"},
        {MetaRole, "metaLine"},
        {StatusRole, "status"},
        {StatusColorRole, "statusColor"},
        {FavoriteRole, "favorite"}
    };
}

void NodeListModel::setNodes(QVector<NodeSummary> nodes) {
    beginResetModel();
    m_nodes = std::move(nodes);
    endResetModel();
}

bool NodeListModel::setFavorite(const QString &nodeId, bool favorite) {
    for (int i = 0; i < m_nodes.size(); ++i) {
        if (m_nodes[i].id != nodeId) {
            continue;
        }

        if (m_nodes[i].favorite == favorite) {
            return false;
        }

        m_nodes[i].favorite = favorite;
        const QModelIndex changedIndex = index(i);
        emit dataChanged(changedIndex, changedIndex, {FavoriteRole});
        return true;
    }

    return false;
}

bool NodeListModel::updateNode(const NodeSummary &node) {
    for (int i = 0; i < m_nodes.size(); ++i) {
        if (m_nodes[i].id != node.id) {
            continue;
        }

        const bool favoriteState = m_nodes[i].favorite;
        m_nodes[i] = node;
        m_nodes[i].favorite = favoriteState;
        const QModelIndex changedIndex = index(i);
        emit dataChanged(changedIndex, changedIndex);
        return true;
    }

    return false;
}

const QVector<NodeSummary> &NodeListModel::nodes() const {
    return m_nodes;
}
