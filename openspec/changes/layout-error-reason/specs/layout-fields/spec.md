# Spec Delta

## ADDED Requirements

### Requirement: A field's line counts every line before it
The application SHALL answer the core a field's line as its number in the file, from 1,
every line before it counted, a comment, an empty line and a line with no colon among them,
whether LF or CRLF ends each.

#### Scenario: Lines counted
- **WHEN** the folder's only file is `Comments and line ends`' file, with the `action` of Up's tap named `acton`
- **THEN** the notice reads `10-first, line 9:` over `unexpected field`
