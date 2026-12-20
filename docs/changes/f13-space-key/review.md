# Review: f13-space-key

## Round 1 — 2026-12-20T13:29:04Z — 29106f6

No REVIEW.md or REVIEW.local.md in the repository: the default passes ran (Bugs, Security, Compliance, Design). `bin/tap-hold-test`: 53 tests pass. `clang-format --dry-run --Werror` on the touched C and C++ files: clean. `cpplint` is not installed on this machine, so it did not run. The firmware compile (Proof: `qmk compile`) was not rerun by the reviewer.

Compliance: one press → `F13SpaceKeySendsF13ThenSpaceOnPress`; held a second → `F13SpaceKeyHeldDoesNotRepeat`; two presses → `F13SpaceKeyEachPressSendsOnce`; palm key held → `F13SpaceKeyWorksOnUpperLayer`; `-` held → `F13SpaceKeyWhileF13HeldReleasesF13`; Cmd held → `F13SpaceKeyWithHeldCmdSendsCmd`; `(` unchanged → existing `F13KeyTapTypesLeftParen`, `F13KeyHeldAloneSendsF13`; unit `MacrosProcessRecordClaimsOnlyF13Space` present; Flow Tap assertions added to `IsFlowTapKeyAcceptsF13KeysDigitsAndLetters` and `GetFlowTapTermGivesShiftItsOwnWindow`; `grep -i "plain F13"` on the glossary and the guide prints nothing. No existing test was weakened, skipped or deleted. Security: nothing found.

- [ ] Nit: The guide still says `bin/tap-hold-test` stages only `tap_hold.c`, `tap_hold.h` and `config.h`; it now also stages `macros.c` and `macros.h`, and runs the macro tests — `docs/qmk-migration.md:263` → fixed (docs: name the macro files the host test runner stages)
- [ ] Nit: The test helper `tap_scan` presses or releases a key and never taps it; the name suggests a tap, next to the glossary's **Tap-hold key** — `test/tap_hold/test_macros.cpp:27` → fixed (Rename the macro test helper and use EXPECT_EMPTY_REPORT)
- [ ] Nit: `using testing::_;` is unused in this file — `test/tap_hold/test_macros.cpp:13` → dismissed: it is used; EXPECT_NO_REPORT expands to a bare `_`, and removing the line breaks the build. A comment now says so.
- [ ] Nit: `EXPECT_REPORT(driver, ())` for the empty report, where the rest of the file uses `EXPECT_EMPTY_REPORT(driver)` — `test/tap_hold/test_macros.cpp:153` → fixed (Rename the macro test helper and use EXPECT_EMPTY_REPORT)

## Round 2 — 2026-12-20T13:32:19Z — b8eb57b

No REVIEW.md or REVIEW.local.md in the repository: the default passes ran (Bugs, Security, Compliance, Design) on the full diff against `origin/main`, and on the two fix commits since round 1. `bin/tap-hold-test`: 53 tests pass. `clang-format --dry-run --Werror` on the touched C and C++ files: clean. `cpplint` is not installed on this machine, so it did not run. The firmware compile (Proof: `qmk compile`) was not rerun by the reviewer.

Round 1 holds: the guide names `macros.c` and `macros.h` among the staged files (`docs/qmk-migration.md:263`); the helper is `press_or_release`; the empty report uses `EXPECT_EMPTY_REPORT`; `using testing::_;` carries its comment. Bugs: `tap_hold_process_record()` returns true for every key without a tap character, so stopping `F13_SPC` before it skips nothing; `tap_hold_track_event()` still sees the key in `pre_process_record_user()`. Compliance: every Proof line still maps to a passing test, and `grep -i "plain F13"` on the glossary and the guide prints nothing. Security: nothing found. Design: nothing found.

No findings.
