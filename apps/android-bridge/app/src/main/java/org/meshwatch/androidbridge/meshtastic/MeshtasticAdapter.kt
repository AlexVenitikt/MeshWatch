package org.meshwatch.androidbridge.meshtastic

import kotlinx.coroutines.flow.Flow
import org.meshwatch.androidbridge.bridge.BridgeCommandResult
import org.meshwatch.androidbridge.bridge.BridgeSnapshot
import org.meshwatch.androidbridge.bridge.WatchBridgeCommand

interface MeshtasticAdapter {
    val snapshots: Flow<BridgeSnapshot>

    suspend fun start()

    suspend fun submitCommand(command: WatchBridgeCommand): BridgeCommandResult
}
