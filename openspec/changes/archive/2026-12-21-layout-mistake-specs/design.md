# Design

## Context

The code already does what the spec says; see `proposal.md` for why it is written.
The plan rests on the code at `820f35c`
and on what earlier changes saw on the device, kept in their archived tasks.

## Goals / Non-Goals

**Goals:** every scenario closed by a host test, a line of code or a check seen on the device.

**Non-Goals:** new behavior, new tests, and what other specs hold:

| Rule | Spec |
| --- | --- |
| What a mistake is, and whether it costs the file or a block | `layout-composing`, `action-assigning` |
| Which files are read, their order, and which one opens | `layout-choosing` |
| The layout's name in the notice's status row | `layout-switching` |
| The mark of the link there | `computer-connecting` |
| The end of a wait under the notice | `link-awaiting` |
| A press made before the link changed or before the notice ended | `button-pressing` |
| A hold of Back | `app-exiting` |

## Decisions

- **`Layout not loaded` and `Block not loaded` stand in the spec**, over "says which": they tell the user what the mistake cost.
- **An empty value has no scenario of its own**, over one: it is told of as any wrong value is.
- **No new device walk**, over repeating the checks: the walks below drew the notice with each kind of mistake.

### Terms

It goes into `docs/domain.md`, under Assignments:

| Term | After | Definition |
| --- | --- | --- |
| Mistake | Loaded | A departure of a layout file from its form. |

### What closes each scenario

No rule moves: which mistake is told, at which line and of which file, is the core's, in `src/core/layout_reader.c` and `layout_choice.c`.
The line is counted in platform-specific code, `src/platform/layout_source_file.c`, since only the firmware's calls read the card;
the seam is `LayoutSource`, which the host tests fake.

Tests marked `r` are in `test/layout_reader_test.c`, `c` in `test/layout_choice_test.c`, `n` in `test/layout_notice_test.c`, `k` in `test/keymap_test.c`.
The walks on the device, each with its task:
`launch` is [layout-error-at-launch](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-07-layout-error-at-launch/tasks.md),
`reason` [layout-error-reason](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-08-layout-error-reason/tasks.md),
`block` [layout-block-notice](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-08-layout-block-notice/tasks.md),
`several` [several-layouts](https://github.com/petr-korobeinikov/f0-claude-remote/blob/e8c5645f0b786e29987d6fcad5a293f8b7dc0609/openspec/changes/archive/2026-12-08-several-layouts/tasks.md).

| Scenario | Closed by |
| --- | --- |
| `A file or a block not loaded` | c `test_a_rejected_file_named`, `test_a_block_named`; k `test_fresh_keymap_with_a_notice_opens_on_it`; `app.c:225-226`; `view_notice.c:90-93`; launch 3.1, block 3.1 |
| `Several files with mistakes` | c `test_a_rejected_file_named`, `test_a_block_named`, `test_the_first_mistake_by_name`; `layout_choice.c:54-71` |
| `No notice` | c `test_none_named`, `test_the_kept_file_gone`; n, both tests; `layout_choice.c:91-113` hands a move's mistakes to nobody; several 5.1 |
| `A block's mistake before the file's` | r `test_a_rejection_after_it` |
| `Several in blocks` | r `test_the_first_block` |
| `The line` | r `test_another_version`, `test_a_name_not_taken`, `test_a_field_out_of_place`, `test_a_pair_named_again`, `test_no_gesture`, `test_an_action_left_out`; `layout_source_file.c:56-92`; reason 4.1 |
| `No line` | r `test_too_large`, `test_not_a_layout_file`, `test_another_version`, `test_a_name_not_taken`, `test_no_gesture`, `test_an_action_left_out`; `layout_source_file.c:31-42`, `:101-103`; `view_notice.c:70-74` |
| `What it is` | r `test_the_first_mistake`, `test_an_unknown_button`, `test_a_tap_that_reads_voice`, `test_a_key_not_allowed`, `test_a_label_not_allowed` and those of `The line` and `No line`; `view_notice.c:29-62`; `layout_vocabulary.c:147-156`; reason 4.1, block 3.1 |
| `A long file name` | `view_notice.c:69-86`; launch 3.1, reason 4.1 |
| `Gone on` | k `test_tap_ok_ends_the_notice`; `view_notice.c:98-100`; launch 3.1 |
| `Every other gesture` | k `test_notice_acts_only_on_held_back` |
| `The link changes under it` | k `test_link_moves_the_mode_under_the_notice` |

## Risks / Trade-offs

- [A file that does not open was never seen on the device] → it takes the path of a file with no field, cited above.
