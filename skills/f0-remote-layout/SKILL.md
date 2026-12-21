---
name: f0-remote-layout
description: Composes a button layout for F0 Claude Remote, the Flipper Zero app that drives Claude Code, together with the keybindings.json lines it needs, and gives the commands that install and undo them. Use when the user wants to put a Claude Code command or a skill on a button of the Flipper, to make or change a layout file, or to bind keys for the app.
compatibility: Claude Code on macOS or Linux
---

# F0 Remote Layout

Compose a layout file and the `keybindings.json` it needs, in a working folder.
The user installs both: change nothing outside the working folder,
and run none of the commands from [Hand over](#5-hand-over) yourself.

Ask every question with `AskUserQuestion`, with ready answers,
so that the user picks and never has to explain at length.
Speak the user's language; the files stay in ASCII.

Read these before composing:

- [reference/layouts.md](reference/layouts.md): the form of a layout file, its keys, labels and mistakes.
- [reference/claude-code-setup.md](reference/claude-code-setup.md): the keys the app's own commands and dictation are bound to.
- `example/10-default.txt`, `example/20-openspec.txt`, `example/30-read.txt`: the ready layouts.
  A `--8<--` line in `layouts.md` stands for one of them.

## 1. Ask about the computer

Find the config directory without opening anything in it:

```shell
d="${CLAUDE_CONFIG_DIR:-$HOME/.claude}"
echo "$d"
test -d "$d" || echo "no such directory"
```

If it does not exist, ask for the right path first. Never create it.
Then ask in one round:

1. May I read `keybindings.json`? Name its full path in the question.
2. Where to work: a temporary folder, or a folder the user names?
3. Which terminal multiplexer runs around Claude Code, and what is its prefix?
   Offer none, tmux with `ctrl+b` and GNU screen with `ctrl+a`; another prefix comes as the user's own answer.

Make a new folder for this run, in the temporary folder or in the one named,
and overwrite nothing that is already there. Its `keybindings.json` takes the new lines:

- With leave to read the user's file, copy it there twice, as `keybindings.before.json`, which stays as it is, and as `keybindings.json`.
  If it is not valid JSON, show where it breaks and stop.
- If the user has no such file, start `keybindings.json` as `{"bindings": []}`.
- Without leave, start it the same way, and do not look whether the user has one.

## 2. Agree on the layout

Ask how to choose the layout, in one question with four answers:

1. By the commands used in every project over the last 30 days.
2. By the commands used in this project over the last 30 days.
3. By the user's own words: a sentence or two on what matters with the remote in hand. They may come at once, as the free answer.
4. From a ready layout or an empty one.

Say in the question what the first two read: a script on this computer reads `history.jsonl` in the config directory, which holds the user's prompts.
You see the names of commands and the number of their calls, and never a prompt or a command's arguments.

### By the commands used

Never open `history.jsonl` yourself, with any tool. Run the script alone:

```shell
node "${CLAUDE_SKILL_DIR}/script/count_commands.mjs" \
    '<config>' \
    <command>...
```

Name after the config directory the commands worth a button: the skills of this session, and built-in commands.
Leave out those run once in a while, as `/login` and `/theme`. The script counts no others.
For this project alone, put `--project '<path>'` before the config directory.
If it stops with a reason, or counts too few calls to choose by, say so and go on by the user's own words.

### From a ready layout or an empty one

Ask which: `Default`, `OpenSpec`, `Read`, each with what its holds do, or an empty one, with OK's tap for Enter and OK's hold for `voice`.
For a ready one, take its taps and holds as they are; the user changes them in the proposal.

### Propose

Show a table of button, tap, hold and the reason for each in a few words: the number of calls, the user's own words, or the base.
Except where the user's words or the base say otherwise, propose:

- arrows on the taps of Up, Down, Left and Right, and Enter on OK's;
- `voice` on OK's hold;
- `next layout` on Right's hold;
- `esc` on Left's hold: it stops a turn and closes a panel or a menu;
- the two commands that matter most on the holds of Up and Down.

A proposal always offers both `next layout` and `esc`. If the base lacks one, as `Default` lacks `esc`, name it and say which button could take it.
If the user drops `esc` while a command opens a panel or a menu, as `/usage` and `/model` do, warn that only the keyboard will close it.
If arrows are gone, warn that no button moves in a menu.
If more commands matter than there are holds, offer the rest as a second layout, one press of `next layout` away.
A second layout keeps the taps, `voice`, `esc` and `next layout` where the first has them, and gets a table of its own.

Then ask whether it fits, with the likeliest changes as the other answers. Any action may go on any button, OK included, but `voice` on a hold alone.
Where a change puts an action on a taken button, swap the two.
An action new to the layout has no place to give in return: ask where the one it displaces goes, to another button, to a second layout or away.
None leaves the layout unless the user says so.
Show the table again after each change, until the user agrees.

## 3. Compose

Write each layout file as `<number>-<name>.txt`, in the form `reference/layouts.md` gives.
The number places it among the user's other files, so take one past the examples', such as `40`, and `50` for a second.
Name the layout after what its holds do, in one short word that is not a ready layout's name.
Keep each `text` no longer than the examples' own, and shorter beside a tap that has a text too: the screen cuts what does not fit.

Find each command its keys, by the first of these that applies:

1. The user's `keybindings.json` already runs it by keys a layout file takes, with no multiplexer's prefix among them: use those, and add no line.
2. `reference/claude-code-setup.md` or `reference/layouts.md` gives it a chord that is free: use that one.
3. Make a chord: `ctrl+x ctrl+<letter>`,
   or `ctrl+x ctrl+<area> ctrl+<letter>` for commands of one family, as OpenSpec has `ctrl+p`.
   Take a letter of the command's name if one is free, and any other if not.
   Where the multiplexer's prefix is `ctrl+x` itself, open the chord with another letter that is free.

A chord made or taken from a reference has none of these letters, in any place:

- the eight `reference/layouts.md` refuses, and `o`, which it leaves out;
- the multiplexer's prefix;
- `q`, and any other key bound to `voice:pushToTalk`: it starts a recording even inside a chord.

A chord is free if it neither equals, opens nor continues another that is taken:

- in any binding block of the user's file, whatever its context;
- in the two reference files, by another command;
- by Claude Code itself. Read the current list under "Unbind default shortcuts" in
  <https://code.claude.com/docs/en/keybindings.md>.
  If the page cannot be read, avoid `a`, `b`, `e`, `k`, `r` and `s` after `ctrl+x`, and say that the list was not checked.

`voice` always sends `ctrl+q`, so it needs the line `"ctrl+q": "voice:pushToTalk"`.
If the user's file gives `ctrl+q` to something else, or it is the multiplexer's prefix, say which and ask:
leave OK's hold without voice, or stop until the user frees the key.

Add to the `Chat` binding block, or to a new one where the file has none,
the lines this layout sends and the file lacks, and no others.
Only add: never change, move, reformat or remove a line of the user's.

## 4. Check

Check the files themselves, not your memory of writing them. Fix what fails, and check again:

- The layout file has none of the mistakes `reference/layouts.md` lists. Go through its table row by row.
- Every chord in the layout file has its line in `keybindings.json`, letter for letter.
- `keybindings.json` parses, by `jq`, `python3` or `node`, whichever the computer has.
- No key stands twice in a binding block. A parser hides this, so look at the text.
- Where there is a `keybindings.before.json`, its `diff` with `keybindings.json` shows added lines alone,
  but for a comma or a bracket that an added line needs.

## 5. Hand over

Tell the user, in this order:

1. What each button will do: a table of button, tap and hold, with what differs from a ready layout marked, if it came from one.
2. What changes in `keybindings.json`: the diff, or the whole file where the user had none, and what each new line runs.
   Claude Code takes the file as soon as it is installed, with no restart.
3. The commands that install it, and those that undo it.
4. How the layout file reaches the device.
5. What the layout needs besides, as the reference files tell:
   `/voice hold` for `voice`, and `/tui fullscreen` for `pageup` and `pagedown`.
6. What was not checked, if anything. The fit of the labels on the screen always belongs here.

### Commands for `keybindings.json`

Fill in full paths, never `$CLAUDE_CONFIG_DIR` or `~`:
the user's terminal may have another value.
Put each path in single quotes, since it may hold spaces, and write an apostrophe in it as `'"'"'`.
Keep the full paths of the programs too, since a user's shell may alias them;
where one is missing on this computer, take its path from `type -P` in `bash`.
Keep the line breaks below: one path a line reads on a phone too, and nothing may follow a `\`.

If the user had a `keybindings.json`, pick a backup name that is free beside it. To install:

```shell
/usr/bin/cmp \
    '<work>/keybindings.before.json' \
    '<config>/keybindings.json' \
    && (set -C; /bin/cat \
        '<config>/keybindings.json' \
        > '<config>/keybindings.json.backup') \
    && /bin/cp \
        '<work>/keybindings.json' \
        '<config>/keybindings.json'
```

It stops if the file has changed since it was copied, or if the backup's name is taken.
`cp` writes through a symbolic link, so a file kept among dotfiles stays linked; do not use `mv`.
To undo:

```shell
/usr/bin/cmp \
    '<work>/keybindings.json' \
    '<config>/keybindings.json' \
    && /bin/cp \
        '<config>/keybindings.json.backup' \
        '<config>/keybindings.json' \
    && /bin/rm \
        '<config>/keybindings.json.backup'
```

If there was no `keybindings.json`, to install and to undo:

```shell
(set -C; /bin/cat \
    '<work>/keybindings.json' \
    > '<config>/keybindings.json')
```

```shell
/usr/bin/cmp \
    '<work>/keybindings.json' \
    '<config>/keybindings.json' \
    && /bin/rm \
        '<config>/keybindings.json'
```

The first fails if the file has appeared meanwhile, and leaves it whole. Then run the skill again, so that it takes the new file into account.
Both ways to undo stop if the file was changed after it was installed, and need the working folder:
where the system may clear it, say so.

If no line had to be added, give no commands and say so.
Without leave to read `keybindings.json`, give no commands either:
give the lines to add to its `Chat` binding block, and say that they were not checked against the user's own.

### The layout file

The user copies it to `apps_data/f0_claude_remote/layout/` on the SD card with qFlipper's File manager,
making the folder if it is not there, under a name no file there has.
Then the user exits the app and opens it again.
It opens with the file it had last, or with the first by name,
so with other files on the card the user may have to move to the new layout:
by `next layout`, on Right's hold in the examples, if the layout in use has it,
or in the options, by a tap on Back, then on Right in the `Layout` row.
If the app opens with a notice, it names the file, the line and the mistake: ask the user for its text, and fix the file.
