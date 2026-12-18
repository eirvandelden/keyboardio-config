# Review: Make hard-to-reach symbols easy to reach

## Round 1 — 2026-12-18T08:19Z — 41f1de6

No REVIEW.md or REVIEW.local.md in the repository: the reviewer's default passes apply.

Checks run (worktree root, `QMK_USERSPACE="$PWD"`, ARM compiler on `PATH`): `qmk compile` exits 0 with no warning; the grid check (`qmk c2json --no-cpp`) lists layers 0, 1 and 2 exactly as the Proof lines say; the mod-tap `comm` check prints nothing; `bin/tap-hold-test` passes 11 of 11; `clang-format --dry-run --Werror` exits 0; the parity files are gone and `grep -rnE 'keymap[-_]parity'` outside `docs/changes/` prints nothing. The `keymap.c` drawing matches the `SYMBOLS` grid. The `LAYOUT` comment matches `keyboard.json` (row 1 inner keys at y 0.6, thumb keys alternate left and right, palm keys last).

Compliance (criterion → proof):

- Left palm home row `~ + & ( ! | ? ) = / *` → grid check, layer 1 home row: matches.
- Left palm row 3 `` ` [ { | # | @ \ } ] $ `` → grid check, layer 1 row 3: matches.
- Left palm outer home `%` and `^` → grid check: `DV_PERC`, `DV_CIRC`.
- Outer `}` row 1 and `]` row 3 kept → grid check: `DV_RCBR`, `DV_RBRC`.
- Left palm + `.` types `3`, Cmd on hold → grid check: `LGUI_T(DV_3)` unchanged; on-keyboard check is Etienne's (delivery limitation).
- Right palm + `c` / `r` type `c` / `r` with Cmd / Alt → grid check: layer 2 row 1 all `KC_TRNS`.
- Base left outer home types nothing → grid check: five `KC_NO` outer keys.
- Base right outer home types `-` → grid check: `DV_MINS`.
- `bin/keymap-parity` gone, host tests pass → file checks and `bin/tap-hold-test`.
- Keymap builds → `qmk compile` exits 0.

The parity tests are deleted together with the code they tested, as the accepted plan decides; no remaining test is weakened or skipped.

Bugs: none found. Security: none found (no secrets, no new executables, one script removed). Design: no public methods in the diff; the glossary's avoided term "numbers layer" appears in no name, comment or test.

- [ ] Nit: The symbol layer paragraph names the cleared navigation keys twice and one key by two symbols: `_` and `|` sat on the outer keys it already names, and "the `` ` `` key" is the same key as "the `'` key" later in the sentence. Name the outer keys, then the three row 1 keys by what they type now (`'`, `c`, `r`). — `docs/qmk-migration.md:155` → fixed (Name each cleared navigation key once in the symbol layer docs)

## Round 2 — 2026-12-18T08:21Z — a4e7da3

No REVIEW.md or REVIEW.local.md in the repository: the reviewer's default passes apply. Compared against `origin/main` after `git fetch origin`; no uncommitted changes besides this file.

Round 1's nit holds: `docs/qmk-migration.md:155` names the outer keys once and the three row 1 keys by the symbols they typed (`` ` `` `=` `/`) and what they type now (`'` `c` `r`), in matching order with Ctrl, Cmd and Alt.

Checks run again on a4e7da3 (worktree root, `QMK_USERSPACE="$PWD"`, ARM compiler on `PATH`): `qmk compile` exits 0 with no warning; the grid check lists layers 0, 1 and 2 exactly as the Proof lines say; the mod-tap `comm` check prints nothing; `bin/tap-hold-test` passes 11 of 11; `clang-format --dry-run --Werror` exits 0; the parity files are gone and `grep -rnE 'keymap[-_]parity|NUMBERS'` outside `docs/changes/` prints nothing. The compile leaves the tracked tree clean.

Bugs: none found. Security: none found. Compliance: every acceptance criterion maps to a passing check, as in round 1; the on-keyboard check stays Etienne's (delivery limitation). Design: the `keymap.c` drawing matches the `SYMBOLS` grid; the docs and glossary use "symbol layer" throughout.

No findings.

## Round 3 — 2026-12-18T16:12Z — 38d52fb

No REVIEW.md or REVIEW.local.md in the repository: the reviewer's default passes apply. Compared against `origin/main` after `git fetch origin`; PR #18 is merged into `origin/main`, so `main` is the right base and PR #20 already targets it. No uncommitted changes besides this file. This round reviews the second delivery (the plan that stacks on #18); rounds 1 and 2 reviewed the first.

Checks run (worktree root, `QMK_USERSPACE="$PWD"`, ARM compiler on `PATH`): `bin/tap-hold-test` passes 45 of 45; `qmk compile` exits 0 with no warning; the grid check lists layers 0, 1 and 2 exactly as the Proof lines say; the mod-tap `comm` check and the raw mod-tap check print nothing; `clang-format --dry-run --Werror` on `keymap.c`, `tap_hold.c` and `tap_hold.h` exits 0; `lefthook run pre-commit --all-files` passes; the diff against `origin/main` touches no `bin/`, `lib/`, parity or Chrysalis file; no `NUMBERS`, "numbers layer" or old test name remains outside `docs/changes/`. The `keymap.c` drawing matches the `SYMBOLS` grid.

A probe test in a scratch copy (not committed) held `LPRN_SFT` alone for 1000 ms and released it: it typed nothing.

Bugs: none found in the code; `tap_character()` and `tap_hold_process_record()` match the plan's Signatures. Security: none found (no secrets, no new executables, no dependency change). Design: names, the one `switch` and the comments follow Design A; the drawing and the grid agree.

Compliance (criterion → proof): every criterion maps to a passing check except the one in the Important finding. "PR #20 targets `semicolon-space-key`" is overtaken by #18's merge: the base is `main`, and the diff holds no parity or Chrysalis change. Issue #19 still says five keys; its update is plan step 10 and waits for Etienne's approval. `deliver.md` still holds the first delivery's account; the plan has `deliver` replace it.

- [ ] Important: The criterion "Holding left palm + `u` for a second, then letting go, types one `(` and nothing more" does not hold. The plan states the first symbol after the palm press never flow-taps, and `config.h` has no `RETRO_TAPPING`, so `LPRN_SFT` held alone past `TAPPING_TERM` becomes Shift and types nothing (probe above). Its proof tests cover other cases: `FlowTappedSymbolKeySendsOneCharacterWhileHeld` (flow-tapped after `l`) and `SymbolKeyTapThenHoldDoesNotRepeat` (quick tap, then hold). Etienne decides: reword the criterion to the no-repeat cases the tests prove, or ask for a `(` on an isolated hold (Retro Tapping, a `config.h` change the plan puts out of scope). — `docs/changes/16-make-hard-to-reach-symbols-easy-to-reach/plan.md:101` → fixed (docs: reword the no-repeat criterion of 16-make-hard-to-reach-symbols-easy-to-reach)
- [ ] Nit: `SymbolKeysTapTheirSymbols` taps seven keys, not the eight the plan's unit test list names: `LPRN_SFT` is missing. Add it, with `KC_9` and Shift. — `test/tap_hold/test_tap_hold.cpp:771` → fixed (Tap the LPRN_SFT symbol key in SymbolKeysTapTheirSymbols)
- [ ] Nit: `SymbolExpressionFastTypesSymbols` checks the keycodes and the non-Shift mods only. A Shift that lands on `1` or `2` (typing `!` or `@`), or a missing Shift on `*`, still passes. Assert `typed_mods` too. — `test/tap_hold/test_tap_hold.cpp:915` → fixed (Check every modifier of the fast symbol expression)
- [ ] Nit: In the `SYMBOLS` `LAYOUT`, rows 1–3 use 18-character columns, while row 0 and the thumb row use 14. The columns no longer line up inside one layer. Use one width for all five rows. — `keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c:35` → fixed (Align the SYMBOLS layer columns with the other layers)
- [ ] Nit: The symbol layer paragraph says "`'`, `c` and `r` type letters"; `'` is not a letter. Say "type `'`, `c` and `r`". — `docs/qmk-migration.md:151` → fixed (Say what the cleared right palm keys type in the QMK guide)

## Round 4 — 2026-12-18T19:42Z — 795ca81

No REVIEW.md or REVIEW.local.md in the repository: the reviewer's default passes apply. Compared against `origin/main` after `git fetch origin`. No uncommitted changes besides this file. The local branch is rebased onto `main` and has diverged from `origin/16-make-hard-to-reach-symbols-easy-to-reach`, which still holds the first delivery (`27c6e4b`); PR #20 is open, not a draft, and targets `main`.

Round 3's findings hold:

- The Important finding: plan.md line 101 now promises only the no-repeat cases, and says a lone hold of palm + `u` types nothing. Decisions line 133 records Etienne's pick. `SymbolKeyHeldAloneTypesNothing` pins it: no character, Shift only, no key left down.
- `SymbolKeysTapTheirSymbols` taps all eight keys, `LPRN_SFT` included, and checks Shift on the six shifted ones only.
- `SymbolExpressionFastTypesSymbols` asserts `typed_mods` for all five keys.
- The `SYMBOLS` `LAYOUT` uses 15-character columns on all five rows, as `BASE` and `NAVIGATION` do.
- `docs/qmk-migration.md` says the cleared keys type `'`, `c` and `r`.

Checks run on 795ca81 (worktree root, `QMK_USERSPACE="$PWD"`, ARM compiler on `PATH`): `bin/tap-hold-test` passes 46 of 46; `qmk compile` exits 0 with no warning; the grid check lists layers 0, 1 and 2 exactly as the Proof lines say; the mod-tap `comm` check and the raw mod-tap check print nothing; `clang-format --dry-run --Werror` on `keymap.c`, `tap_hold.c` and `tap_hold.h` exits 0; `lefthook run pre-commit --all-files` passes; the diff against `origin/main` touches no `bin/`, `lib/`, parity or Chrysalis file; `NUMBERS`, "numbers layer" and the old test name appear outside `docs/changes/` only as the glossary's "Avoid" note. The `keymap.c` drawing matches the `SYMBOLS` grid.

Bugs: none found. `tap_character()` returns `KC_NO` for `EQL_CMD` and `SLSH_ALT`, so QMK taps and holds them; the six shifted symbol keys send one character on a tap and leave the hold to QMK. Security: none found (no secrets, no new executables, no dependency change). Compliance: every acceptance criterion maps to a passing check. The criterion "PR #20 targets `semicolon-space-key`" is overtaken by #18's merge, as round 3 noted. The on-keyboard check stays Etienne's (delivery limitation). Issue #19's update waits for Etienne's approval. `deliver.md` still holds the first delivery's account, which `deliver` replaces. Design: names, the one `switch`, the comments and the glossary follow Design A.

No findings.
