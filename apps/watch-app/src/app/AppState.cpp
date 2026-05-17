#include "AppState.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>
#include <QTimer>

#include "../domain/models/MessageSummary.h"
#include "../domain/models/NodeSummary.h"
#include "MessageListModel.h"
#include "NodeListModel.h"

namespace {
constexpr qint64 kStaleThresholdMs = 45 * 1000;

QJsonObject toJson(const NodeSummary &node) {
    QJsonObject object;
    object.insert(QStringLiteral("id"), node.id);
    object.insert(QStringLiteral("name"), node.name);
    object.insert(QStringLiteral("roleLabel"), node.roleLabel);
    object.insert(QStringLiteral("metaLine"), node.metaLine);
    object.insert(QStringLiteral("batteryPercent"), node.batteryPercent);
    object.insert(QStringLiteral("lastHeardLabel"), node.lastHeardLabel);
    object.insert(QStringLiteral("hopsLabel"), node.hopsLabel);
    object.insert(QStringLiteral("signalLabel"), node.signalLabel);
    object.insert(QStringLiteral("positionLabel"), node.positionLabel);
    object.insert(QStringLiteral("status"), static_cast<int>(node.status));
    object.insert(QStringLiteral("favorite"), node.favorite);
    return object;
}

NodeSummary nodeFromJson(const QJsonObject &object) {
    NodeSummary node;
    node.id = object.value(QStringLiteral("id")).toString();
    node.name = object.value(QStringLiteral("name")).toString();
    node.roleLabel = object.value(QStringLiteral("roleLabel")).toString();
    node.metaLine = object.value(QStringLiteral("metaLine")).toString();
    node.batteryPercent = object.value(QStringLiteral("batteryPercent")).toInt();
    node.lastHeardLabel = object.value(QStringLiteral("lastHeardLabel")).toString();
    node.hopsLabel = object.value(QStringLiteral("hopsLabel")).toString();
    node.signalLabel = object.value(QStringLiteral("signalLabel")).toString();
    node.positionLabel = object.value(QStringLiteral("positionLabel")).toString();
    node.status = static_cast<AppTypes::NodeStatus>(object.value(QStringLiteral("status")).toInt());
    node.favorite = object.value(QStringLiteral("favorite")).toBool();
    return node;
}

QJsonObject toJson(const MessageSummary &message) {
    QJsonObject object;
    object.insert(QStringLiteral("id"), message.id);
    object.insert(QStringLiteral("fromNodeName"), message.fromNodeName);
    object.insert(QStringLiteral("text"), message.text);
    object.insert(QStringLiteral("unread"), message.unread);
    return object;
}

MessageSummary messageFromJson(const QJsonObject &object) {
    MessageSummary message;
    message.id = object.value(QStringLiteral("id")).toString();
    message.fromNodeName = object.value(QStringLiteral("fromNodeName")).toString();
    message.text = object.value(QStringLiteral("text")).toString();
    message.unread = object.value(QStringLiteral("unread")).toBool();
    return message;
}
} // namespace

AppState::AppState(QObject *parent)
    : QObject(parent),
      m_activeScreen(QStringLiteral("dashboard")),
      m_nodeModel(new NodeListModel(this)),
      m_messageModel(new MessageListModel(this)),
      m_mode(AppTypes::DisconnectedMode),
      m_connectionState(AppTypes::DisconnectedState),
      m_modeLabel(QStringLiteral("Disconnected")),
      m_modeValue(QStringLiteral("None")),
      m_connectionLabel(QStringLiteral("Waiting")),
      m_lastSyncLabel(QStringLiteral("Never")),
      m_statusHeadline(QStringLiteral("Waiting for sync")),
      m_staleData(true),
      m_unreadCount(0),
      m_modeSheetOpen(false),
      m_selectingDirectNode(false),
      m_pinEntryOpen(false),
      m_pairingStatusOpen(false),
      m_pairingBusy(false),
      m_sosConfirmOpen(false),
      m_commandStatusOpen(false),
      m_commandBusy(false),
      m_modeOptions({
          QStringLiteral("Phone Bridge"),
          QStringLiteral("Direct BLE")
      }),
      m_pinPadDigits({
          QStringLiteral("1"),
          QStringLiteral("2"),
          QStringLiteral("3"),
          QStringLiteral("4"),
          QStringLiteral("5"),
          QStringLiteral("6"),
          QStringLiteral("7"),
          QStringLiteral("8"),
          QStringLiteral("9"),
          QStringLiteral("0")
      }),
      m_quickReplies({
          QStringLiteral("OK"),
          QStringLiteral("Accepted"),
          QStringLiteral("On site"),
          QStringLiteral("Check link"),
          QStringLiteral("Need help"),
          QStringLiteral("SOS")
      }),
      m_lastSyncEpochMs(0),
      m_freshnessTimer(new QTimer(this)),
      m_settings() {
    loadSettings();
    loadCache();
    m_freshnessTimer->setInterval(15000);
    QObject::connect(m_freshnessTimer, &QTimer::timeout, this, [this]() {
        refreshFreshness();
        emit stateChanged();
    });
    m_freshnessTimer->start();
}

QString AppState::appTitle() const {
    return QStringLiteral("MeshWatch");
}

QString AppState::activeScreen() const {
    return m_activeScreen;
}

QString AppState::modeLabel() const {
    return m_modeLabel;
}

QString AppState::modeValue() const {
    return m_modeValue;
}

int AppState::mode() const {
    return static_cast<int>(m_mode);
}

bool AppState::modeSheetOpen() const {
    return m_modeSheetOpen;
}

bool AppState::selectingDirectNode() const {
    return m_selectingDirectNode;
}

bool AppState::pinEntryOpen() const {
    return m_pinEntryOpen;
}

bool AppState::pairingStatusOpen() const {
    return m_pairingStatusOpen;
}

bool AppState::sosConfirmOpen() const {
    return m_sosConfirmOpen;
}

bool AppState::commandStatusOpen() const {
    return m_commandStatusOpen;
}

QString AppState::connectionLabel() const {
    return m_connectionLabel;
}

int AppState::connectionState() const {
    return static_cast<int>(m_connectionState);
}

QString AppState::lastSyncLabel() const {
    return m_lastSyncLabel;
}

QString AppState::latestMessage() const {
    return m_latestMessage;
}

QString AppState::latestMessageSender() const {
    return m_latestMessageSender;
}

QString AppState::statusHeadline() const {
    return m_statusHeadline;
}

int AppState::nodeCount() const {
    return m_nodeModel->rowCount();
}

int AppState::unreadCount() const {
    return m_unreadCount;
}

bool AppState::staleData() const {
    return m_staleData;
}

QAbstractListModel *AppState::nodeModel() const {
    return m_nodeModel;
}

QAbstractListModel *AppState::messageModel() const {
    return m_messageModel;
}

QString AppState::selectedNodeName() const {
    const NodeSummary *node = selectedNode();
    return node ? node->name : QStringLiteral("No node selected");
}

QString AppState::selectedNodeRole() const {
    const NodeSummary *node = selectedNode();
    return node ? node->roleLabel : QString();
}

QString AppState::selectedNodeBattery() const {
    const NodeSummary *node = selectedNode();
    return node ? QStringLiteral("%1%").arg(node->batteryPercent) : QStringLiteral("--");
}

QString AppState::selectedNodeLastHeard() const {
    const NodeSummary *node = selectedNode();
    return node ? node->lastHeardLabel : QStringLiteral("--");
}

QString AppState::selectedNodeHops() const {
    const NodeSummary *node = selectedNode();
    return node ? node->hopsLabel : QStringLiteral("--");
}

QString AppState::selectedNodeSignal() const {
    const NodeSummary *node = selectedNode();
    return node ? node->signalLabel : QStringLiteral("--");
}

QString AppState::selectedNodePosition() const {
    const NodeSummary *node = selectedNode();
    return node ? node->positionLabel : QStringLiteral("Unavailable");
}

bool AppState::selectedNodeFavorite() const {
    const NodeSummary *node = selectedNode();
    return node ? node->favorite : false;
}

QString AppState::selectedNodeId() const {
    return m_selectedNodeId;
}

QString AppState::selectedDirectNodeLabel() const {
    return m_selectedDirectNodeLabel;
}

QString AppState::pendingPairNodeLabel() const {
    return m_pendingPairNodeLabel;
}

QString AppState::pinCodeDisplay() const {
    QStringList pinSlots;
    for (int i = 0; i < 6; ++i) {
        if (i < m_pinCode.size()) {
            pinSlots.append(QString(m_pinCode.at(i)));
        } else {
            pinSlots.append(QStringLiteral("•"));
        }
    }
    return pinSlots.join(QStringLiteral(" "));
}

bool AppState::canSubmitPin() const {
    return m_pinCode.size() == 6;
}

QString AppState::pairingStatusTitle() const {
    return m_pairingStatusTitle;
}

QString AppState::pairingStatusMessage() const {
    return m_pairingStatusMessage;
}

bool AppState::pairingBusy() const {
    return m_pairingBusy;
}

QString AppState::quickReplyTargetLabel() const {
    return m_quickReplyTargetLabel;
}

QString AppState::commandStatusTitle() const {
    return m_commandStatusTitle;
}

QString AppState::commandStatusMessage() const {
    return m_commandStatusMessage;
}

bool AppState::commandBusy() const {
    return m_commandBusy;
}

QString AppState::diagnosticsLastCommand() const {
    return m_diagnosticsLastCommand.isEmpty() ? QStringLiteral("None") : m_diagnosticsLastCommand;
}

QStringList AppState::diagnosticsJournal() const {
    return m_diagnosticsJournal;
}

QString AppState::connectionStateLabel() const {
    switch (m_connectionState) {
    case AppTypes::ConnectingState:
        return QStringLiteral("connecting");
    case AppTypes::ConnectedState:
        return QStringLiteral("connected");
    case AppTypes::SyncingState:
        return QStringLiteral("syncing");
    case AppTypes::StaleState:
        return QStringLiteral("stale");
    case AppTypes::DegradedState:
        return QStringLiteral("degraded");
    case AppTypes::ErrorState:
        return QStringLiteral("error");
    case AppTypes::DisconnectedState:
    default:
        return QStringLiteral("disconnected");
    }
}

QString AppState::recoveryHint() const {
    if (fallbackSuggestionVisible()) {
        return QStringLiteral("Direct BLE is available as fallback.");
    }
    if (m_connectionState == AppTypes::SyncingState) {
        return QStringLiteral("Recovering link state.");
    }
    if (m_connectionState == AppTypes::StaleState) {
        return QStringLiteral("Showing cached state until refresh.");
    }
    if (m_connectionState == AppTypes::ErrorState) {
        return QStringLiteral("Last command failed. Retry or switch mode.");
    }
    return QStringLiteral("Normal operation.");
}

bool AppState::fallbackSuggestionVisible() const {
    const bool bridgeUnavailable =
        m_mode == AppTypes::PhoneBridgeMode &&
        (m_connectionState == AppTypes::StaleState ||
         m_connectionState == AppTypes::DegradedState ||
         m_connectionState == AppTypes::ErrorState ||
         m_connectionState == AppTypes::DisconnectedState);
    return bridgeUnavailable && !availableDirectNodes().isEmpty();
}

QStringList AppState::availableModeOptions() const {
    return m_modeOptions;
}

QStringList AppState::availableDirectNodes() const {
    QStringList names;
    const QVector<NodeSummary> &nodes = m_nodeModel->nodes();
    for (const NodeSummary &node : nodes) {
        names.append(node.name);
    }
    return names;
}

QStringList AppState::pinPadDigits() const {
    return m_pinPadDigits;
}

QStringList AppState::quickReplies() const {
    return m_quickReplies;
}

void AppState::navigateTo(const QString &screen) {
    if (screen == m_activeScreen) {
        return;
    }

    m_activeScreen = screen;
    emit activeScreenChanged();
}

bool AppState::isScreenActive(const QString &screen) const {
    return m_activeScreen == screen;
}

void AppState::selectNode(const QString &nodeId) {
    if (nodeId.isEmpty()) {
        return;
    }

    m_selectedNodeId = nodeId;
    if (m_activeScreen != QStringLiteral("nodeDetails")) {
        m_activeScreen = QStringLiteral("nodeDetails");
        emit activeScreenChanged();
    }
    emit stateChanged();
}

void AppState::navigateHorizontal(int delta) {
    static const QStringList screens = {
        QStringLiteral("dashboard"),
        QStringLiteral("messages"),
        QStringLiteral("nodes"),
        QStringLiteral("diagnostics")
    };

    QString current = m_activeScreen == QStringLiteral("nodeDetails")
        ? QStringLiteral("nodes")
        : m_activeScreen;

    int currentIndex = screens.indexOf(current);
    if (currentIndex < 0) {
        currentIndex = 0;
    }

    int nextIndex = currentIndex + delta;
    if (nextIndex < 0 || nextIndex >= screens.size()) {
        return;
    }

    navigateTo(screens.at(nextIndex));
}

void AppState::openModeSheet() {
    m_modeSheetOpen = true;
    m_selectingDirectNode = false;
    m_pinEntryOpen = false;
    m_pairingStatusOpen = false;
    m_sosConfirmOpen = false;
    appendJournal(QStringLiteral("Mode sheet opened"));
    emit stateChanged();
}

void AppState::closeModeSheet() {
    m_modeSheetOpen = false;
    m_selectingDirectNode = false;
    m_pinEntryOpen = false;
    m_pairingStatusOpen = false;
    m_sosConfirmOpen = false;
    emit stateChanged();
}

void AppState::selectModeOption(const QString &modeOption) {
    if (modeOption == QStringLiteral("Phone Bridge")) {
        closeModeSheet();
        beginCommandDispatch(
            WatchCommand::SwitchModeIntent,
            QStringLiteral("Phone Bridge"),
            QString(),
            QStringLiteral("Phone Bridge"),
            false,
            QString(),
            QStringLiteral("phone_bridge"));
        emit stateChanged();
        return;
    }

    if (modeOption == QStringLiteral("Direct BLE")) {
        m_selectingDirectNode = true;
        emit stateChanged();
    }
}

void AppState::selectDirectNode(const QString &nodeName) {
    if (nodeName.isEmpty()) {
        return;
    }

    m_pendingPairNodeLabel = nodeName;
    m_pinCode.clear();
    m_pinEntryOpen = true;
    m_pairingStatusOpen = false;
    m_modeSheetOpen = false;
    m_selectingDirectNode = false;
    m_quickReplyTargetLabel = nodeName;
    appendJournal(QStringLiteral("Selected BLE node %1").arg(nodeName));
    emit stateChanged();
}

void AppState::appendPinDigit(const QString &digit) {
    if (!m_pinEntryOpen || digit.isEmpty() || m_pinCode.size() >= 6) {
        return;
    }

    m_pinCode.append(digit.left(1));
    emit stateChanged();
}

void AppState::erasePinDigit() {
    if (!m_pinEntryOpen || m_pinCode.isEmpty()) {
        return;
    }

    m_pinCode.chop(1);
    emit stateChanged();
}

void AppState::cancelPinEntry() {
    m_pinEntryOpen = false;
    m_pendingPairNodeLabel.clear();
    m_pinCode.clear();
    m_pairingStatusOpen = false;
    m_pairingBusy = false;
    emit stateChanged();
}

void AppState::submitPinEntry() {
    if (!canSubmitPin()) {
        return;
    }

    m_pinEntryOpen = false;
    m_pairingStatusOpen = true;
    m_pairingBusy = true;
    m_pairingStatusTitle = QStringLiteral("Connecting");
    m_pairingStatusMessage = QStringLiteral("Pairing with %1").arg(m_pendingPairNodeLabel);
    m_connectionLabel = QStringLiteral("Pairing");
    m_connectionState = AppTypes::SyncingState;
    appendJournal(QStringLiteral("Direct BLE pairing started for %1").arg(m_pendingPairNodeLabel));
    emit directPairingRequested(DirectPairingRequest{
        m_pendingPairNodeLabel,
        m_pinCode
    });
    emit stateChanged();
}

void AppState::dismissPairingStatus() {
    if (m_pairingBusy) {
        return;
    }

    m_pairingStatusOpen = false;
    m_pendingPairNodeLabel.clear();
    m_pinCode.clear();
    if (m_connectionState == AppTypes::ErrorState) {
        m_connectionLabel = QStringLiteral("Waiting");
        m_connectionState = AppTypes::DisconnectedState;
    }
    emit stateChanged();
}

void AppState::openMessage(const QString &messageId) {
    if (messageId.isEmpty()) {
        return;
    }

    QString targetLabel;
    for (MessageSummary &message : m_messages) {
        if (message.id != messageId) {
            continue;
        }

        message.unread = false;
        targetLabel = message.fromNodeName;
        break;
    }

    m_messageModel->markRead(messageId);
    if (!targetLabel.isEmpty()) {
        m_quickReplyTargetLabel = targetLabel;
    }
    appendJournal(QStringLiteral("Opened message from %1").arg(targetLabel));
    emit commandRequested(WatchCommand{
        nextCorrelationId(),
        WatchCommand::MarkMessageRead,
        QString(),
        targetLabel,
        messageId,
        QString(),
        false
    });
    rebuildDerivedState();
    saveCache();
    emit stateChanged();
}

void AppState::sendQuickReply(const QString &replyText) {
    if (replyText.isEmpty()) {
        return;
    }

    if (replyText == QStringLiteral("SOS")) {
        m_sosConfirmOpen = true;
        emit stateChanged();
        return;
    }

    const QString target = resolveReplyTarget();
    appendJournal(QStringLiteral("Quick reply queued: %1 -> %2").arg(replyText, target));
    beginCommandDispatch(
        WatchCommand::SendQuickMessage,
        replyText,
        resolveReplyTargetId(),
        target,
        false,
        replyText);
}

void AppState::confirmSos() {
    m_sosConfirmOpen = false;
    const QString target = resolveReplyTarget();
    appendJournal(QStringLiteral("SOS queued for %1").arg(target));
    beginCommandDispatch(
        WatchCommand::SendAlertMessage,
        QStringLiteral("SOS"),
        resolveReplyTargetId(),
        target,
        true,
        QStringLiteral("SOS"));
}

void AppState::cancelSos() {
    if (!m_sosConfirmOpen) {
        return;
    }

    m_sosConfirmOpen = false;
    emit stateChanged();
}

void AppState::toggleSelectedNodeFavorite() {
    const NodeSummary *node = selectedNode();
    if (!node) {
        return;
    }

    const bool newFavorite = !node->favorite;
    if (!m_nodeModel->setFavorite(node->id, newFavorite)) {
        return;
    }

    if (newFavorite) {
        if (!m_favoriteNodeIds.contains(node->id)) {
            m_favoriteNodeIds.append(node->id);
        }
    } else {
        m_favoriteNodeIds.removeAll(node->id);
    }
    saveSettings();
    saveCache();
    appendJournal(QStringLiteral("Favorite %1 for %2").arg(newFavorite ? QStringLiteral("enabled") : QStringLiteral("disabled"), node->name));
    emit commandRequested(WatchCommand{
        nextCorrelationId(),
        WatchCommand::SetFavoriteNode,
        node->id,
        node->name,
        QString(),
        QString(),
        newFavorite
    });
    emit stateChanged();
}

void AppState::requestSelectedNodeDetails() {
    const NodeSummary *node = selectedNode();
    if (!node) {
        return;
    }

    beginCommandDispatch(
        WatchCommand::RequestNodeDetails,
        QStringLiteral("Node details"),
        node->id,
        node->name,
        false);
    appendJournal(QStringLiteral("Requested node details for %1").arg(node->name));
}

void AppState::requestSelectedNodeTelemetry() {
    const NodeSummary *node = selectedNode();
    if (!node) {
        return;
    }

    beginCommandDispatch(
        WatchCommand::RequestTelemetry,
        QStringLiteral("Telemetry"),
        node->id,
        node->name,
        false);
    appendJournal(QStringLiteral("Requested telemetry for %1").arg(node->name));
}

void AppState::acceptFallbackSuggestion() {
    if (!fallbackSuggestionVisible()) {
        return;
    }

    m_modeSheetOpen = true;
    m_selectingDirectNode = true;
    appendJournal(QStringLiteral("Fallback suggestion accepted"));
    emit stateChanged();
}

void AppState::dismissCommandStatus() {
    if (m_commandBusy) {
        return;
    }

    m_commandStatusOpen = false;
    emit stateChanged();
}

void AppState::applyCommandResult(const CommandResult &result) {
    if (result.commandType == WatchCommand::MarkMessageRead ||
        result.commandType == WatchCommand::SetFavoriteNode) {
        if (!result.message.isEmpty()) {
            m_diagnosticsLastCommand = result.alert ? QStringLiteral("SOS") : result.title;
            appendJournal(result.title + QStringLiteral(": ") + result.message);
        }
        emit stateChanged();
        return;
    }

    if (result.correlationId != m_pendingCommandCorrelationId) {
        return;
    }

    m_commandBusy = false;
    m_commandStatusTitle = result.title;
    m_commandStatusMessage = result.message;
    appendJournal(result.title + QStringLiteral(": ") + result.message);
    if (result.commandType == WatchCommand::SwitchModeIntent && result.success) {
        m_mode = result.mode;
        m_modeLabel = result.modeLabel;
        m_modeValue = result.modeValue;
        m_connectionState = result.connectionState;
        m_connectionLabel = result.connectionLabel;
        m_staleData = result.staleData;
        m_lastSyncEpochMs = QDateTime::currentMSecsSinceEpoch();
        refreshFreshness();
        saveSettings();
        saveCache();
    }
    emit stateChanged();

    QTimer::singleShot(1200, this, [this]() {
        if (!m_commandBusy) {
            m_commandStatusOpen = false;
            emit stateChanged();
        }
    });
}

void AppState::applyInitialSnapshot(const SyncSnapshot &snapshot) {
    m_mode = snapshot.mode;
    m_connectionState = snapshot.connection.state;
    m_modeLabel = snapshot.modeLabel;
    m_modeValue = snapshot.modeValue;
    m_connectionLabel = snapshot.connection.label;
    m_lastSyncEpochMs = QDateTime::currentMSecsSinceEpoch();
    m_messages = snapshot.messages;
    m_nodeModel->setNodes(snapshot.nodes);
    applyFavoriteOverrides();
    m_messageModel->setMessages(snapshot.messages);
    if (!snapshot.nodes.isEmpty() && m_selectedNodeId.isEmpty()) {
        m_selectedNodeId = snapshot.nodes.first().id;
        if (m_selectedDirectNodeLabel.isEmpty()) {
            m_selectedDirectNodeLabel = snapshot.nodes.first().name;
        }
    }
    refreshFreshness();
    rebuildDerivedState();
    saveCache();
    appendJournal(QStringLiteral("Snapshot applied: %1 nodes, %2 messages").arg(snapshot.nodes.size()).arg(snapshot.messages.size()));
    emit stateChanged();
}

void AppState::applyConnectionState(const ConnectionUpdate &update) {
    m_connectionLabel = update.label;
    m_connectionState = update.state;
    m_lastSyncEpochMs = QDateTime::currentMSecsSinceEpoch();
    refreshFreshness();
    saveCache();
    appendJournal(QStringLiteral("Connection state: %1").arg(update.label));
    emit stateChanged();
}

void AppState::applyIncomingMessage(const MessageSummary &message, const QString &lastSyncLabel) {
    m_messages.prepend(message);
    m_messageModel->prependMessage(message);
    Q_UNUSED(lastSyncLabel)
    m_lastSyncEpochMs = QDateTime::currentMSecsSinceEpoch();
    m_connectionState = AppTypes::ConnectedState;
    refreshFreshness();
    rebuildDerivedState();
    saveCache();
    appendJournal(QStringLiteral("Incoming message from %1").arg(message.fromNodeName));
    emit stateChanged();
}

void AppState::applyNodeUpdate(const NodeSummary &node, const QString &lastSyncLabel) {
    if (!m_nodeModel->updateNode(node)) {
        return;
    }

    Q_UNUSED(lastSyncLabel)
    m_lastSyncEpochMs = QDateTime::currentMSecsSinceEpoch();
    refreshFreshness();
    rebuildDerivedState();
    saveCache();
    appendJournal(QStringLiteral("Node updated: %1").arg(node.name));
    emit stateChanged();
}

void AppState::applyDirectPairingResult(const DirectPairingResult &result) {
    m_pairingBusy = false;
    m_pairingStatusTitle = result.title;
    m_pairingStatusMessage = result.message;

    if (result.success) {
        m_selectedDirectNodeLabel = result.nodeName;
        m_mode = AppTypes::DirectNodeMode;
        m_modeLabel = QStringLiteral("Direct Mode");
        m_modeValue = QStringLiteral("BLE");
        m_connectionLabel = QStringLiteral("Connected");
        m_connectionState = AppTypes::ConnectedState;
        m_lastSyncEpochMs = QDateTime::currentMSecsSinceEpoch();
        refreshFreshness();
        m_quickReplyTargetLabel = result.nodeName;
        m_pendingPairNodeLabel.clear();
        m_pinCode.clear();
        saveSettings();
        saveCache();
        appendJournal(QStringLiteral("Direct BLE connected: %1").arg(result.nodeName));
        emit stateChanged();

        QTimer::singleShot(900, this, [this]() {
            m_pairingStatusOpen = false;
            navigateTo(QStringLiteral("dashboard"));
            emit stateChanged();
        });
        return;
    }

    m_connectionLabel = QStringLiteral("Failed");
    m_connectionState = AppTypes::ErrorState;
    m_pinCode.clear();
    refreshFreshness();
    appendJournal(result.title + QStringLiteral(": ") + result.message);
    emit stateChanged();
}

void AppState::rebuildDerivedState() {
    if (m_messages.isEmpty()) {
        m_latestMessage.clear();
        m_latestMessageSender.clear();
        m_unreadCount = 0;
    } else {
        const MessageSummary &latest = m_messages.first();
        m_latestMessage = latest.text;
        m_latestMessageSender = latest.fromNodeName;
        m_unreadCount = 0;
        for (const MessageSummary &message : m_messages) {
            if (message.unread) {
                ++m_unreadCount;
            }
        }
        if (m_quickReplyTargetLabel.isEmpty()) {
            m_quickReplyTargetLabel = latest.fromNodeName;
        }
    }

    if (m_connectionState == AppTypes::ErrorState) {
        m_statusHeadline = QStringLiteral("Action required");
    } else if (m_connectionState == AppTypes::DegradedState) {
        m_statusHeadline = QStringLiteral("Limited bridge state");
    } else if (m_connectionState == AppTypes::StaleState) {
        m_statusHeadline = QStringLiteral("Cached mesh state");
    } else if (m_connectionState == AppTypes::DisconnectedState) {
        m_statusHeadline = QStringLiteral("Waiting for link");
    } else if (m_mode == AppTypes::DirectNodeMode) {
        m_statusHeadline = QStringLiteral("Direct link ready");
    } else if (m_mode == AppTypes::PhoneBridgeMode) {
        m_statusHeadline = QStringLiteral("Mesh overview");
    } else {
        m_statusHeadline = nodeCount() == 0
            ? QStringLiteral("No nodes synced")
            : QStringLiteral("Mesh overview");
    }
}

const NodeSummary *AppState::selectedNode() const {
    const QVector<NodeSummary> &nodes = m_nodeModel->nodes();
    for (const NodeSummary &node : nodes) {
        if (node.id == m_selectedNodeId) {
            return &node;
        }
    }

    return nodes.isEmpty() ? nullptr : &nodes.first();
}

QString AppState::resolveReplyTarget() const {
    if (!m_quickReplyTargetLabel.isEmpty()) {
        return m_quickReplyTargetLabel;
    }
    if (!m_selectedDirectNodeLabel.isEmpty()) {
        return m_selectedDirectNodeLabel;
    }

    const NodeSummary *node = selectedNode();
    return node ? node->name : QStringLiteral("mesh");
}

QString AppState::resolveReplyTargetId() const {
    const QVector<NodeSummary> &nodes = m_nodeModel->nodes();
    for (const NodeSummary &node : nodes) {
        if (node.name == m_quickReplyTargetLabel || node.name == m_selectedDirectNodeLabel) {
            return node.id;
        }
    }

    const NodeSummary *node = selectedNode();
    return node ? node->id : QString();
}

QString AppState::nextCorrelationId() {
    return QStringLiteral("cmd-%1").arg(QString::number(QDateTime::currentMSecsSinceEpoch()));
}

QString AppState::cacheFilePath() const {
    const QString basePath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(basePath).filePath(QStringLiteral("meshwatch-state.json"));
}

QString AppState::formatSyncAge(qint64 timestampMs) const {
    if (timestampMs <= 0) {
        return QStringLiteral("Never");
    }

    const qint64 ageSeconds = qMax<qint64>(0, (QDateTime::currentMSecsSinceEpoch() - timestampMs) / 1000);
    if (ageSeconds < 5) {
        return QStringLiteral("Just now");
    }
    if (ageSeconds < 60) {
        return QStringLiteral("%1s ago").arg(ageSeconds);
    }

    const qint64 ageMinutes = ageSeconds / 60;
    if (ageMinutes < 60) {
        return QStringLiteral("%1m ago").arg(ageMinutes);
    }

    const qint64 ageHours = ageMinutes / 60;
    return QStringLiteral("%1h ago").arg(ageHours);
}

void AppState::refreshFreshness() {
    m_lastSyncLabel = formatSyncAge(m_lastSyncEpochMs);
    const bool canAgeData =
        m_connectionState == AppTypes::ConnectedState ||
        m_connectionState == AppTypes::SyncingState ||
        m_mode == AppTypes::PhoneBridgeMode ||
        m_mode == AppTypes::DirectNodeMode;
    const bool becameStale = canAgeData && m_lastSyncEpochMs > 0 &&
        (QDateTime::currentMSecsSinceEpoch() - m_lastSyncEpochMs) > kStaleThresholdMs;
    m_staleData = becameStale;

    if (becameStale) {
        if (m_mode == AppTypes::PhoneBridgeMode) {
            m_connectionState = AppTypes::DegradedState;
            m_connectionLabel = QStringLiteral("Degraded");
        } else if (m_mode == AppTypes::DirectNodeMode) {
            m_connectionState = AppTypes::StaleState;
            m_connectionLabel = QStringLiteral("Stale");
        }
    }
}

void AppState::appendJournal(const QString &entry) {
    if (entry.isEmpty()) {
        return;
    }

    const QString timestamped = QStringLiteral("%1  %2")
        .arg(QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss")), entry);
    if (!m_diagnosticsJournal.isEmpty() && m_diagnosticsJournal.first() == timestamped) {
        return;
    }

    m_diagnosticsJournal.prepend(timestamped);
    while (m_diagnosticsJournal.size() > 8) {
        m_diagnosticsJournal.removeLast();
    }
    saveCache();
}

void AppState::saveCache() const {
    const QString filePath = cacheFilePath();
    QDir().mkpath(QFileInfo(filePath).absolutePath());

    QJsonObject root;
    root.insert(QStringLiteral("mode"), static_cast<int>(m_mode));
    root.insert(QStringLiteral("modeLabel"), m_modeLabel);
    root.insert(QStringLiteral("modeValue"), m_modeValue);
    root.insert(QStringLiteral("connectionState"), static_cast<int>(m_connectionState));
    root.insert(QStringLiteral("connectionLabel"), m_connectionLabel);
    root.insert(QStringLiteral("selectedNodeId"), m_selectedNodeId);
    root.insert(QStringLiteral("selectedDirectNodeLabel"), m_selectedDirectNodeLabel);
    root.insert(QStringLiteral("quickReplyTargetLabel"), m_quickReplyTargetLabel);
    root.insert(QStringLiteral("lastSyncEpochMs"), QString::number(m_lastSyncEpochMs));
    root.insert(QStringLiteral("diagnosticsLastCommand"), m_diagnosticsLastCommand);

    QJsonArray nodesArray;
    for (const NodeSummary &node : m_nodeModel->nodes()) {
        nodesArray.append(toJson(node));
    }
    root.insert(QStringLiteral("nodes"), nodesArray);

    QJsonArray messagesArray;
    for (const MessageSummary &message : m_messages) {
        messagesArray.append(toJson(message));
    }
    root.insert(QStringLiteral("messages"), messagesArray);

    QJsonArray journalArray;
    for (const QString &entry : m_diagnosticsJournal) {
        journalArray.append(entry);
    }
    root.insert(QStringLiteral("journal"), journalArray);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return;
    }

    file.write(QJsonDocument(root).toJson(QJsonDocument::Compact));
}

void AppState::loadCache() {
    QFile file(cacheFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }

    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    if (!document.isObject()) {
        return;
    }

    const QJsonObject root = document.object();
    m_mode = static_cast<AppTypes::Mode>(root.value(QStringLiteral("mode")).toInt(static_cast<int>(m_mode)));
    m_modeLabel = root.value(QStringLiteral("modeLabel")).toString(m_modeLabel);
    m_modeValue = root.value(QStringLiteral("modeValue")).toString(m_modeValue);
    m_connectionState = static_cast<AppTypes::ConnectionState>(
        root.value(QStringLiteral("connectionState")).toInt(static_cast<int>(m_connectionState)));
    m_connectionLabel = root.value(QStringLiteral("connectionLabel")).toString(m_connectionLabel);
    m_selectedNodeId = root.value(QStringLiteral("selectedNodeId")).toString();
    m_selectedDirectNodeLabel = root.value(QStringLiteral("selectedDirectNodeLabel")).toString(m_selectedDirectNodeLabel);
    m_quickReplyTargetLabel = root.value(QStringLiteral("quickReplyTargetLabel")).toString(m_quickReplyTargetLabel);
    m_lastSyncEpochMs = root.value(QStringLiteral("lastSyncEpochMs")).toString().toLongLong();
    m_diagnosticsLastCommand = root.value(QStringLiteral("diagnosticsLastCommand")).toString();

    QVector<NodeSummary> nodes;
    const QJsonArray nodesArray = root.value(QStringLiteral("nodes")).toArray();
    nodes.reserve(nodesArray.size());
    for (const QJsonValue &value : nodesArray) {
        if (value.isObject()) {
            nodes.append(nodeFromJson(value.toObject()));
        }
    }
    if (!nodes.isEmpty()) {
        m_nodeModel->setNodes(nodes);
        applyFavoriteOverrides();
    }

    QVector<MessageSummary> messages;
    const QJsonArray messagesArray = root.value(QStringLiteral("messages")).toArray();
    messages.reserve(messagesArray.size());
    for (const QJsonValue &value : messagesArray) {
        if (value.isObject()) {
            messages.append(messageFromJson(value.toObject()));
        }
    }
    if (!messages.isEmpty()) {
        m_messages = messages;
        m_messageModel->setMessages(messages);
    }

    m_diagnosticsJournal.clear();
    const QJsonArray journalArray = root.value(QStringLiteral("journal")).toArray();
    for (const QJsonValue &value : journalArray) {
        if (value.isString()) {
            m_diagnosticsJournal.append(value.toString());
        }
    }

    refreshFreshness();
    rebuildDerivedState();
}

void AppState::saveSettings() const {
    m_settings.setValue(QStringLiteral("watch/modeValue"), m_modeValue);
    m_settings.setValue(QStringLiteral("watch/modeLabel"), m_modeLabel);
    m_settings.setValue(QStringLiteral("watch/selectedDirectNodeLabel"), m_selectedDirectNodeLabel);
    m_settings.setValue(QStringLiteral("watch/quickReplyTargetLabel"), m_quickReplyTargetLabel);
    m_settings.setValue(QStringLiteral("watch/favorites"), m_favoriteNodeIds);
}

void AppState::loadSettings() {
    m_modeValue = m_settings.value(QStringLiteral("watch/modeValue"), m_modeValue).toString();
    m_modeLabel = m_settings.value(QStringLiteral("watch/modeLabel"), m_modeLabel).toString();
    m_selectedDirectNodeLabel = m_settings.value(
        QStringLiteral("watch/selectedDirectNodeLabel"), m_selectedDirectNodeLabel).toString();
    m_quickReplyTargetLabel = m_settings.value(
        QStringLiteral("watch/quickReplyTargetLabel"), m_quickReplyTargetLabel).toString();
    m_favoriteNodeIds = m_settings.value(QStringLiteral("watch/favorites")).toStringList();
}

void AppState::applyFavoriteOverrides() {
    const QVector<NodeSummary> &nodes = m_nodeModel->nodes();
    for (const QString &favoriteNodeId : m_favoriteNodeIds) {
        for (const NodeSummary &node : nodes) {
            if (node.id == favoriteNodeId) {
                m_nodeModel->setFavorite(favoriteNodeId, true);
                break;
            }
        }
    }
}

void AppState::beginCommandDispatch(
    WatchCommand::Type commandType,
    const QString &commandLabel,
    const QString &targetNodeId,
    const QString &targetNodeName,
    bool alertCommand,
    const QString &textPayload,
    const QString &modeIntent) {
    m_pendingCommandCorrelationId = nextCorrelationId();
    m_commandStatusOpen = true;
    m_commandBusy = true;
    m_commandStatusTitle = alertCommand ? QStringLiteral("Sending alert") : QStringLiteral("Sending");
    m_commandStatusMessage = QStringLiteral("%1 via bridge").arg(commandLabel);
    m_diagnosticsLastCommand = commandLabel;
    emit commandRequested(WatchCommand{
        m_pendingCommandCorrelationId,
        commandType,
        targetNodeId,
        targetNodeName,
        textPayload,
        modeIntent,
        false
    });
    emit stateChanged();
}
