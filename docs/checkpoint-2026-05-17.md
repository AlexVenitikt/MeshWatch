# MeshWatch Checkpoint 2026-05-17

## Current status

This checkpoint captures the current working state of the project after the latest watch-app and android-bridge prototype iterations.

## Watch app status

Implemented in `apps/watch-app`:

- round-screen Qt/QML shell running on TicWatch Pro 2020 / AsteroidOS
- launcher integration and deploy/run scripts
- typed bridge command pipeline:
  - `WatchCommand`
  - `CommandResult`
  - `BridgeSyncClient`
  - `MockBridgeSyncClient`
- typed direct BLE pairing pipeline:
  - `DirectPairingRequest`
  - `DirectPairingResult`
  - `DirectBleClient`
  - `MockDirectBleClient`
- screens:
  - `Dashboard`
  - `Messages`
  - `Nodes`
  - `Node Details`
  - `Diagnostics`
- quick replies, `SOS` confirmation, command-status overlay
- node detail actions:
  - `Refresh`
  - `Telemetry`
- favorites toggle and persistence
- last-known-state cache in `meshwatch-state.json`
- diagnostics journal persistence
- stale-data derivation from local timestamp
- fallback banner from bridge degradation to direct BLE suggestion

## Android bridge status

Implemented skeleton in `apps/android-bridge`:

- Android app module setup
- manifest + service entrypoint
- typed bridge contracts in Kotlin
- fake Meshtastic adapter
- bridge repository
- command dispatcher
- in-memory bridge state cache

This is still a skeleton and not yet integrated with real Meshtastic Android internals.

## Updated documentation

- `docs/architecture.md`
- `docs/test-plan.md`
- `docs/api-contracts.md`
- `schemas/bridge-protocol/sync-snapshot.json`
- `schemas/bridge-protocol/command-result.json`

## Last verified runtime state

- watch build/deploy/run succeeded
- watch launcher entry exists
- latest verified watch PID during last deploy cycle: `8173`

## Important next steps

1. Replace fallback suggestion heuristic based on cached nodes with real direct BLE availability signals.
2. Add real Android bridge envelope/serializer and file-backed cache.
3. Replace fake Meshtastic adapter with real Meshtastic Android integration boundary.
4. Expand direct BLE from pair/connect flow into normalized node/message/telemetry transport.
5. Add more explicit recovery-state transitions and tests around degraded/error behavior.

## Note about version control

The current directory was not initialized as a git repository at checkpoint time, so no commit was created.
If git is initialized later, this checkpoint file can be used as the reference restore point.
