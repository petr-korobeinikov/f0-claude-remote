# template-updates Specification

## Purpose
Keeps the project on its template, copier-f0,
so each release of the template reaches it through `copier update` with the app's own files kept.

## Requirements

### Requirement: The project records its template
`.copier-answers.yml`, written by Copier alone, SHALL name the template `gh:petr-korobeinikov/copier-f0`,
the release the project was last brought to, and the answers that render the project.

#### Scenario: Answers
- **WHEN** the file is read
- **THEN** `_src_path` is `gh:petr-korobeinikov/copier-f0` and `_commit` a release tag of it;
  `app_name`, `app_id`, `app_category`, `app_description`, `app_author` and `app_weburl`
  equal `application.fam`'s `name`, `appid`, `fap_category`, `fap_description`, `fap_author` and `fap_weburl`;
  `docs_url` is `https://petr-korobeinikov.github.io/f0-claude-remote/`, `copyright_year` `'2026'` and `license` `GPL-3.0-only`

### Requirement: An update keeps the project as it is
`copier update` to the release `.copier-answers.yml` records SHALL change no file,
and an update to a later release SHALL leave the app's icon as it was.

#### Scenario: No drift
- **WHEN** `copier update --skip-answered --vcs-ref :current:` runs on a clean checkout, as copier-f0's README runs an update
- **THEN** it prints `Keeping template version` with that release, and `git status --short` prints nothing

#### Scenario: The app's icon
- **WHEN** `copier update` brings the project to a later release
- **THEN** `asset/icon/f0_claude_remote.png` is byte for byte what it was

### Requirement: An update's conflict cannot be committed
A file an update leaves with git's conflict markers SHALL fail the pre-commit hooks,
which name each marker's line, so no commit takes it.

#### Scenario: Markers
- **WHEN** `git add -A` and `git commit` follow an update that left `<<<<<<< before updating`, `=======` and `>>>>>>> after updating` in a file
- **THEN** `check-merge-conflict` fails, naming the file at each of the three lines, and no commit is made
