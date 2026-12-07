# Spec Delta

## ADDED Requirements

### Requirement: A folder among the layout files is passed over
The application SHALL neither read nor name a folder inside `layout/`,
whatever its name and whatever it holds.

#### Scenario: A folder among the files
- **WHEN** `layout/` holds `layout-notice`'s `read.txt` and a folder `05-old`, which holds `On the card`'s `05-broken`,
  and the application is launched
- **THEN** with no tap a frame equals `D_Main` with `Read` in the name's place
