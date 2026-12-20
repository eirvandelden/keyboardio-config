# Delivery account: f13-space-key

## Behaviour delivered

- One press of the left inner bottom key (QMK matrix `[2,1]`, Kaleidoscope r2c6) sends F13 down, Space down, Space up, F13 up, all on press. Release sends nothing, so holding the key never repeats. It works on every layer.
- The key is `F13_SPC` (`QK_MACRO_0`), sent with `SEND_STRING` from `macros_process_record()` in `macros.c`. `keymap.c` and the test keymap both chain it before `tap_hold_process_record()`.
- `(` (`LPRN_F13`) and `-` (`MINS_F13`) keep their F13 hold.
- Accepted side effects, pinned by tests: pressing the key while `-` or `(` holds F13 releases that F13 (the host sees a short F13 up and down first); a held modifier goes with the chord (Cmd+F13+Space).
- `GLOSSARY.md`: **Plain F13 key** is now **F13+Space key**. `docs/qmk-migration.md` describes the key and the staged macro files.

## Evidence

- `bin/tap-hold-test`: 53 tests pass, 7 of them new in `test/tap_hold/test_macros.cpp`.
- `clang-format --dry-run --Werror` on the touched C and C++ files: clean.
- `qmk compile -kb keyboardio/model100 -km eirvandelden` from the worktree: exit 0, 38570-byte `.bin`; the QMK obj folder was deleted afterwards.
- `grep -n -i "plain F13" GLOSSARY.md docs/qmk-migration.md`: no output.

## Checks not run

- `cpplint`: not installed, and the keymap has no cpplint config. Etienne chose `clang-format` as the linter for this change.
- Keyboard check: not done before the merge. Etienne flashes from `main` after `/finish` and presses the key in a key tester. If the Space is missed, add `SS_DELAY(n)` after `SS_DOWN(X_F13)`.

## Review outcome

- Plan critique (fresh Claude): 11 findings, all fixed before acceptance.
- Code review round 1: 4 nits; 3 fixed (`95fc34d`, `b8eb57b`), 1 dismissed (`using testing::_` is needed by `EXPECT_NO_REPORT`).
- Code review round 2: no findings.
