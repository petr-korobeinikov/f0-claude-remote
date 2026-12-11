# Design

## Context

No layer of the application changes: the firmware sends whatever chord a file names, and the fix is in the example file and the guide.
The choice of the area letter is in the proposal.

## Goals / Non-Goals

**Goals:** `OpenSpec`'s two holds reach Claude Code through herdr with prefix `ctrl+o` and tmux with prefix `ctrl+k`.

**Non-Goals:** the parser's examples and tests, which name `ctrl+x ctrl+o ctrl+p` as any valid action; herdr's and tmux's configuration.

## Decisions

The places that name the chords:

| Place | Now | Becomes |
| --- | --- | --- |
| `docs/layouts/20-openspec.txt:12` | `ctrl+x ctrl+o ctrl+p` | `ctrl+x ctrl+p ctrl+p` |
| `docs/layouts/20-openspec.txt:23` | `ctrl+x ctrl+o ctrl+g` | `ctrl+x ctrl+p ctrl+g` |
| `docs/guide/layouts.md:86`, the key example | `ctrl+x ctrl+o ctrl+p` | `ctrl+x ctrl+p ctrl+p` |
| `docs/guide/layouts.md:157`, the area sentence | "Ctrl+X, Ctrl+O for OpenSpec" | "Ctrl+X, Ctrl+P for OpenSpec", then one sentence: Ctrl+O is left out, as a terminal multiplexer may take it as its prefix |
| `docs/guide/layouts.md:192-193`, `OpenSpec`'s block | `ctrl+x ctrl+o ctrl+p`, `ctrl+x ctrl+o ctrl+g` | `ctrl+x ctrl+p ctrl+p`, `ctrl+x ctrl+p ctrl+g` |

The multiplexer sentence names no tool: which key a multiplexer takes is its user's setting.

## Risks / Trade-offs

- A reader who copied the old block keeps `ctrl+x ctrl+o` in `keybindings.json` → the layout and the block change together on one page, and a chord with no binding runs nothing.
