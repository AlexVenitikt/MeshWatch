#pragma once

#include <QAbstractListModel>
#include <QVector>

#include "../domain/models/MessageSummary.h"

class MessageListModel : public QAbstractListModel {
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        SenderRole,
        TextRole,
        UnreadRole
    };

    explicit MessageListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setMessages(QVector<MessageSummary> messages);
    void prependMessage(const MessageSummary &message);
    bool markRead(const QString &messageId);

private:
    QVector<MessageSummary> m_messages;
};
