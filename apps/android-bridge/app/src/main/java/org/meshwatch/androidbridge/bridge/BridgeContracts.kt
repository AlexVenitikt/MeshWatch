package org.meshwatch.androidbridge.bridge

enum class BridgeMode {
    PHONE_BRIDGE,
    DIRECT_BLE,
    DISCONNECTED
}

enum class BridgeConnectionState {
    DISCONNECTED,
    CONNECTING,
    CONNECTED,
    SYNCING,
    STALE,
    DEGRADED,
    ERROR
}

enum class BridgeCommandType {
    SEND_QUICK_MESSAGE,
    SEND_ALERT_MESSAGE,
    REQUEST_NODE_LIST,
    REQUEST_NODE_DETAILS,
    REQUEST_TELEMETRY,
    MARK_MESSAGE_READ,
    SET_FAVORITE_NODE,
    SWITCH_MODE_INTENT
}

data class BridgeNodeSummary(
    val nodeId: String,
    val shortName: String,
    val longName: String,
    val role: String,
    val lastHeardLabel: String,
    val batteryLevel: Int,
    val signalSummary: String,
    val hopCountLabel: String,
    val positionLabel: String,
    val isFavorite: Boolean,
    val status: String
)

data class BridgeMessageSummary(
    val messageId: String,
    val fromNodeName: String,
    val text: String,
    val unread: Boolean
)

data class BridgeSyncStatus(
    val mode: BridgeMode,
    val connectionState: BridgeConnectionState,
    val lastSyncEpochMs: Long,
    val connectionLabel: String,
    val staleData: Boolean
)

data class BridgeSnapshot(
    val syncStatus: BridgeSyncStatus,
    val nodes: List<BridgeNodeSummary>,
    val messages: List<BridgeMessageSummary>
)

data class WatchBridgeCommand(
    val correlationId: String,
    val commandType: BridgeCommandType,
    val targetNodeId: String? = null,
    val targetNodeName: String? = null,
    val textPayload: String? = null,
    val modeIntent: String? = null,
    val favoriteState: Boolean = false
)

data class BridgeCommandResult(
    val correlationId: String,
    val commandType: BridgeCommandType,
    val success: Boolean,
    val title: String,
    val message: String,
    val mode: BridgeMode? = null,
    val connectionState: BridgeConnectionState? = null
)
