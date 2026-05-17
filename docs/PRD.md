# MeshWatch PRD / Technical Specification

## 1. Overview

**Project name:** MeshWatch  
**Target platform:** TicWatch Pro 2020 on AsteroidOS (`catfish_ext`)  
**Application type:** native AsteroidOS application with Meshtastic integration  
**Primary goal:** provide fast, glanceable access to Meshtastic events and core actions on a round smartwatch display

The application operates in two modes:

1. `Phone Bridge Mode`
   The watch is connected to an Android phone running Meshtastic Android. Data, notifications, and commands are exchanged through a companion bridge.
2. `Direct Node Mode`
   The watch connects directly to a Meshtastic node, primarily over BLE, without requiring a phone.

## 2. Platform context and constraints

### 2.1 Device

- Watch model: `TicWatch Pro 2020`
- AsteroidOS platform: `catfish_ext`
- Display: round
- Interaction model: one-handed, short sessions, glance-first

### 2.2 AsteroidOS constraints

- UI stack: `Qt / QML`
- Native logic: `C++`
- Build: `CMake`
- Packaging: `.ipk`
- Production build: `devtool / bitbake`
- Debug and install: `ADB`, `SSH`, `opkg`
- Battery and background task limits must be respected
- UX must not depend on long text entry or dense tabular layouts
- Unsupported watch capabilities must not be required for MVP

### 2.3 Meshtastic integration constraints

- Deprecated `AIDL` from Meshtastic Android must not be the sole critical integration path
- The architecture must support:
  - Android bridge mode
  - direct BLE connection to a Meshtastic node
  - future transport adapters such as TCP and Serial

## 3. Product goals

### 3.1 Primary goals

- show Meshtastic notifications and events on the watch
- display network and node status
- send short, quick-reply messages
- request telemetry and node state
- support operation without a phone in direct mode
- minimize watch battery impact

### 3.2 Non-goals for v1

- full chat UX comparable to a phone
- complex node configuration from the watch
- maps, dense navigation, or table-heavy views
- voice input
- long-form keyboard text entry

## 4. User scenarios

### 4.1 Core scenarios

1. The user receives a new Meshtastic message notification on the watch.
2. The user opens the notification and replies with a template.
3. The user reviews the list of available nodes and their short status.
4. The user opens a node details card and sees key metrics.
5. The user manually requests updated node data.
6. The user switches between `Phone Bridge Mode` and `Direct Node Mode`.
7. The user sees a connection loss and the app marks cached data as `stale`.

### 4.2 Field scenarios

1. The user quickly checks whether the mesh is reachable and how many active nodes are nearby.
2. The user sends `SOS` or another preconfigured short command.
3. The user connects directly to a Meshtastic node without a phone.
4. The user receives vibration alerts for important events or connection loss.

## 5. Functional requirements

### 5.1 Phone Bridge Mode

Required:

- receive Meshtastic notifications from Android
- display recent messages
- list known nodes
- display short node status
- send quick replies from templates
- request telemetry and node state
- show last sync time
- cache last-known-state when disconnected

Bridge requirements:

- consume data from Meshtastic Android local state
- normalize state into internal contracts
- sync state and events to the watch
- route commands from watch back to Android and Meshtastic
- maintain a durable outbound/inbound queue
- persist last-known-state
- handle reconnection and version mismatch

### 5.2 Direct Node Mode

Required:

- scan and connect to a Meshtastic node over `BLE`
- show current connection status
- retrieve node list
- display recent events and messages
- send quick messages
- request:
  - telemetry
  - position
  - device metrics
  - routing/trace when supported
- persist last-known-state locally

Additional requirements:

- architecture must be transport-agnostic
- BLE is the MVP transport
- TCP/Serial must be addable later without reworking UI or domain layers

### 5.3 Additional useful features

User-facing:

- favorite nodes
- custom quick message templates
- recent event history
- node filters:
  - all
  - favorites
  - recently active
  - strong signal
  - requires attention
- auto-suggest direct mode when bridge mode is unavailable
- quiet/night notification mode
- vibration settings
- power profiles:
  - maximum battery
  - balanced
  - frequent updates

Diagnostics:

- current mode
- BLE status
- bridge status
- protocol version
- last successful sync time
- recent errors
- `stale` versus `fresh` state

Emergency:

- `SOS / ALERT` action
- confirmation before sending
- dedicated vibration pattern for emergency events

Future-facing:

- watchface companion
- quick settings tile or launcher shortcut
- glance view for network state and unread messages

## 6. UI / UX requirements

### 6.1 Principles

- design explicitly for a round display
- keep core content inside a round-safe zone
- avoid critical text or buttons near the physical edge
- use large touch targets
- one screen, one task
- key information should be readable in 1 to 2 seconds
- prioritize status over dense detail
- minimize text input
- default to template-based actions and short commands

### 6.2 Visual structure

- large typography
- high contrast
- outdoor readability
- vertical lists and cards
- short labels
- simple back navigation
- scrolling is acceptable, clutter is not
- support glanceable use and vibration cues

### 6.3 Primary screens

1. `Dashboard`
   - current mode
   - connection state
   - node count
   - latest message
   - last sync time
2. `Node List`
   - name
   - state
   - signal or last heard
   - favorite indicator
3. `Node Details`
   - name
   - role/type
   - battery
   - last heard
   - hops
   - RSSI/SNR when available
   - position when available
4. `Messages`
   - recent inbound messages
   - open message
   - quick reply by template
5. `Quick Actions`
   - `OK`
   - `Acknowledged`
   - `On site`
   - `Check link`
   - `Need help`
   - custom templates
   - `SOS`
6. `Connection Status`
   - phone bridge connected/disconnected
   - direct mode connected/disconnected
   - stale state
   - reconnection progress
7. `Diagnostics`
   - mode
   - transport
   - sync age
   - errors
   - protocol version
8. `Settings`
   - notifications
   - vibration
   - power saving
   - auto-switch mode behavior

## 7. Application states

The app must explicitly support:

- `disconnected`
- `connecting`
- `phone_bridge_connected`
- `direct_connected`
- `syncing`
- `stale_data`
- `degraded`
- `error`

Each state must define:

- visual indicator
- permitted user actions
- auto-recovery behavior
- UI fallback behavior

## 8. Architecture

### 8.1 Approach

Recommended approach: monorepo with two products.

Products:

1. `watch-app`
2. `android-bridge`
3. `shared-spec`

### 8.2 Logical layers

Watch app:

- `UI`
- `Application / State Management`
- `Domain`
- `Transport Adapters`
- `Meshtastic Client`
- `Bridge Sync Client`
- `Persistence`
- `Diagnostics / Logging`

Android bridge:

- `Meshtastic Integration Layer`
- `State Cache`
- `Bridge Transport Layer`
- `Command Dispatcher`
- `Message Queue`
- `Diagnostics`

### 8.3 Principles

- feature-based modules
- clear interfaces between domain and transport
- typed models
- dependency injection
- minimal logic in QML
- event-driven state updates
- offline-first cache
- retry/backoff instead of aggressive polling

## 9. Repository structure

```text
meshwatch/
├─ apps/
│  ├─ watch-app/
│  │  ├─ src/
│  │  │  ├─ app/
│  │  │  ├─ domain/
│  │  │  ├─ transport/
│  │  │  ├─ meshtastic/
│  │  │  ├─ persistence/
│  │  │  ├─ diagnostics/
│  │  │  └─ main.cpp
│  │  ├─ qml/
│  │  │  ├─ screens/
│  │  │  ├─ components/
│  │  │  └─ themes/
│  │  ├─ resources/
│  │  ├─ tests/
│  │  ├─ CMakeLists.txt
│  │  └─ package/
│  └─ android-bridge/
│     ├─ app/
│     ├─ bridge/
│     ├─ meshtastic-adapter/
│     ├─ storage/
│     ├─ tests/
│     ├─ build.gradle.kts
│     └─ settings.gradle.kts
├─ docs/
│  ├─ PRD.md
│  ├─ architecture.md
│  ├─ api-contracts.md
│  ├─ adr/
│  └─ test-plan.md
├─ schemas/
│  ├─ bridge-protocol/
│  └─ meshtastic-mapping/
├─ tools/
├─ .github/
│  ├─ workflows/
│  ├─ ISSUE_TEMPLATE/
│  └─ PULL_REQUEST_TEMPLATE.md
├─ CODEOWNERS
├─ CHANGELOG.md
├─ CONTRIBUTING.md
└─ README.md
```

## 10. Data contracts

### 10.1 Core entities

`NodeSummary`

- `nodeId`
- `shortName`
- `longName`
- `role`
- `lastHeardAt`
- `batteryLevel`
- `signalQuality`
- `rssi` optional
- `snr` optional
- `hopCount` optional
- `position` optional
- `isFavorite`
- `status`

`MessageSummary`

- `messageId`
- `fromNodeId`
- `toNodeId`
- `timestamp`
- `text`
- `priority`
- `isRead`
- `sourceMode` (`bridge` / `direct`)

`TelemetrySnapshot`

- `nodeId`
- `timestamp`
- `batteryLevel`
- `voltage`
- `deviceMetrics`
- `environmentMetrics` optional
- `position` optional

`SyncStatus`

- `mode`
- `connectionState`
- `lastSyncAt`
- `dataAgeSeconds`
- `protocolVersion`
- `lastError`

### 10.2 Bridge message contract

Watch to bridge:

- `SendQuickMessage`
- `SendAlertMessage`
- `RequestNodeList`
- `RequestNodeDetails`
- `RequestTelemetry`
- `MarkMessageRead`
- `SetFavoriteNode`
- `SetSettings`
- `SwitchModeIntent`

Bridge to watch:

- `SyncSnapshot`
- `NodeListUpdated`
- `NodeStatusChanged`
- `MessageReceived`
- `TelemetryUpdated`
- `ConnectionStateChanged`
- `CommandResult`
- `ErrorEvent`

Contract requirements:

- message versioning
- idempotency where possible
- timestamp on every event
- correlation ID for commands
- duplicate protection
- partial snapshot/update flow support

## 11. Non-functional requirements

### 11.1 Performance

- dashboard must open quickly without heavy work
- UI refreshes must not cause visible lag
- lists must remain smooth with dozens of nodes

### 11.2 Power consumption

- no constant aggressive BLE scanning
- use controlled scan windows
- use reconnection backoff
- batch updates where possible
- limit background sync frequency
- vary update frequency by power profile

### 11.3 Reliability

- tolerate temporary connection loss
- handle stale cache correctly
- handle version mismatch correctly
- degrade gracefully between modes
- keep a local error/event journal

### 11.4 Security

- no secrets in the repository
- do not commit keys or private tokens
- minimize sensitive data in logs
- redact sensitive fields in debug logs
- handle Bluetooth and companion permissions explicitly

## 12. Testing

### 12.1 Unit tests

Cover:

- domain logic
- model transformation
- stale-state handling
- node filtering and sorting
- status rendering rules
- bridge protocol mapping
- duplicate handling
- reconnection policy

### 12.2 Integration tests

Cover:

- watch app to bridge protocol
- bridge to Meshtastic adapter
- direct BLE flow
- fallback between modes
- snapshot/update synchronization

### 12.3 UI and smoke tests

Verify:

- round screen safe zones
- text readability
- long node names
- gestures and buttons
- connection errors
- stale-state rendering
- vibration and notifications

### 12.4 Device testing

Smoke tests on real TicWatch Pro 2020 hardware with AsteroidOS are mandatory.

## 13. Git and development process

### 13.1 Rules

- trunk-based development
- short-lived branches
- protected `main`
- pull-request based workflow
- mandatory code review

### 13.2 Commit conventions

Use Conventional Commits:

- `feat:`
- `fix:`
- `refactor:`
- `test:`
- `docs:`
- `build:`
- `ci:`
- `chore:`

### 13.3 Required repository artifacts

- `README.md`
- `CONTRIBUTING.md`
- `CODEOWNERS`
- `CHANGELOG.md`
- issue templates
- PR template
- ADR documents

### 13.4 Forbidden to commit

- build artifacts
- temporary files
- secrets
- keys
- unnecessary local IDE settings

## 14. CI/CD

### 14.1 Required checks

- build watch app
- build android bridge
- lint
- unit tests
- integration tests
- package validation
- basic artifact generation

### 14.2 Release pipeline

- semantic versioning
- release tags
- changelog generation
- release artifact builds
- release note publication
- CI artifact retention

### 14.3 Build requirements

- reproducible builds
- pinned dependency versions
- documented build environment

## 15. Milestones

### M1. Prototype Bridge Mode

Goal: minimum viable Android-bridge prototype.

Scope:

- dashboard
- incoming notifications
- node list
- node details
- quick template replies
- basic companion bridge
- local state cache

### M2. Direct BLE Mode

Goal: operate without a phone.

Scope:

- BLE scan/connect
- direct node communication
- telemetry request
- quick direct messages
- direct mode diagnostics

### M3. Hardened Beta

Goal: stabilization.

Scope:

- stronger retry/backoff
- duplicate protection
- version negotiation
- event history
- favorites
- advanced diagnostics
- broader test coverage

### M4. Production Release

Goal: release readiness.

Scope:

- release packaging
- CI/CD hardening
- completed docs
- changelog and release notes
- regression pass on real device
- battery behavior validation

## 16. Definition of Done

A feature is done when it:

- is implemented in code
- has appropriate unit/integration coverage
- is documented
- is verified against the round UI
- does not break the battery budget
- passes code review
- passes CI
- has clear error and connection-loss behavior

## 17. Risks and assumptions

### 17.1 Risks

- Meshtastic Android internal interfaces may change
- AsteroidOS background and BLE behavior may impose additional limits
- direct BLE behavior may vary by Meshtastic firmware version
- round display size sharply limits information density
- latency and battery degradation may appear under load

### 17.2 Assumptions

- Android bridge will be a maintained component, not a brittle hack around deprecated AIDL
- core Meshtastic data can be normalized into a stable internal contract
- MVP does not require long-form compose UI
- MVP prioritizes reliability, status visibility, and short actions over feature parity with larger clients

## 18. MVP success criteria

MVP is successful if the user can:

- identify current mode and connection status
- receive a Meshtastic message on the watch
- open the message and answer with a template
- view the node list
- open node details
- request basic node data
- use direct mode in at least one stable BLE scenario
- understand when data is stale
- use the app without noticeable autonomy degradation

## 19. Recommended next documents

- `docs/architecture.md`
- `docs/api-contracts.md`
- `docs/test-plan.md`
- `docs/adr/0001-monorepo-and-dual-mode.md`
- `docs/backlog.md`
