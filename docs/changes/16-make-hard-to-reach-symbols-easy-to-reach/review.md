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
