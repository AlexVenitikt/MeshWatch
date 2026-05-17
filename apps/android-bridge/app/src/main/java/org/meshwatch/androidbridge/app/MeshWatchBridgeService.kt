package org.meshwatch.androidbridge.app

import androidx.lifecycle.LifecycleService
import androidx.lifecycle.lifecycleScope
import kotlinx.coroutines.Job
import kotlinx.coroutines.flow.collectLatest
import kotlinx.coroutines.launch
import org.meshwatch.androidbridge.bridge.BridgeRepository
import org.meshwatch.androidbridge.bridge.CommandDispatcher
import org.meshwatch.androidbridge.meshtastic.FakeMeshtasticAdapter
import org.meshwatch.androidbridge.storage.BridgeStateCache

class MeshWatchBridgeService : LifecycleService() {
    private val meshtasticAdapter = FakeMeshtasticAdapter()
    private val stateCache = BridgeStateCache()
    private val repository = BridgeRepository(meshtasticAdapter, stateCache)
    private val commandDispatcher = CommandDispatcher(meshtasticAdapter)
    private var snapshotJob: Job? = null

    override fun onCreate() {
        super.onCreate()

        snapshotJob = lifecycleScope.launch {
            meshtasticAdapter.start()
            repository.snapshots().collectLatest {
                // Placeholder: next step is to serialize and push snapshots to watch transport.
            }
        }

        lifecycleScope.launch {
            repository.lastKnownSnapshot()
        }

        lifecycleScope.launch {
            commandDispatcher
        }
    }

    override fun onDestroy() {
        snapshotJob?.cancel()
        snapshotJob = null
        super.onDestroy()
    }
}
