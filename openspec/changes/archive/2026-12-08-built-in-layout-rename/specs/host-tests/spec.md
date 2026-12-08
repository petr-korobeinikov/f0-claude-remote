## MODIFIED Requirements

### Requirement: The built-in layout's name is the core's
The name `status-row` gives the built-in layout SHALL be that layout's data in `src/core/`,
pinned by its suite and spelled nowhere else under `src/`.

#### Scenario: The built-in name
- **WHEN** the built-in layout's suite reads the layout's name
- **THEN** it reads `Built-in`

#### Scenario: Spelled once
- **WHEN** `git grep -n -e '"Built-in"' -e '"Default"' -- src` runs
- **THEN** it prints one line, of `src/core/layout_builtin.c`, and it holds `"Built-in"`
