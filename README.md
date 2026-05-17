# MeshWatch

MeshWatch is a dual-mode Meshtastic companion for AsteroidOS watches, targeting TicWatch Pro 2020 (`catfish_ext`).

The repository is organized as a monorepo with two products:

- `apps/watch-app`: native AsteroidOS watch application built with `Qt/QML`, `C++`, and `CMake`
- `apps/android-bridge`: Android companion/bridge that syncs Meshtastic data and commands between phone and watch

Supporting design and delivery assets live in:

- `docs/`: product, architecture, contracts, ADRs, test plan, backlog
- `schemas/`: bridge protocol and Meshtastic mapping schemas
- `.github/`: issue templates, PR template, CI workflow stubs

## Product scope

MeshWatch supports two operating modes:

1. `Phone Bridge Mode`
   The watch is connected to an Android phone running Meshtastic Android. Data and commands are exchanged through a companion bridge.
2. `Direct Node Mode`
   The watch connects directly to a Meshtastic node, with BLE as the MVP transport.

The MVP prioritizes:

- glanceable network and connection status
- incoming message notifications
- quick template-based replies
- node list and node details
- telemetry requests
- stale-state handling and offline cache

## Repository layout

```text
meshwatch/
├─ apps/
│  ├─ watch-app/
│  └─ android-bridge/
├─ docs/
│  ├─ adr/
│  ├─ PRD.md
│  ├─ architecture.md
│  ├─ api-contracts.md
│  ├─ backlog.md
│  └─ test-plan.md
├─ schemas/
│  ├─ bridge-protocol/
│  └─ meshtastic-mapping/
├─ tools/
├─ .github/
│  ├─ ISSUE_TEMPLATE/
│  ├─ workflows/
│  └─ PULL_REQUEST_TEMPLATE.md
├─ CODEOWNERS
├─ CHANGELOG.md
├─ CONTRIBUTING.md
└─ README.md
```

## Current status

This repository currently contains the initial product and engineering documentation scaffold. Application code, build system wiring, and CI implementations remain to be added in subsequent milestones.

## Milestones

- `M1`: Bridge Mode prototype
- `M2`: Direct BLE mode
- `M3`: Hardened beta
- `M4`: Production release

See [docs/PRD.md](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/docs/PRD.md), [docs/architecture.md](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/docs/architecture.md), and [docs/backlog.md](/C:/Users/alexv/Documents/NEURO/meshtastic-cli_asteroid-os/docs/backlog.md) for details.
