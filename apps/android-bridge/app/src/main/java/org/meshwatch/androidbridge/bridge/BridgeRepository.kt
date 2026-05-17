package org.meshwatch.androidbridge.bridge

import kotlinx.coroutines.flow.Flow
import kotlinx.coroutines.flow.onEach
import org.meshwatch.androidbridge.meshtastic.MeshtasticAdapter
import org.meshwatch.androidbridge.storage.BridgeStateCache

class BridgeRepository(
    private val meshtasticAdapter: MeshtasticAdapter,
    private val stateCache: BridgeStateCache
) {
    fun snapshots(): Flow<BridgeSnapshot> {
        return meshtasticAdapter.snapshots.onEach { snapshot ->
            stateCache.store(snapshot)
        }
    }

    suspend fun lastKnownSnapshot(): BridgeSnapshot? {
        return stateCache.load()
    }
}
