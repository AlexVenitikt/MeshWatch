package org.meshwatch.androidbridge.bridge

import org.meshwatch.androidbridge.meshtastic.MeshtasticAdapter

class CommandDispatcher(
    private val meshtasticAdapter: MeshtasticAdapter
) {
    suspend fun dispatch(command: WatchBridgeCommand): BridgeCommandResult {
        return meshtasticAdapter.submitCommand(command)
    }
}
