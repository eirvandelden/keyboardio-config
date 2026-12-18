# Delivery account: ctrl-s-key-sends-f13

## Behaviour delivered

On the Model 100 QMK keymap, the left inner bottom key (QMK matrix `[2,1]`, Kaleidoscope r2c6) is a plain F13 key (`KC_F13`), replacing Ctrl+S. It sends F13 on press and release, on every layer, with no tap/hold decision of its own. Ctrl+S comes from home-row Ctrl: hold `a`, tap `s`. `docs/qmk-migration.md` and `GLOSSARY.md` name the plain F13 key. A host test asserts that `tap_hold_process_record()` passes `KC_F13` through.

Stacked on PR #18 (`semicolon-space-key`); the pull request targets that branch.

## Evidence

- Keyboard check, pass: Etienne flashed the `0337e8a` build and ran five key-tester steps. The key alone gives F13 down then up, with no Ctrl or `s`. Held with a Space tap, F13 stays held. `e` then the key at once gives `e` then F13, with no delay. Each palm key held with the key gives F13. Hold `a` and tap `s` gives Ctrl+S.
- Docs grep, pass: `git grep -n -E 'LCTL\(DV_S\)|Ctrl\+S' -- docs ':!docs/changes'` lists only the combos line, which says Ctrl+S has no dedicated key.

## Check results

- `bin/tap-hold-test`: 35 tests passed.
- `qmk compile -kb keyboardio/model100 -km eirvandelden`: exit 0, built from the worktree's `keymap.c`.
- `clang-format --dry-run --Werror` on `keymap.c` and `test/tap_hold/test_tap_hold.cpp`: exit 0.
- markdownlint with Etienne's config on `docs/qmk-migration.md` and `GLOSSARY.md`: exit 0.

## Review outcome

- Plan critique, round 1 (claude): 8 findings, all fixed before acceptance. The muscle-memory risk was corrected, and Etienne accepted the corrected risk.
- Code review, round 1 (claude), against `origin/semicolon-space-key` at `0337e8a`: no findings.

## Limitations

- No dedicated Ctrl+S key. A habitual save press sends F13. Once herdr-app binds F13, the next key runs its binding, such as `x` for pane.close.
- While an opposite-hand tap-hold key is undecided, QMK holds the F13 press back. Releasing the F13 key first gives Cmd+F13, for example with right `t`. This case was not tried on the keyboard.
- One person, one session. The herdr-app F13 bindings come in the dotfiles change (PR #18 phase 3) and are not tested here.
