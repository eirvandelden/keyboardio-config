# Delivery account: Make hard-to-reach symbols easy to reach (#16)

Coordinator: Claude (terminal t1z5). Delivery: autonomous, no Codex. Plan accepted by Etienne on 2026-12-18 after a closed critique (10 findings, all fixed).

## Behaviour delivered

- Holding the left palm key gives the symbol layer (`SYMBOLS`, was `NUMBERS`):
  - Top letter row: digits `1`–`0` with the same mod-taps as before (Ctrl, Alt, Cmd, Shift); left outer key `}`.
  - Home row: `% | ~ + & ( ! | ? ) = / * | ^`.
  - Bottom row: `` ] | ` [ { | # | @ \ } ] $ ``.
- The right palm layer no longer types `` ` `` `=` `/` `_` `|` `]` `)` `}`. Those keys show the base key, so `'`, `c` and `r` keep Ctrl, Cmd and Alt on hold.
- The base outer keys `{` `(` `[` (left) and `=` `\` (right) send nothing. `-` stays.
- The keymap-parity tool, its library, its tests and `test/test_helper.rb` are removed.
- `keymap.c` has a comment that explains the `LAYOUT` order and draws the symbol grid.
- `docs/qmk-migration.md` describes the symbol layer; `GLOSSARY.md` holds the terms Symbol layer, Outer key and Cleared key.
- Follow-up issue #19 holds the ideas for the five empty base outer keys.

## Evidence

- Grid check (`qmk c2json --no-cpp`, read per layer and `LAYOUT` position): layers 0, 1 and 2 match every Proof line of the plan. No `DV_MINS` or `DV_UNDS` on layer 1. The mod-tap `comm` check against the shifted `DV_*` names prints nothing.
- Parity-removed check: the parity files are gone, and a search outside `docs/changes/` finds no `keymap-parity` or `keymap_parity`.

## Check results (at a4e7da3)

- `bin/tap-hold-test`: 11 of 11 pass.
- `qmk compile -kb keyboardio/model100 -km eirvandelden`: exit 0, no warnings.
- `clang-format --dry-run --Werror keymap.c`: pass.
- `lefthook run pre-commit --all-files`: pass.
- No Brakeman or Bundler Audit: the repository has no Gemfile.

## Review outcome

- Round 1 (Claude reviewer, 41f1de6): no bugs, no security findings, one Nit on the wording of the symbol layer paragraph in `docs/qmk-migration.md`. Fixed in "Name each cleared navigation key once in the symbol layer docs".
- Round 2 (Claude reviewer, a4e7da3): no findings.

## Limitations

- Not tested on the keyboard: agents cannot flash. Etienne flashes (`qmk flash -kb keyboardio/model100 -km eirvandelden`) and types each symbol row before he approves the merge.
- Fast digit rolls (a top-row digit mod-tap, then an opposite-hand symbol) can settle as a modifier chord through Permissive Hold. This happens today too; Etienne accepted the risk.
- No automated keymap check remains after the parity tool is removed.
- Departure from the plan: steps 4 and 5 (navigation and base clears) landed as one commit, not two.
