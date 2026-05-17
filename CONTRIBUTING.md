# Contributing

## Development model

The project follows trunk-based development with short-lived branches:

- `feature/*`
- `fix/*`
- `chore/*`

All changes land through pull requests into the protected `main` branch.

## Commit conventions

Use Conventional Commits:

- `feat:`
- `fix:`
- `refactor:`
- `test:`
- `docs:`
- `build:`
- `ci:`
- `chore:`

## Pull request expectations

Every PR should:

- describe the user or system problem being solved
- describe the chosen technical approach
- list risks, limitations, and follow-up work
- include tests appropriate to the change
- update documentation when behavior or contracts change

## Engineering rules

- Keep QML thin; business logic belongs in C++ and domain/application layers.
- Preserve transport-agnostic boundaries between UI, domain, and integrations.
- Prefer event-driven updates and backoff/retry over aggressive polling.
- Treat battery usage as a first-class requirement.
- Design every important screen for a round display and short watch interactions.

## Testing policy

Before merging, validate as appropriate:

- unit tests
- integration tests
- package/build validation
- round-screen UI behavior
- stale/offline behavior
- connection failure and recovery paths

## Secrets and artifacts

Never commit:

- secrets
- signing keys
- private tokens
- local IDE state unless explicitly required
- build artifacts
- temporary files
