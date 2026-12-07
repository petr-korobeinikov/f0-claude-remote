# Spec Delta

## ADDED Requirements

### Requirement: A layout carries its file's name
The layout of the buttons the core answers for a file SHALL carry the file's `Name`, byte for byte,
and nothing but the file's size SHALL cap its length.

#### Scenario: The name kept
- **WHEN** the core reads a file whose `Name` is `My layout`, and then, with the same reader, one whose `Name` is ` ~`
- **THEN** each layout it answers carries its own file's name

#### Scenario: The longest name
- **WHEN** a file of 4096 bytes holds its three opening fields alone, the `Name` 4047 characters,
  as many as the file has room for
- **THEN** its layout carries all 4047
