# MeshWatch API Contracts

## Purpose

This document describes the current typed contract shared across the watch-side application layer, the bridge adapter, and the early Android bridge skeleton.

It is intentionally aligned to the code that exists today rather than an aspirational future schema.

## Current contract surfaces

### Watch app bridge commands

The watch currently emits typed commands defined in [WatchCommand.h](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/watch-app/src/domain/models/WatchCommand.h).

Supported command types in the current prototype:

- `SendQuickMessage`
- `SendAlertMessage`
- `RequestNodeList`
- `RequestNodeDetails`
- `RequestTelemetry`
- `MarkMessageRead`
- `SetFavoriteNode`
- `SwitchModeIntent`

Common fields:

- `correlationId`
- `type`
- `targetNodeId`
- `targetNodeName`
- `textPayload`
- `modeIntent`
- `favoriteState`

### Bridge command results

The watch consumes typed command results from [CommandResult.h](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/watch-app/src/domain/models/CommandResult.h).

Important fields:

- `correlationId`
- `commandType`
- `success`
- `alert`
- `title`
- `message`
- optional mode/connection fields for `SwitchModeIntent`

The current watch-side behavior relies on correlation IDs to ensure late results do not overwrite the wrong pending action.

### Bridge snapshot/update flow

The watch currently consumes:

- `SyncSnapshot`
- `ConnectionUpdate`
- `MessageSummary`
- `NodeSummary`

These are delivered through [BridgeSyncClient.h](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/watch-app/src/transport/BridgeSyncClient.h).

The current event flow is:

1. `initialSnapshotReady(snapshot)`
2. `connectionStateChanged(update)`
3. `messageReceived(message, lastSyncLabel)`
4. `nodeUpdated(node, lastSyncLabel)`
5. `commandResultReady(result)`

### Direct BLE pairing flow

The watch currently uses a separate direct BLE pairing contract:

- request: [DirectPairingRequest.h](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/watch-app/src/domain/models/DirectPairingRequest.h)
- result: [DirectPairingResult.h](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/watch-app/src/domain/models/DirectPairingResult.h)

Fields:

- request:
  - `nodeName`
  - `pinCode`
- result:
  - `success`
  - `nodeName`
  - `title`
  - `message`

This is currently transported through [DirectBleClient.h](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/watch-app/src/transport/DirectBleClient.h).

## Android bridge skeleton alignment

The current Android bridge skeleton mirrors this shape in Kotlin under:

- [BridgeContracts.kt](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/android-bridge/app/src/main/java/org/meshwatch/androidbridge/bridge/BridgeContracts.kt)
- [MeshtasticAdapter.kt](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/android-bridge/app/src/main/java/org/meshwatch/androidbridge/meshtastic/MeshtasticAdapter.kt)
- [CommandDispatcher.kt](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/android-bridge/app/src/main/java/org/meshwatch/androidbridge/bridge/CommandDispatcher.kt)
- [BridgeRepository.kt](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/apps/android-bridge/app/src/main/java/org/meshwatch/androidbridge/bridge/BridgeRepository.kt)

The Kotlin types are not yet code-generated from the C++ models, but they intentionally preserve the same command/event vocabulary.

## Wire-format guidance

The repository still intends to use a versioned message envelope for watch/bridge transport.

Recommended envelope fields:

```json
{
  "version": "1.0",
  "messageType": "SyncSnapshot",
  "messageId": "uuid",
  "timestamp": "2026-05-17T09:45:00Z",
  "correlationId": "uuid-or-null",
  "payload": {}
}
```

Current rule set:

- every command flow must carry `correlationId`
- every event should carry a source timestamp
- snapshot and delta flows must coexist
- unknown fields should be ignored
- cached state should remain renderable when transport freshness expires

## JSON fixtures

The current repo now includes starter fixtures in:

- [schemas/bridge-protocol/sync-snapshot.json](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/schemas/bridge-protocol/sync-snapshot.json)
- [schemas/bridge-protocol/command-result.json](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/schemas/bridge-protocol/command-result.json)

These are fixtures for alignment and testing, not yet formal JSON Schema documents.

## Current limitations

- `Phone Bridge` is still backed by a mock bridge client on the watch.
- `Direct BLE` is currently a pair/connect flow, not a full direct message transport.
- The Android bridge skeleton uses a fake Meshtastic adapter and does not yet integrate with Meshtastic Android.
- The watch and Android contracts are aligned by convention; schema/code generation is still pending.

## Next contract steps

1. Promote the JSON fixtures into formal schemas.
2. Add fixture coverage for node update, telemetry update, and direct pairing rejection.
3. Decide whether the envelope stays JSON-first or moves to generated typed transport models.
