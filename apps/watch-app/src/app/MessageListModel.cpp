#include "MessageListModel.h"

#include <utility>

MessageListModel::MessageListModel(QObject *parent)
    : QAbstractListModel(parent) {}

int MessageListModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) {
        return 0;
    }

    return m_messages.size();
}

QVariant MessageListModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= m_messages.size()) {
        return {};
    }

    const MessageSummary &message = m_messages.at(index.row());
    switch (role) {
    case IdRole:
        return message.id;
    case SenderRole:
        return message.fromNodeName;
    case TextRole:
        return message.text;
    case UnreadRole:
        return message.unread;
    default:
        return {};
    }
}

QHash<int, QByteArray> MessageListModel::roleNames() const {
    return {
        {IdRole, "messageId"},
        {SenderRole, "sender"},
        {TextRole, "body"},
        {UnreadRole, "unread"}
    };
}

void MessageListModel::setMessages(QVector<MessageSummary> messages) {
    beginResetModel();
    m_messages = std::move(messages);
    endResetModel();
}

void MessageListModel::prependMessage(const MessageSummary &message) {
    beginInsertRows(QModelIndex(), 0, 0);
    m_messages.prepend(message);
    endInsertRows();
}

bool MessageListModel::markRead(const QString &messageId) {
    for (int i = 0; i < m_messages.size(); ++i) {
        if (m_messages[i].id != messageId) {
            continue;
        }

        if (!m_messages[i].unread) {
            return false;
        }

        m_messages[i].unread = false;
        const QModelIndex changedIndex = index(i);
        emit dataChanged(changedIndex, changedIndex, {UnreadRole});
        return true;
    }

    return false;
}
