## MODIFIED Requirements

### Requirement: Architecture shows the layers and a press's path
`docs/internals/architecture.md` SHALL give the three layers and the rule that includes point down,
each source file's one task,
and the files a press passes through, with the queues between threads.

#### Scenario: Files
- **WHEN** the page is read beside `git ls-files src`
- **THEN** it names every file there once, with its task in one sentence

#### Scenario: Path
- **WHEN** the press's path is read
- **THEN** it names the files a press passes through in the order it takes them, from the screen to the transport of the link in use,
  each as `git ls-files src` lists it, and names the input and link queues
