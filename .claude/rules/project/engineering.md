# Engineering in this project

These rules add to `.claude/rules/engineering.md`.

The deterministic core - `keymap`, `feedback` and `actions` -
is tested on the host against a fake `transport`;
the platform-specific code is `transport`, `keymap_input`, `screen`, `app` and `main`.

What a frame shows crosses from `screen` to `view` as one `ViewState`,
and `view` draws a frame from it alone.
`screen` keeps one copy of it, behind one setter that takes it whole,
with no `_Atomic` word of its own,
and draws a frame with its mutex held,
so no frame shows a state half set
or reads what the state before it named.

Blank lines split a body into paragraphs, each one step of its work.
One blank line separates two paragraphs;
none stands inside a paragraph,
right after an opening brace or before a closing one,
and never two in a row.

- Declarations are grouped by what they describe;
  a blank line follows each group,
  unless the statement right after it uses a name the group declares:
  then the two are one paragraph.
- A compound statement - `if` with its `else`, `for`, `while`, `do`, `switch` -
  is a paragraph of its own:
  a blank line before and after it
  wherever a statement of its own level stands there.
- A `return` follows a blank line unless it is the first statement of its block.

A struct's fields are grouped as declarations are, by what they describe,
with one blank line between two groups;
fields that together make one value - a point, a cell, a notice - are one group.
An instance's `alloc` sets its fields in the order they stand;
where its statements must come in another order, the fields follow it.

A loop over an enum runs from `0` to its `…MAX`,
the indexes of every table the enum sizes:
C numbers enumerators from 0 unless one is given a value,
and a loop from the first one by name skips, with no warning, one written before it.

A list no enum indexes takes its length from its rows
and counts them with `sizeof`,
never with a number written by hand, which a row added or dropped leaves wrong.

A source file keeps one order:
its includes, its `#define`s, its types - the instance's `struct` first -
its constants, its tables, its static functions,
and last its public functions, in the order its own header declares them,
then the interface it fulfills.
A table is an array.
An object naming a function stands right after the last one it names,
and a constant naming a table stands among the tables.

The site shows the screenshots through links into `asset/screenshot/`,
`docs/assets/screenshot/<name>` reading `../../../asset/screenshot/<name>`,
never through copies of them.
