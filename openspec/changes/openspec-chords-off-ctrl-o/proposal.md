# Proposal

## Why

`OpenSpec`'s holds send `ctrl+x ctrl+o ctrl+p` and `ctrl+x ctrl+o ctrl+g` (`docs/layouts/20-openspec.txt:12`, `:23`),
and inside herdr neither command runs:
herdr's prefix is set to `ctrl+o` (`~/.config/herdr/config.toml`, `[keys] prefix`),
so herdr takes `^O` and the key after it, and the terminal gets `^X` alone.
On 2026-12-11, `/bin/cat -v` under `stty -iexten -icanon` showed `^X` for each hold, and the same for the chord typed on the Mac's keyboard.
The remote is not at fault: the SD card's file and the installed `.fap` match `develop`.
A multiplexer's prefix is any key its user picks (herdr's `[keys] prefix`, tmux's `prefix`),
and the owner keeps `ctrl+o` for herdr and `ctrl+k` for tmux. So the example layout leaves both out.

Decisions:

- **The chords move, not herdr's prefix,** by the owner's call: the example then works under the owner's terminal stack as it stands.
- **The area letter becomes `ctrl+p`:** propose `ctrl+x ctrl+p ctrl+p`, apply `ctrl+x ctrl+p ctrl+g`.
  Claude Code takes `ctrl+x` with `a`, `b`, `e`, `k` and `s` (`docs/guide/layouts.md:155`);
  `o` is herdr's prefix and `k` tmux's; `f`, `l`, `q` and `x` are bound in `docs/guide/claude-code-setup.md`;
  and `layout-keys` reserves `a`, `b`, `c`, `d`, `h`, `i`, `m` and `z`.
  herdr binds `ctrl+p` only inside its navigate mode (`herdr --default-config`, `navigate_workspace_*`: "These local shortcuts win while navigate mode is open").
- **No test:** the fault is in a terminal's configuration, and no test in this repository can see it.
- **The parser's examples keep `ctrl+x ctrl+o ctrl+p`** (`layout-actions`, `layout-keys`, `test/layout_reader_test.c`): there it is any valid action, and it stays valid.
- **Relatively simple:** one example file and one page of the guide, no code; implemented on `develop`.
- **It builds on `develop` alone.** Of the queued plans, only `name-width-once` touches `docs/guide/layouts.md`, at `:63`, which this change leaves alone.
- **It lands as `fix(docs): move OpenSpec's chords off ctrl+o`.**

## What Changes

- `docs/layouts/20-openspec.txt`: the actions of Up's and Down's holds.
- `docs/guide/layouts.md`: the key example, the area sentence plus why `ctrl+o` is left out, and `OpenSpec`'s `keybindings.json` block.

## Capabilities

### New Capabilities

### Modified Capabilities
- `user-guide`: `Button layouts give three examples`, its scenario `The chords`.

## Impact

`docs/` only. The owner copies the new file to the SD card and moves their `keybindings.json` lines; neither is in the repository.
