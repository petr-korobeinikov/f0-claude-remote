# Design

## Context

See `proposal.md`, Why.
No code moves between layers:
the core, the UI, the platform and the tests gain and lose empty lines alike,
and `openspec/config.yaml` a paragraph.

| Fact | Where |
|---|---|
| `mise exec -- ufbt lint` runs `clang-format --Werror --style=file -i --dry-run` on every `.c` and `.h` under `src/` and `test/` | SDK 1.5.1, `scripts/lint.py:11`, `:68-79`, `:89-92`; `scripts/ufbt/SConstruct:342-355` |
| The toolchain's clang-format is 18.1.8 | `.ufbt/toolchain/arm64-darwin/bin/clang-format --version` |
| `.clang-format` is the SDK's byte for byte | `cmp` with the SDK's `scripts/ufbt/project_template/.clang-format` |
| `MaxEmptyLinesToKeep: 1`: "The maximum number of consecutive empty lines to keep." | [ClangFormatStyleOptions, 18.1.8](https://releases.llvm.org/18.1.8/tools/clang/docs/ClangFormatStyleOptions.html) |
| `KeepEmptyLinesAtTheStartOfBlocks: false` drops an empty line after a line ending in `{` | the same page; [`UnwrappedLineFormatter.cpp:1475-1483`](https://github.com/llvm/llvm-project/blob/llvmorg-18.1.8/clang/lib/Format/UnwrappedLineFormatter.cpp#L1475-L1483) |
| An empty line before a `}` or `};` alone on its line is dropped whatever the options; before `} while(0);` it stays | [`UnwrappedLineFormatter.cpp:1459-1466`](https://github.com/llvm/llvm-project/blob/llvmorg-18.1.8/clang/lib/Format/UnwrappedLineFormatter.cpp#L1459-L1466) |
| `SeparateDefinitionBlocks` inserts empty lines only "between definition blocks, including classes, structs, enums, and functions"; the other inserting options are for access modifiers | the options page |

So `ufbt lint` already fails at two empty lines in a row,
at one after an opening brace, and at one before a lone closing brace;
no option of 18.1.8 asks for the rest.

## Goals / Non-Goals

**Goals:** the rule, and the tree keeping it.

**Non-Goals:** file scope; any line that is not empty.

## Decisions

- **`.clang-format` stays as it is,**
  not `SeparateDefinitionBlocks: Always`:
  it rewrites file scope, outside the rule,
  and parts the file from the SDK's, which `app-build`'s `The sources follow Flipper's format` requires.
- **The rule follows the paragraph ending "`.editorconfig` holds what an editor can enforce.",**
  not the section's end:
  it is a rule of the look, beside the paragraph naming the look's tools.

The text, the owner's wording at the section's width, its first bullet with the exception:

```yaml
  Blank lines split a body into paragraphs, each one step of its work.
  One blank line separates two paragraphs; none stands inside a paragraph,
  right after an opening brace or before a closing one, and never two in a
  row.

  - Declarations are grouped by what they describe; a blank line follows
    each group, unless the statement right after it uses a name the group
    declares: then the two are one paragraph.
  - A compound statement - `if` with its `else`, `for`, `while`, `do`,
    `switch` - is a paragraph of its own: a blank line before and after it
    wherever a statement of its own level stands there.
  - A `return` follows a blank line unless it is the first statement of its
    block.
```

Where the text is silent, the reformat reads it so:

- **A body is a function's and every block's in it;**
  file scope, a struct's members and an initializer keep `.clang-format`'s parts alone,
  not grouped as declarations:
  the text speaks of a body and its statements.
- **A `case` label opens its statements as a brace opens a block:**
  no blank line before or after a label, and the first statement under it is first in its block,
  not a blank line between a label and the `return` it labels:
  a label is the switch's seam as a brace is a block's, and none stands by one at `8f878fb`.
- **A declaration group opens a paragraph wherever it stands,**
  a blank line before it unless it opens its block,
  not one glued to the statements before it:
  the owner's call makes every declaration one.
- **The exception yields to the bullets after it:**
  a compound statement or a `return` that uses the group's name still takes its blank line,
  and `UNUSED(x)` is a statement, parted from a group after it.
- **A comment stays on the statement it explains,** the blank line above it,
  not between the two: it says why that statement is written so.
- **The readings stay here, not in `config.yaml`:**
  the owner agreed the wording whole, and the tree shows each one.

The check, which prints each line breaking the rule's shape:

```sh
git ls-files 'src/*.[ch]' 'test/*.[ch]' | xargs awk '
    FNR == 1 { p = "" }
    /^ +(return[ ;]|(if|for|while|switch)\(|do \{)/ && p !~ /^$|[{:\\]$|\*\/$/ ||
    p ~ /^ +}$/ && !/^$|^ *}|^ *case / ||
    p ~ /^$/ && /^ *(}|case )/ || p ~ /^ *case .*:$/ && /^$/ { print FILENAME ":" FNR }
    { p = $0 }'
```

- **The check runs in the tasks, not as a prek hook:**
  it reads line shapes, not C:
  it sees no declaration and no step's end, and would refuse a form it does not know.

The proof that only empty lines changed, the change's test seam:

- `git diff -U0 -- src test | grep -E '^[-+]' | grep -vE '^([-+]|\+\+\+ .*|--- .*)$'` prints nothing,
  not `git diff -w`, which still shows an added empty line;
- `mise run test | grep '^ok '` reads as before the reformat, every suite's names and the total;
- `mise run build`, `mise exec -- ufbt lint` and `mise run clang-tidy` exit 0.

## Risks / Trade-offs

- A site missed among hundreds → the check finds the shapes; declarations and steps are read in the diff.
