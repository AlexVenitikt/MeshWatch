# MeshWatch Architecture

## Purpose

This document translates the PRD into an implementable architecture for a dual-mode Meshtastic smartwatch client.

## System context

MeshWatch consists of two independently deployable products with a shared contract layer:

1. `watch-app`
   Runs on AsteroidOS and owns the watch UI, local state, persistence, and transport abstraction.
2. `android-bridge`
   Runs on Android and adapts Meshtastic Android state/events into a stable bridge protocol for the watch.
3. `shared-spec`
   Defines models, protocol messages, versioning rules, and architecture decisions.

## Design goals

- preserve one UI/domain model across bridge and direct transports
- avoid coupling the watch UI to Meshtastic Android internals
- support offline and stale-state behavior as a first-class flow
- keep battery usage bounded with backoff, batching, and controlled scanning
- isolate unstable integrations behind adapter interfaces

## High-level component model

```text
Meshtastic Node <--BLE--> watch-app transport adapter
                               |
                               v
                     application state store
                               |
                               v
                             QML UI

Meshtastic Android --> android-bridge adapter --> bridge protocol --> watch-app bridge client
```

## Watch app architecture

### Layers

#### UI

- QML screens and reusable components
- strictly presentational where possible
- receives derived view models and dispatches user intents

#### Application / State Management

- central app store or coordinator layer
- consumes domain events and transport updates
- produces screen-ready state
- manages mode switching, stale-state transitions, and command lifecycles

Current watch-side ownership is split across:

- `AppController`
  Wires the active watch-side adapter objects into the rest of the app and forwards adapter signals as normalized application events.
- `AppState`
  Acts as the current store/coordinator. It owns derived view state, persistence, freshness evaluation, diagnostics journal entries, and user-intent handling for commands and direct BLE pairing.

#### Domain

- core entities such as nodes, messages, telemetry, sync status
- business rules for status mapping, stale thresholds, sorting, and filtering
- mode-independent use cases

#### Transport Adapters

- bridge adapter
- direct BLE adapter
- future TCP/Serial adapters

All adapters implement a common transport interface and publish normalized events.

### Current watch-side adapter contracts

#### Bridge adapter

The current bridge-side contract is `BridgeSyncClient`:

- starts the companion sync flow with `start()`
- emits an initial normalized `SyncSnapshot`
- emits incremental `ConnectionUpdate`, `MessageSummary`, and `NodeSummary` changes
- accepts watch-originated commands through `submitCommand(const WatchCommand &)`
- returns command completion through `CommandResult`

On the watch side, `AppController` currently instantiates a single bridge adapter and forwards its signals directly into `AppState`. The adapter is therefore responsible for turning companion transport details into normalized watch-facing events before the state layer sees them.

#### Direct BLE adapter

The current direct contract is `DirectBleClient`:

- accepts `pairNode(const DirectPairingRequest &)` for the watch-selected node and 6-digit PIN
- returns asynchronous completion through `DirectPairingResult`

Current watch-side direct mode is intentionally narrower than bridge mode. The direct adapter currently owns pairing/connection establishment only; message sync, telemetry sync, and node updates still arrive through the bridge adapter path in the current implementation. Documentation and tests should therefore treat direct mode as a distinct watch-side connection mode with limited transport responsibilities today, not as a full second data plane yet.

### Watch-side state assembly

The current watch-side flow is:

1. `AppController` instantiates the bridge and direct BLE adapters.
2. Bridge snapshot and delta events are forwarded into `AppState`.
3. `AppState` merges nodes, messages, mode labels, connection labels, and command results into a single QML-facing state object.
4. `NodeListModel` and `MessageListModel` expose the normalized state to the UI.
5. Every state-changing event can also update persistence and diagnostics.

This means the current watch architecture is store-centric rather than reducer/service-heavy: `AppState` is the operative integration point for transport, persistence, freshness, and user-visible recovery behavior.

#### Meshtastic Client

- direct transport protocol implementation
- request/response orchestration for node list, telemetry, messages, and optional trace/routing

#### Bridge Sync Client

- protocol framing and version negotiation for Android companion sync
- snapshot and incremental update application
- command dispatch with correlation IDs

#### Persistence

- local cache of last-known-state
- settings, favorites, quick replies, diagnostics journal
- timestamps used for stale/fresh rendering

### Last-known-state cache

The current watch app persists a compact last-known-state cache in `AppState` under the app data directory as `meshwatch-state.json`.

The cache currently stores:

- active mode, mode labels, and connection labels
- selected node and selected direct BLE node labels
- quick-reply target
- last sync timestamp
- normalized nodes and messages
- diagnostics last-command text
- bounded diagnostics journal entries

The cache is written after snapshot application, connection updates, message updates, node updates, favorite changes, mode switches, and journal changes. On startup, `AppState` loads settings first, then the cache, then recomputes derived state and freshness. This ordering matters because persisted favorites and selected direct-node state are applied back onto restored cached nodes.

Settings and cache are intentionally separate:

- `QSettings` stores sticky user preferences and mode-related selections
- `meshwatch-state.json` stores replayable operational state for offline restoration

The watch UI should therefore be able to come up in a readable offline state even before a new bridge snapshot arrives.

#### Diagnostics / Logging

- ring-buffer or bounded journal
- recent errors, state transitions, sync attempts
- redaction support for sensitive fields

### Diagnostics journal

The current watch-side diagnostics journal is maintained inside `AppState` as a bounded in-memory list that is also persisted in the last-known-state cache.

Current behavior:

- new entries are timestamped on the watch at append time
- the newest entry is shown first
- the journal is capped at 8 entries
- exact duplicate head entries are suppressed
- journal entries cover mode-sheet actions, node selection, pairing attempts/results, command dispatch/results, snapshot application, message opens, and connection changes

`diagnosticsLastCommand` is tracked separately from the journal and is intended for a compact UI summary of the latest watch-originated command.

### Proposed source layout

```text
apps/watch-app/
├─ src/
│  ├─ app/
│  │  ├─ AppController.*
│  │  ├─ StateStore.*
│  │  └─ NavigationController.*
│  ├─ domain/
│  │  ├─ models/
│  │  ├─ services/
│  │  ├─ policies/
│  │  └─ usecases/
│  ├─ transport/
│  │  ├─ ITransportClient.*
│  │  ├─ bridge/
│  │  └─ ble/
│  ├─ meshtastic/
│  ├─ persistence/
│  ├─ diagnostics/
│  └─ main.cpp
├─ qml/
│  ├─ screens/
│  ├─ components/
│  └─ themes/
└─ tests/
```

## Android bridge architecture

### Responsibilities

- consume state and events from Meshtastic Android
- normalize data into shared-spec contracts
- persist last-known-state
- synchronize snapshots and deltas to the watch
- dispatch commands from the watch back into Meshtastic flows
- handle duplicate suppression, reconnect, and protocol mismatch

### Internal modules

- `meshtastic-adapter`
  Wraps Meshtastic Android integration points and shields the rest of the app from changes.
- `bridge`
  Owns watch communication, protocol framing, queueing, and reconnect logic.
- `storage`
  State cache, recent events, settings, diagnostics.
- `app`
  Android lifecycle, permissions, service hosting, and foreground/background policy.

## Mode model

The watch app exposes a single active mode abstraction:

- `PhoneBridge`
- `DirectNode`
- `Disconnected`

`Degraded` is not a separate top-level mode in the current watch implementation. It is available as a connection-state classification and should be treated as an overlay on the active mode rather than as an alternative mode value.

The UI must not directly depend on implementation details of either transport. It reads a normalized state model and dispatches intents.

## State model

The following state dimensions should be tracked separately:

- active mode
- transport connection state
- sync freshness
- current operation state
- last recoverable error

This avoids conflating `connected but stale` with `disconnected`, which matters for UX and recovery.

### Stale-data derivation

Current stale-data behavior is derived on the watch, not trusted directly from adapter payloads.

`AppState` currently computes freshness from:

- `m_lastSyncEpochMs`, updated when a snapshot, connection update, message update, node update, successful mode switch, or successful direct pairing result is applied
- a fixed stale threshold of 45 seconds in the current prototype build
- a 15-second timer that recomputes age labels and stale/not-stale status

Data is considered eligible to become stale when the watch is in either an active mode (`PhoneBridgeMode` or `DirectNodeMode`) or in `Connected` / `Syncing` connection states. Once the timestamp ages past the threshold, the UI flips to stale without requiring another transport event.

This produces an important watch-side invariant:

- stale data means "cached state is still readable but aging"
- disconnected means "no active link"
- error means "the latest attempted action failed"

The watch should continue rendering cached nodes/messages while stale, and should not drop into a disconnected empty-state solely because freshness expired.

## Event flow

1. A transport adapter emits a normalized event or snapshot.
2. The application layer validates version compatibility and timestamps.
3. Domain policies merge the update into state.
4. Persistence stores the new last-known-state.
5. The UI store emits updated view state to QML.
6. Diagnostics records relevant transitions or failures.

For the current codebase, steps 2 through 6 are materially implemented inside `AppState`, with the adapter surface staying intentionally small.

## Protocol strategy

The bridge protocol should support:

- full snapshot sync on reconnect or version boundary
- incremental updates for normal operation
- command requests and results with correlation IDs
- replay-safe or idempotent handling where possible
- duplicate suppression using message IDs and timestamps

## Battery strategy

- controlled BLE scan windows
- adaptive reconnect backoff
- update batching where latency is not critical
- power-profile driven sync cadence
- no aggressive polling loops in UI or application layers

## Error handling

The architecture must distinguish:

- transport unavailable
- transport connecting
- stale but readable cached data
- protocol mismatch
- command failure
- partial sync degradation

Each class maps to different UI affordances and recovery strategies.

### Fallback, degraded, and error-state expectations

The current watch-side implementation exposes `Disconnected`, `Connecting`, `Connected`, `Syncing`, `Stale`, `Degraded`, and `Error` connection-state enums, but only a subset is actively exercised by the current adapter mocks. The documentation contract should therefore distinguish between what exists structurally and what the current watch behavior actually does.

Current behavior:

- bridge mode activation is a user-initiated command, not an automatic failback
- direct BLE activation is a user-initiated pairing flow, not an automatic bridge fallback
- direct BLE pairing failure moves the watch into `ErrorState` with a `Failed` connection label until the pairing status is dismissed
- stale presentation is time-derived from the last successful sync-related event
- cached nodes/messages remain available while stale or after restart

Current expectations for watch-side consumers:

- adapter failures must preserve the last-known-state cache unless the data is known invalid
- command failures must surface a visible command-status message and a diagnostics journal entry
- recoverable failures should prefer `Degraded` or stale-readable UI over clearing the dashboard
- hard failures that block the current action may use `ErrorState`, but should still leave previously cached mesh data readable
- mode transitions should be explicit and journaled so the diagnostics screen explains how the watch reached its current state

Automatic fallback is not implemented yet on the watch side. Until that changes, docs and tests should assume:

- no implicit switch from bridge to direct BLE on companion loss
- no implicit switch from direct BLE back to bridge when the phone returns
- degraded recovery is primarily "stay on current mode, retain cache, expose status, let the user choose the next mode"

## Technology guidance

### Watch app

- `Qt 5 / QML`
- `C++17` unless platform constraints require older standard
- `CMake`
- optional SQLite or lightweight persistence layer depending on platform support

### Android bridge

- Kotlin preferred
- foreground or bound service model based on companion transport needs
- explicit permission handling for Bluetooth and background execution

## Open decisions

- exact watch-to-phone bridge transport on AsteroidOS companion path
- BLE stack details available on `catfish_ext`
- persistence engine selection on the watch
- schema format for shared contracts: JSON Schema, protobuf, or typed docs-first contract

These should be resolved in ADRs before implementation deepens.
