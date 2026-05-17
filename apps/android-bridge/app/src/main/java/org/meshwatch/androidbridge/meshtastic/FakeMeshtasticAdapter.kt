package org.meshwatch.androidbridge.meshtastic

import kotlinx.coroutines.delay
import kotlinx.coroutines.flow.Flow
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.asStateFlow
import org.meshwatch.androidbridge.bridge.BridgeCommandResult
import org.meshwatch.androidbridge.bridge.BridgeCommandType
import org.meshwatch.androidbridge.bridge.BridgeConnectionState
import org.meshwatch.androidbridge.bridge.BridgeMessageSummary
import org.meshwatch.androidbridge.bridge.BridgeMode
import org.meshwatch.androidbridge.bridge.BridgeNodeSummary
import org.meshwatch.androidbridge.bridge.BridgeSnapshot
import org.meshwatch.androidbridge.bridge.BridgeSyncStatus
import org.meshwatch.androidbridge.bridge.WatchBridgeCommand

class FakeMeshtasticAdapter : MeshtasticAdapter {
    private val snapshotState = MutableStateFlow(
        BridgeSnapshot(
            syncStatus = BridgeSyncStatus(
                mode = BridgeMode.PHONE_BRIDGE,
                connectionState = BridgeConnectionState.CONNECTING,
                lastSyncEpochMs = 0L,
                connectionLabel = "Connecting",
                staleData = true
            ),
            nodes = emptyList(),
            messages = emptyList()
        )
    )

    override val snapshots: Flow<BridgeSnapshot> = snapshotState.asStateFlow()

    override suspend fun start() {
        delay(250)
        snapshotState.value = BridgeSnapshot(
            syncStatus = BridgeSyncStatus(
                mode = BridgeMode.PHONE_BRIDGE,
                connectionState = BridgeConnectionState.CONNECTED,
                lastSyncEpochMs = System.currentTimeMillis(),
                connectionLabel = "Connected",
                staleData = false
            ),
            nodes = listOf(
                BridgeNodeSummary(
                    nodeId = "node-ranger-2",
                    shortName = "Ranger-2",
                    longName = "Ranger-2",
                    role = "router",
                    lastHeardLabel = "12s ago",
                    batteryLevel = 92,
                    signalSummary = "RSSI -74 SNR 9.5",
                    hopCountLabel = "1 hop",
                    positionLabel = "55.75, 37.61",
                    isFavorite = false,
                    status = "active"
                ),
                BridgeNodeSummary(
                    nodeId = "node-base-alpha",
                    shortName = "Base-Alpha",
                    longName = "Base-Alpha",
                    role = "base",
                    lastHeardLabel = "34s ago",
                    batteryLevel = 87,
                    signalSummary = "RSSI -61 SNR 11.2",
                    hopCountLabel = "0 hops",
                    positionLabel = "55.76, 37.64",
                    isFavorite = true,
                    status = "active"
                )
            ),
            messages = listOf(
                BridgeMessageSummary(
                    messageId = "msg-ranger-1",
                    fromNodeName = "Ranger-2",
                    text = "Need link check",
                    unread = true
                )
            )
        )
    }

    override suspend fun submitCommand(command: WatchBridgeCommand): BridgeCommandResult {
        delay(200)
        val title = when (command.commandType) {
            BridgeCommandType.SEND_QUICK_MESSAGE -> "Delivered"
            BridgeCommandType.SEND_ALERT_MESSAGE -> "Alert sent"
            BridgeCommandType.REQUEST_NODE_DETAILS -> "Node refreshed"
            BridgeCommandType.REQUEST_TELEMETRY -> "Telemetry updated"
            BridgeCommandType.MARK_MESSAGE_READ -> "Marked read"
            BridgeCommandType.SET_FAVORITE_NODE -> "Favorite updated"
            BridgeCommandType.SWITCH_MODE_INTENT -> "Mode ready"
            BridgeCommandType.REQUEST_NODE_LIST -> "Node list ready"
        }
        val message = when (command.commandType) {
            BridgeCommandType.SEND_QUICK_MESSAGE ->
                "\"${command.textPayload}\" sent to ${command.targetNodeName}"
            BridgeCommandType.SEND_ALERT_MESSAGE ->
                "SOS alert sent to ${command.targetNodeName}"
            BridgeCommandType.REQUEST_NODE_DETAILS ->
                "${command.targetNodeName} details updated"
            BridgeCommandType.REQUEST_TELEMETRY ->
                "${command.targetNodeName} telemetry synced"
            BridgeCommandType.MARK_MESSAGE_READ ->
                "Message synced to bridge cache."
            BridgeCommandType.SET_FAVORITE_NODE ->
                if (command.favoriteState) "${command.targetNodeName} pinned" else "${command.targetNodeName} unpinned"
            BridgeCommandType.SWITCH_MODE_INTENT ->
                "${command.modeIntent ?: "phone_bridge"} active"
            BridgeCommandType.REQUEST_NODE_LIST ->
                "Node list refreshed"
        }
        return BridgeCommandResult(
            correlationId = command.correlationId,
            commandType = command.commandType,
            success = true,
            title = title,
            message = message,
            mode = if (command.commandType == BridgeCommandType.SWITCH_MODE_INTENT) BridgeMode.PHONE_BRIDGE else null,
            connectionState = if (command.commandType == BridgeCommandType.SWITCH_MODE_INTENT) {
                BridgeConnectionState.CONNECTED
            } else {
                null
            }
        )
    }
}
