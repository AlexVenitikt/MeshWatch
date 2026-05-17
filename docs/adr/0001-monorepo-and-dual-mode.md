# ADR 0001: Monorepo and Dual-Mode Architecture

## Status

Accepted

## Context

MeshWatch must support two runtime paths:

- phone-assisted operation via Android bridge
- phone-free operation via direct BLE connection to a Meshtastic node

The watch UI should remain stable across both modes, and the project needs shared contracts, documentation, and tests across products.

## Decision

Use a monorepo containing:

- `apps/watch-app`
- `apps/android-bridge`
- shared docs and schemas under `docs/` and `schemas/`

Use a transport-agnostic watch app architecture where the application and domain layers consume normalized events from either:

- bridge sync client
- direct transport client

## Consequences

Positive:

- shared contracts and ADRs stay versioned with both products
- easier end-to-end testing of snapshot/update flows
- clearer ownership of cross-product changes
- UI and domain logic can stay independent from transport details

Negative:

- more tooling work up front
- cross-platform CI becomes more complex
- release cadence of watch app and bridge may need coordination

## Alternatives considered

### Separate repositories

Rejected because protocol and product evolution would drift more easily and cross-component changes would become slower.

### Bridge-only MVP architecture

Rejected as a long-term foundation because it would force UI/domain coupling to Android-specific assumptions and make direct mode a retrofit instead of a supported design path.
