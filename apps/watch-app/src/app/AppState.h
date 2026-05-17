#pragma once

#include <QAbstractListModel>
#include <QObject>
#include <QSettings>
#include <QTimer>
#include <QStringList>
#include <QVector>

#include "../domain/models/ConnectionUpdate.h"
#include "../domain/models/CommandResult.h"
#include "../domain/models/DirectPairingRequest.h"
#include "../domain/models/DirectPairingResult.h"
#include "../domain/models/MessageSummary.h"
#include "../domain/models/NodeSummary.h"
#include "../domain/models/SyncSnapshot.h"
#include "../domain/models/WatchCommand.h"

class NodeListModel;
class MessageListModel;

class AppState : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString appTitle READ appTitle CONSTANT)
    Q_PROPERTY(QString activeScreen READ activeScreen NOTIFY activeScreenChanged)
    Q_PROPERTY(QString modeLabel READ modeLabel NOTIFY stateChanged)
    Q_PROPERTY(QString modeValue READ modeValue NOTIFY stateChanged)
    Q_PROPERTY(int mode READ mode NOTIFY stateChanged)
    Q_PROPERTY(bool modeSheetOpen READ modeSheetOpen NOTIFY stateChanged)
    Q_PROPERTY(bool selectingDirectNode READ selectingDirectNode NOTIFY stateChanged)
    Q_PROPERTY(bool pinEntryOpen READ pinEntryOpen NOTIFY stateChanged)
    Q_PROPERTY(bool pairingStatusOpen READ pairingStatusOpen NOTIFY stateChanged)
    Q_PROPERTY(bool sosConfirmOpen READ sosConfirmOpen NOTIFY stateChanged)
    Q_PROPERTY(bool commandStatusOpen READ commandStatusOpen NOTIFY stateChanged)
    Q_PROPERTY(QString connectionLabel READ connectionLabel NOTIFY stateChanged)
    Q_PROPERTY(int connectionState READ connectionState NOTIFY stateChanged)
    Q_PROPERTY(QString lastSyncLabel READ lastSyncLabel NOTIFY stateChanged)
    Q_PROPERTY(QString latestMessage READ latestMessage NOTIFY stateChanged)
    Q_PROPERTY(QString latestMessageSender READ latestMessageSender NOTIFY stateChanged)
    Q_PROPERTY(QString statusHeadline READ statusHeadline NOTIFY stateChanged)
    Q_PROPERTY(int nodeCount READ nodeCount NOTIFY stateChanged)
    Q_PROPERTY(int unreadCount READ unreadCount NOTIFY stateChanged)
    Q_PROPERTY(bool staleData READ staleData NOTIFY stateChanged)
    Q_PROPERTY(QAbstractListModel* nodeModel READ nodeModel CONSTANT)
    Q_PROPERTY(QAbstractListModel* messageModel READ messageModel CONSTANT)
    Q_PROPERTY(QString selectedNodeName READ selectedNodeName NOTIFY stateChanged)
    Q_PROPERTY(QString selectedNodeRole READ selectedNodeRole NOTIFY stateChanged)
    Q_PROPERTY(QString selectedNodeBattery READ selectedNodeBattery NOTIFY stateChanged)
    Q_PROPERTY(QString selectedNodeLastHeard READ selectedNodeLastHeard NOTIFY stateChanged)
    Q_PROPERTY(QString selectedNodeHops READ selectedNodeHops NOTIFY stateChanged)
    Q_PROPERTY(QString selectedNodeSignal READ selectedNodeSignal NOTIFY stateChanged)
    Q_PROPERTY(QString selectedNodePosition READ selectedNodePosition NOTIFY stateChanged)
    Q_PROPERTY(bool selectedNodeFavorite READ selectedNodeFavorite NOTIFY stateChanged)
    Q_PROPERTY(QString selectedNodeId READ selectedNodeId NOTIFY stateChanged)
    Q_PROPERTY(QString selectedDirectNodeLabel READ selectedDirectNodeLabel NOTIFY stateChanged)
    Q_PROPERTY(QString pendingPairNodeLabel READ pendingPairNodeLabel NOTIFY stateChanged)
    Q_PROPERTY(QString pinCodeDisplay READ pinCodeDisplay NOTIFY stateChanged)
    Q_PROPERTY(bool canSubmitPin READ canSubmitPin NOTIFY stateChanged)
    Q_PROPERTY(QString pairingStatusTitle READ pairingStatusTitle NOTIFY stateChanged)
    Q_PROPERTY(QString pairingStatusMessage READ pairingStatusMessage NOTIFY stateChanged)
    Q_PROPERTY(bool pairingBusy READ pairingBusy NOTIFY stateChanged)
    Q_PROPERTY(QString quickReplyTargetLabel READ quickReplyTargetLabel NOTIFY stateChanged)
    Q_PROPERTY(QString commandStatusTitle READ commandStatusTitle NOTIFY stateChanged)
    Q_PROPERTY(QString commandStatusMessage READ commandStatusMessage NOTIFY stateChanged)
    Q_PROPERTY(bool commandBusy READ commandBusy NOTIFY stateChanged)
    Q_PROPERTY(QString diagnosticsLastCommand READ diagnosticsLastCommand NOTIFY stateChanged)
    Q_PROPERTY(QStringList diagnosticsJournal READ diagnosticsJournal NOTIFY stateChanged)
    Q_PROPERTY(QString connectionStateLabel READ connectionStateLabel NOTIFY stateChanged)
    Q_PROPERTY(QString recoveryHint READ recoveryHint NOTIFY stateChanged)
    Q_PROPERTY(bool fallbackSuggestionVisible READ fallbackSuggestionVisible NOTIFY stateChanged)
    Q_PROPERTY(QStringList availableModeOptions READ availableModeOptions CONSTANT)
    Q_PROPERTY(QStringList availableDirectNodes READ availableDirectNodes NOTIFY stateChanged)
    Q_PROPERTY(QStringList pinPadDigits READ pinPadDigits CONSTANT)
    Q_PROPERTY(QStringList quickReplies READ quickReplies CONSTANT)

public:
    explicit AppState(QObject *parent = nullptr);

    QString appTitle() const;
    QString activeScreen() const;
    QString modeLabel() const;
    QString modeValue() const;
    int mode() const;
    bool modeSheetOpen() const;
    bool selectingDirectNode() const;
    bool pinEntryOpen() const;
    bool pairingStatusOpen() const;
    bool sosConfirmOpen() const;
    bool commandStatusOpen() const;
    QString connectionLabel() const;
    int connectionState() const;
    QString lastSyncLabel() const;
    QString latestMessage() const;
    QString latestMessageSender() const;
    QString statusHeadline() const;
    int nodeCount() const;
    int unreadCount() const;
    bool staleData() const;
    QAbstractListModel *nodeModel() const;
    QAbstractListModel *messageModel() const;
    QString selectedNodeName() const;
    QString selectedNodeRole() const;
    QString selectedNodeBattery() const;
    QString selectedNodeLastHeard() const;
    QString selectedNodeHops() const;
    QString selectedNodeSignal() const;
    QString selectedNodePosition() const;
    bool selectedNodeFavorite() const;
    QString selectedNodeId() const;
    QString selectedDirectNodeLabel() const;
    QString pendingPairNodeLabel() const;
    QString pinCodeDisplay() const;
    bool canSubmitPin() const;
    QString pairingStatusTitle() const;
    QString pairingStatusMessage() const;
    bool pairingBusy() const;
    QString quickReplyTargetLabel() const;
    QString commandStatusTitle() const;
    QString commandStatusMessage() const;
    bool commandBusy() const;
    QString diagnosticsLastCommand() const;
    QStringList diagnosticsJournal() const;
    QString connectionStateLabel() const;
    QString recoveryHint() const;
    bool fallbackSuggestionVisible() const;
    QStringList availableModeOptions() const;
    QStringList availableDirectNodes() const;
    QStringList pinPadDigits() const;
    QStringList quickReplies() const;

    Q_INVOKABLE void navigateTo(const QString &screen);
    Q_INVOKABLE bool isScreenActive(const QString &screen) const;
    Q_INVOKABLE void selectNode(const QString &nodeId);
    Q_INVOKABLE void navigateHorizontal(int delta);
    Q_INVOKABLE void openModeSheet();
    Q_INVOKABLE void closeModeSheet();
    Q_INVOKABLE void selectModeOption(const QString &modeOption);
    Q_INVOKABLE void selectDirectNode(const QString &nodeName);
    Q_INVOKABLE void appendPinDigit(const QString &digit);
    Q_INVOKABLE void erasePinDigit();
    Q_INVOKABLE void cancelPinEntry();
    Q_INVOKABLE void submitPinEntry();
    Q_INVOKABLE void dismissPairingStatus();
    Q_INVOKABLE void openMessage(const QString &messageId);
    Q_INVOKABLE void sendQuickReply(const QString &replyText);
    Q_INVOKABLE void confirmSos();
    Q_INVOKABLE void cancelSos();
    Q_INVOKABLE void toggleSelectedNodeFavorite();
    Q_INVOKABLE void requestSelectedNodeDetails();
    Q_INVOKABLE void requestSelectedNodeTelemetry();
    Q_INVOKABLE void acceptFallbackSuggestion();
    Q_INVOKABLE void dismissCommandStatus();

public slots:
    void applyInitialSnapshot(const SyncSnapshot &snapshot);
    void applyConnectionState(const ConnectionUpdate &update);
    void applyIncomingMessage(const MessageSummary &message, const QString &lastSyncLabel);
    void applyNodeUpdate(const NodeSummary &node, const QString &lastSyncLabel);
    void applyCommandResult(const CommandResult &result);
    void applyDirectPairingResult(const DirectPairingResult &result);

signals:
    void activeScreenChanged();
    void stateChanged();
    void commandRequested(const WatchCommand &command);
    void directPairingRequested(const DirectPairingRequest &request);

private:
    void rebuildDerivedState();
    const NodeSummary *selectedNode() const;
    QString resolveReplyTarget() const;
    QString resolveReplyTargetId() const;
    QString nextCorrelationId();
    QString cacheFilePath() const;
    QString formatSyncAge(qint64 timestampMs) const;
    void refreshFreshness();
    void appendJournal(const QString &entry);
    void saveCache() const;
    void loadCache();
    void saveSettings() const;
    void loadSettings();
    void applyFavoriteOverrides();
    void beginCommandDispatch(
        WatchCommand::Type commandType,
        const QString &commandLabel,
        const QString &targetNodeId,
        const QString &targetNodeName,
        bool alertCommand,
        const QString &textPayload = QString(),
        const QString &modeIntent = QString());

    QString m_activeScreen;
    NodeListModel *m_nodeModel;
    MessageListModel *m_messageModel;
    QStringList m_quickReplies;
    QStringList m_modeOptions;
    QStringList m_pinPadDigits;
    AppTypes::Mode m_mode;
    AppTypes::ConnectionState m_connectionState;
    QString m_modeLabel;
    QString m_modeValue;
    QString m_connectionLabel;
    QString m_lastSyncLabel;
    QString m_latestMessage;
    QString m_latestMessageSender;
    QString m_statusHeadline;
    bool m_staleData;
    int m_unreadCount;
    bool m_modeSheetOpen;
    bool m_selectingDirectNode;
    bool m_pinEntryOpen;
    bool m_pairingStatusOpen;
    bool m_pairingBusy;
    bool m_sosConfirmOpen;
    bool m_commandStatusOpen;
    bool m_commandBusy;
    QString m_selectedNodeId;
    QString m_selectedDirectNodeLabel;
    QString m_pendingPairNodeLabel;
    QString m_pinCode;
    QString m_pairingStatusTitle;
    QString m_pairingStatusMessage;
    QString m_quickReplyTargetLabel;
    QString m_commandStatusTitle;
    QString m_commandStatusMessage;
    QString m_diagnosticsLastCommand;
    QStringList m_diagnosticsJournal;
    QString m_pendingCommandCorrelationId;
    QStringList m_favoriteNodeIds;
    QVector<MessageSummary> m_messages;
    qint64 m_lastSyncEpochMs;
    QTimer *m_freshnessTimer;
    mutable QSettings m_settings;
};
