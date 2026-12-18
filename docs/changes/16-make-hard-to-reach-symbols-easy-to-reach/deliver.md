# Delivery account: Make hard-to-reach symbols easy to reach (#16), second delivery

Coordinator: Claude (terminal t28h). Delivery: autonomous, no Codex. This change request rebuilds PR #20 on top of PR #18 (home-row mods). Plan accepted by Etienne on 2026-12-18 after a closed critique (Round 2: 11 findings, all fixed). The first delivery's account is in git history (`b39b7d7`).

## Behaviour delivered

- Holding the left palm key gives the symbol layer (`SYMBOLS`, was `NUMBERS`):
  - Top letter row: plain digits `1`–`0`, no mods; left outer key `}`.
  - Home row: `% | ~ + & ( ! | ? ) = / * | ^`.
  - Bottom row: `` ] | ` [ { | # | @ \ } ] $ ``.
- The eight home-row symbols are symbol keys (`TILD_CTL` … `ASTR_CTL` in `tap_hold.h`). On hold they give the base layer's mod under the same finger: Ctrl, Alt, Cmd, Shift on `a o e u`; Shift, Cmd, Alt, Ctrl on `h t n s`.
- A tap of `~ + & ( ) *` sends the symbol once through `tap_character()` and never repeats. `=` and `/` auto-repeat, as the base Cmd and Alt letters do. A symbol key held alone acts as its mod and types nothing.
- The right palm layer types no symbols: its top letter row and outer keys show the base keys, so they type `'`, `c`, `r`, and the outer home keys act as the F13 keys.
- The base outer keys `{` `[` (left) and `=` `\` (right) send nothing. The two F13 keys from #18 stay.
- `keymap.c` explains the `LAYOUT` order and draws the symbol grid. `docs/qmk-migration.md` describes the symbol layer. `GLOSSARY.md` holds Symbol key and Symbol layer and the rewritten Home-row mod.

## Evidence

- Grid check (`qmk c2json --no-cpp`, read per layer and `LAYOUT` position): layers 0, 1 and 2 match every Proof line of the plan. No `DV_MINS` or `DV_UNDS` on layer 1.
- The mod-tap `comm` check (no symbol key stores a shifted `DV_*` name) and the raw mod-tap check (no raw mod-tap in `keymap.c` shares a symbol key's keycode) print nothing.
- The diff against `origin/main` touches no parity, `bin/`, `lib/` or Chrysalis file.

## Check results (at 795ca81)

- `bin/tap-hold-test`: 46 of 46 pass.
- `qmk compile -kb keyboardio/model100 -km eirvandelden`: exit 0, no warnings.
- `clang-format --dry-run --Werror` on `keymap.c`, `tap_hold.c`, `tap_hold.h` and the host tests: pass.
- `lefthook run pre-commit --all-files`: pass.
- No Brakeman or Bundler Audit: the repository has no Gemfile.

## Review outcome

- Rounds 1 and 2 reviewed the first delivery.
- Round 3 (Claude reviewer, 38d52fb): one Important, four Nits. Important: the criterion "holding palm + `u` for a second types one `(`" did not hold, because a lone hold acts as Shift. Etienne chose to reword the criterion over adding Retro Tapping; the plan is reworded and `SymbolKeyHeldAloneTypesNothing` pins the behaviour. The Nits (a missing key in a test, a missing Shift check, column width in `keymap.c`, one docs phrase) are fixed.
- Round 4 (Claude reviewer, 795ca81): no findings.

## Departures from the plan

- PR #18 merged before the rebase, so the branch is rebased onto `origin/main`, not `semicolon-space-key`, and PR #20 keeps `main` as its base. The plan's Risks section foresaw this.
- The no-repeat acceptance criterion is reworded (review round 3, Etienne's decision).

## Limitations

- Not tested on the keyboard: agents cannot flash. Etienne flashes (`qmk flash -kb keyboardio/model100 -km eirvandelden`) and types each symbol row before he approves the merge.
- Overlapping symbol rolls after a pause can settle as a mod through Permissive Hold, as the base home-row mods do. Accepted in the plan.
- `~ + = /` never flow-tap, and the first symbol after the palm press never flow-taps. Accepted in the plan.
- Issue #19 still names five emptied base outer keys; its new text waits for Etienne's approval of the exact wording.
