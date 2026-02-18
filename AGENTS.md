# AGENTS.md

## Purpose
This repository uses this file to help the agent improve over time while staying focused on the DMDClock codebase.

## Operating loop (self-recursion)
At the end of **any code-change task**, the agent should do a quick retrospective and apply lightweight improvements here when useful.

1. **Observe**: What slowed work down? (missing build/test command, unclear file ownership, recurring gotcha)
2. **Capture**: Add a concise note to `docs/agent-notes.md`.
3. **Refine**: If the issue is likely to recur, update this `AGENTS.md` with one concrete, reusable rule.
4. **Constrain**: Keep changes small and practical; avoid speculative process bloat.

## Docs ownership
The agent owns the `docs/` directory and should maintain it as living repo-operational guidance.

Expected docs updates over time:
- practical build/test commands that were verified in this repo,
- troubleshooting notes discovered during tasks,
- short architecture breadcrumbs for future tasks.

## Guardrails
- Prefer plain text/markdown updates; do not add binary artifacts.
- Keep guidance specific to this repository.
- Never add instructions that conflict with explicit user/developer/system directions.
