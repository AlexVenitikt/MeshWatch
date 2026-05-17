# MeshWatch Test Plan

## Scope

This plan covers the watch app, Android bridge, and shared protocol behavior required for MVP through beta hardening.

## Test goals

- validate correctness of dual-mode behavior
- protect round-screen usability
- catch stale-state and reconnect regressions
- control battery-impact regressions
- verify bridge protocol compatibility and duplicate handling

## Test layers

### Unit tests

Watch app:

- node sorting and filtering
- state reducers and event application
- stale/fresh evaluation policies
- connection state mapping
- view-model formatting for round UI constraints
- duplicate suppression
- retry/backoff policy logic
- last-known-state cache serialization/deserialization
- settings restore and favorite override application onto restored nodes
- stale-data derivation from local timestamps instead of adapter-provided labels
- diagnostics journal trimming, ordering, and duplicate-head suppression
- direct BLE pairing success/failure state transitions
- command-status behavior for recoverable failures without clearing cached mesh data

Android bridge:

- Meshtastic-to-contract mapping
- queue behavior
- command correlation
- reconnect logic
- snapshot generation
- version mismatch handling

Shared:

- envelope serialization/deserialization
- schema validation
- timestamp parsing and ordering rules

### Integration tests

- watch app bridge client against protocol fixtures
- Android bridge against Meshtastic adapter test doubles
- direct BLE transport flow with simulated device behavior
- full snapshot then delta application
- user-driven mode switch from bridge to direct BLE
- last-known-state restore after restart
- bridge snapshot restore followed by stale transition without new transport events
- direct BLE pairing result application while cached bridge data remains readable
- command result correlation so late/out-of-order results do not overwrite the wrong pending action
- diagnostics journal persistence across restart
- connection-update-only flows that refresh freshness without replacing cached nodes/messages

### UI and smoke tests

- dashboard readability on round screen
- node list truncation and long-name behavior
- node detail layout in safe zone
- stale-state banners and action availability
- quick action taps with large touch targets
- diagnostics screen visibility under error conditions
- notification and vibration flows where testable
- stale dashboard rendering with restored cached data before a fresh bridge snapshot arrives
- error-state pairing dialog behavior with dismiss/reset semantics
- degraded/error presentations that preserve node/message visibility
- diagnostics screen ordering and truncation with a full 8-entry journal

### Device tests

Must run on real TicWatch Pro 2020 with AsteroidOS:

- install and launch
- bridge mode end-to-end sync
- direct BLE pair/connect flow
- suspend/resume behavior
- reconnect after link loss
- battery behavior across power profiles

## Test data and fixtures

Prepare fixtures for:

- empty mesh
- small mesh with 3 to 5 nodes
- large mesh with dozens of nodes
- stale nodes
- duplicate messages
- malformed or partial updates
- protocol version mismatch
- emergency message flow
- restored cache with valid nodes/messages but expired freshness timestamp
- restored cache with empty journal and with full capped journal
- command failure results that should leave cached state intact
- direct BLE pairing rejection and retry flow

## Entry criteria per milestone

### M1

- snapshot sync fixture exists
- watch dashboard, messages, and node list present
- unit tests for reducers and mapping in place

### M2

- BLE simulator or controlled direct-node test path available
- transport abstraction stable enough to swap bridge and BLE
- pairing result fixtures cover both successful direct-mode entry and error-state rejection

### M3

- diagnostics journal implemented
- duplicate protection and version negotiation implemented
- cache restore, stale derivation, and command-result correlation tests implemented

### M4

- release packaging defined
- real-device regression checklist stable

## Exit criteria

Release candidate should satisfy:

- all required unit tests passing
- integration tests passing for bridge and direct critical paths
- no critical UI clipping on round display
- no known crashers in reconnect or stale-state transitions
- acceptable battery behavior in field smoke tests
- restored cached data survives restart, stale aging, and recoverable transport failures
- diagnostics journal explains the latest mode switch, command, and most recent failure path

## Manual regression checklist

1. Receive new message in bridge mode.
2. Open the message and reply using a template.
3. Open node list and then node details.
4. Disconnect the phone and verify stale-state behavior.
5. Wait past the stale threshold and verify cached nodes/messages remain visible while the sync label ages.
6. Restart the watch app before reconnecting and verify the last-known-state cache restores the previous dashboard, nodes, messages, favorites, and diagnostics journal.
7. Reconnect and verify snapshot recovery.
8. Switch to direct mode and connect to a node over BLE with a valid PIN.
9. Retry direct mode with an invalid PIN and verify `ErrorState` messaging, retained cached data, and dismissal back to a waiting state.
10. Request telemetry from a node.
11. Trigger and cancel `SOS`; then confirm and send it.
12. Verify diagnostics screen reflects the latest mode, command, pairing attempt, and errors in newest-first order.
13. Leave the app idle and observe battery impact over a reasonable interval.

## Current watch-side fallback and degraded-path expectations

The current implementation does not automatically switch between bridge mode and direct BLE mode. Test execution should therefore validate the present watch-side contract rather than assume future auto-fallback behavior.

Required expectations:

- companion loss should age into stale cached UI first, not immediately clear state
- user-visible cached nodes/messages should survive recoverable bridge and pairing failures
- direct BLE pairing rejection should produce an error presentation and diagnostics journal entry without deleting cached bridge data
- returning to bridge mode is an explicit user action that should produce a command result and diagnostics entry
- `DegradedState` should be verified in the current prototype by letting bridge-backed data age past the stale threshold while cached nodes/messages remain visible and the direct BLE fallback suggestion becomes available
