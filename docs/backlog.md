# MeshWatch Backlog

## M1: Prototype Bridge Mode

### Foundation

- Create monorepo build and package skeleton for watch app and Android bridge.
- Define shared protocol envelope and initial JSON fixtures.
- Set up repository automation, lint, and test runners.

### Watch app

- Implement app shell, navigation, and state store.
- Build `Dashboard`, `Messages`, `Node List`, and `Node Details` screens.
- Add stale-state rendering and last-sync indicator.
- Add quick actions with template replies and `SOS` confirmation flow.
- Add local persistence for last-known-state and favorites.

### Android bridge

- Establish service skeleton and Meshtastic integration boundary.
- Implement normalized snapshot generation.
- Implement command dispatcher for quick replies and data requests.
- Add durable queue and reconnect handling.

## M2: Direct BLE Mode

- Define direct transport interface and BLE adapter contract.
- Implement BLE scan window strategy and connect/disconnect flow.
- Add direct node list, messages, and telemetry request handling.
- Surface direct transport status in dashboard and diagnostics.
- Add fallback policy between bridge and direct modes.

## M3: Hardened Beta

- Implement version negotiation and protocol compatibility policy.
- Add duplicate suppression across snapshot and delta flows.
- Add recent event history.
- Add advanced diagnostics journal and export-friendly logs.
- Add power profiles and update cadence control.
- Expand integration and real-device coverage.

## M4: Production Release

- Finalize packaging and install/update flow.
- Lock release build environment and pinned dependencies.
- Stabilize CI/CD and release artifact generation.
- Complete end-user and contributor documentation.
- Run final regression and battery validation on target hardware.

## Cross-cutting ADR candidates

- choose watch persistence engine
- choose shared schema format
- choose watch-phone bridge transport
- choose state management pattern for Qt/QML application layer
