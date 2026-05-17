package org.meshwatch.androidbridge.storage

import kotlinx.coroutines.sync.Mutex
import kotlinx.coroutines.sync.withLock
import org.meshwatch.androidbridge.bridge.BridgeSnapshot

class BridgeStateCache {
    private val mutex = Mutex()
    private var lastSnapshot: BridgeSnapshot? = null

    suspend fun store(snapshot: BridgeSnapshot) {
        mutex.withLock {
            lastSnapshot = snapshot
        }
    }

    suspend fun load(): BridgeSnapshot? {
        return mutex.withLock { lastSnapshot }
    }
}
