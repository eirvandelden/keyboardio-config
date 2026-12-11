# Review: semicolon-space-key

## Round 1 — 2026-12-11T08:37:52Z — bf050b5

Checks run: `bin/tap-hold-test` 35/35 green; Ruby typing-profile tests 7/7 green in the worktree; clang-format, rubocop and markdownlint (hook config) clean. A clean `git archive HEAD` export of `lib` and `test/typing_profile` gives 3 errors in the Ruby tests (first finding).

Compliance: every test named in `## Proof` exists. Acceptance criteria → proof: typing-profile report and suggestions → `test_report_lists_gaps_overlaps_and_tap_lengths_per_finger`, `test_suggestions_derive_from_the_measured_percentiles`; default build logs nothing → `qmk compile` evidence; left F13 tap `(` / hold + Space → `F13KeyTapTypesLeftParen`, `F13KeyWithOppositeHandKeySendsF13Chord`; right F13 tap `-`, `well-known`, `foo(bar)` → `F13KeyTapTypesMinus`, `WellKnownFastNeverSendsF13`, `FooParenBarFastNeverSendsF13`, `ParenRollAfterPauseNeverSendsF13`; right F13 + `a n` → keyboard check; right F13 + Space `- ` (Space within `TAPPING_TERM`) → `F13KeyWithSameHandKeyTypesMinus`; Ctrl+D and home-row rolls → `HomeRowCtrlChordSendsCtrl`, `TheRollAfterPauseTypesLetters`, `TheAfterSpaceTypesLetters`, `OnRollTypesLetters`, `SameHandHomeRowPairsTypeLetters`, `ShRollWithNestedLeftKeyTypesLetters`, Claude tests; `word?`/`Hello` → `HomeRowShiftAfterShiftWindowShifts`, `ShiftAfterLetterStillShifts`; `10-5` → `DigitsFastNeverTriggerModsOrF13`; palm + `e` gives `3`, NAVIGATION Caps Lock → keyboard check; compile and no parity/Chrysalis file → `qmk compile` evidence, no such file in the tree. Phase 3 criteria are out of scope. No existing test was weakened or skipped: `PlainKeyThenModTapIsNotARoll` follows the new `FLOW_TAP_TERM` and keeps its intent; `ShiftAfterLetterStillShifts` changes as the plan says; the parity tests go with the parity tool, as planned.

Code against the coordinator's facts: Chordal Hold settles the right F13 key as a tap only while it is undecided, so Space after `TAPPING_TERM` gives F13 + Space; the code matches the observed behaviour. No raw typing log is in the branch or its history: the only `tp` lines are two synthetic lines in the Ruby test and the untracked synthetic fixture; `docs/qmk-migration.md` holds summary statistics only.

Design: no N+1 (no database), no Law of Demeter chain beyond struct field reads, and `GLOSSARY.md` lists no `Avoid:` words.

- [ ] Important: The Ruby test fixture `test/typing_profile/fixtures/sample.log` is not committed. The global gitignore (`*.log`) hides it, so the 7/7 Ruby result holds only in this worktree. A clean export of HEAD gives 3 errors (`test_read_parses_down_and_up_events`, `test_report_lists_gaps_overlaps_and_tap_lengths_per_finger`, `test_suggestions_derive_from_the_measured_percentiles`), and two Proof tests depend on it. Commit the fixture (force-add, or rename it to an extension the global ignore does not match) — `test/typing_profile/typing_profile_test.rb:6` → fixed (Commit the typing-profile test fixture)
- [ ] Important: `TypingProfile::FINGERS` mislabels two key groups, against `keyboard.json` in the QMK checkout. Matrix column 1 (left) and column 6 (right), rows 0–2, are the inner index-finger column (`RM_NEXT`, Spotlight, Ctrl+S, the media keys), but the table calls them "palm". `[3,1]` and `[7,6]` are the palm keys (`MO(NUMBERS)`, `MO(NAVIGATION)`), but the table calls them "thumb". So the per-finger report puts palm-key presses into the thumb lines and inner-column presses into "palm" lines. The suggestions use all fingers together and the committed 2026-12-10 profile reports home-row fingers only, so `config.h` is not affected. The comments at lines 17–19 and 30 state the same wrong layout, and the test does not check either group — `lib/typing_profile.rb:21` → fixed (Label the palm keys and the inner index column in the typing profile)
- [ ] Nit: The intro still says "`bin/keymap-parity` finds no difference from `Chrysalis_Keyboardio-Model-100_layout.json` apart from the two accepted exceptions". Both files are removed in this branch, and the plan puts "the parity text in `docs/qmk-migration.md`" in scope for removal — `docs/qmk-migration.md:5` → fixed (Correct the QMK guide on parity and the right F13 key with Space)
- [ ] Nit: "holding the right F13 key and tapping Space … types `- `" overstates the behaviour in the same way as the acceptance criterion. Space gives `- ` only when it comes within `TAPPING_TERM` (250 ms); a longer hold gives F13 + Space. The PR body gets the reworded text; this permanent doc needs the same rewording — `docs/qmk-migration.md:189` → fixed (Correct the QMK guide on parity and the right F13 key with Space)
- [ ] Nit: `measurements` dispatches with `send(:"#{metric}_for", …)`. The playbook (§2) forbids `send` and metaprogramming as a shortcut for an interface. A hash of metric names to lambdas or method objects, or three explicit calls, keeps the dispatch visible — `lib/typing_profile.rb:86` → fixed (Dispatch typing-profile metrics without send)
- [ ] Nit: `overlap_for` copies and reverses the slice `presses[0...index]` for every press, so the report is O(n²) in the number of presses. The plan's `### Complexity` says O(n log n). A few thousand events still run fast, but the code and the plan disagree. A single pass that keeps the presses still down matches the plan — `lib/typing_profile.rb:132` → fixed (Find typing-profile overlaps in one pass)
- [ ] Nit: The public `TypingProfile#events` reader and `TypingProfile#initialize(events)` are not in the plan's `### Signatures`. That section signs only `self.read`, `suggestions` and `report`. Both have inline `#:` signatures. Make `events` private (the tests can check the report instead), or add both to the design — `lib/typing_profile.rb:36` → fixed (Keep TypingProfile's constructor and events private)

## Round 2 — 2026-12-11T08:43:00Z — a76fc78

Checks run: `bin/tap-hold-test` 35/35 green; Ruby typing-profile tests 8/8 green; rubocop, `clang-format --dry-run --Werror` and markdownlint (hook config) clean. `test/typing_profile/fixtures/sample.log` is now tracked (`git ls-files`), so the Ruby tests no longer depend on an untracked file.

Round 1 fixes: each one resolves its finding. `FINGERS` now matches `keyboard.json` in the QMK checkout: matrix column 1 (left) and column 6 (right), rows 0–2, are index; `[3,1]` and `[7,6]` are the palm keys; column 0 (left) and column 7 (right) are thumbs. The new test `test_fingers_put_the_inner_column_under_the_index_finger_and_name_the_palm_keys` checks both groups. The one-pass overlap gives the same report as the old code on 2000 random logs with the same finger table, including same-millisecond events, repeated presses without a release and keys never released. `measurements` dispatches through a hash of method objects, with no `send`. `new` and `events` are private, so the public interface is exactly `self.read`, `suggestions` and `report`, as `### Signatures` signs them. The tests that used `events` now check parsing through `report`; these tests are new on this branch, so no base test is weakened. The two `docs/qmk-migration.md` paragraphs now match the code and the observed right F13 + Space behaviour.

Compliance: unchanged from round 1; every test named in `## Proof` exists, and the per-file list for `lib/typing_profile.rb` is covered plus one new finger test.

Design: no N+1 (no database), no Law of Demeter chain, no unsigned public method, and `GLOSSARY.md` lists no `Avoid:` words.

- [ ] Nit: The order-of-work list still says "Removing the `Model100/` sketch and the Chrysalis files … is #13". This branch already removes the Chrysalis files, so the sentence is now wrong; only the sketch and the Kaleidoscope fork stay for #13 — `docs/qmk-migration.md:357` → fixed (Leave only the sketch and the fork for #13 in the QMK guide)

## Round 3 — 2026-12-11T08:44:39Z — d3f239d

Checks run: `bin/tap-hold-test` 35/35 green; Ruby typing-profile tests 8/8 green; rubocop, `clang-format --dry-run --Werror` and markdownlint (hook config) clean. The branch contains `origin/main`.

Round 2 fix: d3f239d resolves the finding. The order-of-work item now leaves only the `Model100/` sketch and the Kaleidoscope fork for #13 and says the Chrysalis files are already gone. The commit changes only that line.

Compliance: unchanged from round 2; every test named in `## Proof` exists, and no base test is weakened or skipped.

Design: unchanged from round 2; no code changed since a76fc78.

- [ ] Nit: "What I lose by leaving Kaleidoscope" still says the C keymap "matches how this repository already works, since the layout JSON is committed here anyway". This branch removes both Chrysalis layout JSON files, so the reason is now false. The branch already rewrites lines 5, 39, 42, 147 and 357 for the same removal — `docs/qmk-migration.md:30` → fixed (Drop the removed layout JSON from the Chrysalis reason in the QMK guide)

## Round 4 — 2026-12-11T09:06:48Z — fa237f9

Checks run: `bin/tap-hold-test` 35/35 green; Ruby typing-profile tests 8/8 green; rubocop clean; markdownlint (hook config) clean on `GLOSSARY.md`, `plan.md`, `docs/qmk-migration.md` and `docs/typing-practice.md`. No C file changed since round 3. The branch contains `origin/main`.

Round 3 fix: cd4de94 resolves the finding. The Chrysalis reason no longer cites the removed layout JSON, and the commit changes only that line.

Plan edit (fa237f9): the plan is consistent with itself. The outcome, affected systems, phase 3 scope, out of scope, acceptance criteria, decisions, Leader domain term, integration points, files, step 18, step 20, risks and Proof all now say: F13 is the herdr-app leader only, Zed keeps `;`, and neovim moves from Space to `;`. The new decision records Etienne's 2026-12-11 instruction and names the two decisions it replaces. The neovim paths and the `;` `<Nop>` reservation it removes exist in dotfiles (`neovim/.config/nvim/lua/config/keymaps.lua:27`). Phase 3 code is not reviewed; none exists yet.

Compliance: unchanged from round 3; every test named in `## Proof` exists, and no base test is weakened or skipped. The changed phase 3 criteria are out of scope for this PR.

Design: no code changed since a76fc78. `GLOSSARY.md` lists no `Avoid:` words.

- [ ] Important: The glossary still defines **Leader** as "the key that starts every herdr-app and Zed shortcut sequence: F13". The amended plan's Domain terms define it as the herdr-app key only, with Zed and neovim on `;` as their own leader. The glossary is where the plan's terms land, so it now contradicts the accepted design — `GLOSSARY.md:5` → fixed (Name F13 as the herdr-app leader only)
- [ ] Nit: "Etienne starts every herdr-app and Zed shortcut with the leader, now F13" is false after the plan edit: Zed keeps `;`, and only herdr-app moves to F13. This sentence shipped in this branch (918443c), so it belongs in this PR's fix — `docs/qmk-migration.md:187` → fixed (Name F13 as the herdr-app leader only)
- [ ] Nit: The phase 3 Proof line says "no `; x` sequence left in the docs", but step 18 now accepts hits that describe Zed's or neovim's own `;` leader, and the acceptance criterion itself quotes neovim `; b d`. Narrow the Proof line to herdr-app `; x` sequences so it matches step 18 — `docs/changes/semicolon-space-key/plan.md:388` → fixed (docs: limit the plan's leftover-sequence proof to herdr-app)

## Round 5 — 2026-12-11T09:08:24Z — 90df3b9

Checks run: `bin/tap-hold-test` 35/35 green; Ruby typing-profile tests 8/8 green; rubocop clean; `clang-format --dry-run --Werror` clean; markdownlint (hook config) clean on `GLOSSARY.md`, `plan.md`, `docs/qmk-migration.md` and `docs/typing-practice.md`. No file under `keyboards`, `lib`, `test` or `bin` changed since a76fc78. The branch contains `origin/main`.

Round 4 fixes: 85e95b7 resolves both leader findings. The glossary now names F13 as the herdr-app leader only, with Zed and neovim on `;`, and matches the plan's Domain terms. `docs/qmk-migration.md:187` no longer says Zed uses F13. 90df3b9 narrows the Proof line to herdr-app `; x` sequences, so it matches step 18.

Sweep: no text on the branch still calls F13 the Zed leader or says neovim keeps Space. The plan's problem statement (line 9) describes today's `;` leader for Zed, which is still true. The only other leftover is the finding below.

Compliance: unchanged from round 4; every test named in `## Proof` exists, and no base test is weakened or skipped.

Design: no code changed since a76fc78. `GLOSSARY.md` lists no `Avoid:` words.

- [ ] Nit: "Zed and neovim keep `;` as their own leader" is false for neovim. Neovim's leader is Space today and moves to `;` only in phase 3, so it does not keep `;`. The glossary words the same fact as "use `;`"; say that Zed keeps `;` and neovim moves to it — `docs/qmk-migration.md:187` → fixed (Say neovim moves to ; rather than keeps it)

## Round 6 — 2026-12-11T09:09:45Z — 33675de

Checks run: `bin/tap-hold-test` 35/35 green; Ruby typing-profile tests 8/8 green; rubocop clean; `clang-format --dry-run --Werror` clean; markdownlint (hook config `no-hardwrap.json`) clean on `GLOSSARY.md`, `plan.md`, `docs/qmk-migration.md` and `docs/typing-practice.md`. No file under `keyboards`, `lib`, `test` or `bin` changed since a76fc78. The branch contains `origin/main`.

Round 5 fix: 33675de resolves the finding. `docs/qmk-migration.md:187` now says Zed keeps `;` and neovim's leader moves from Space to `;`. The glossary's **Leader** line says the same, so the glossary, the guide and the plan's decision agree. The commit changes only those two lines.

Sweep: no text on the branch still says neovim keeps `;` or that F13 is the Zed leader. The plan's Domain terms (line 136) describe the state after phase 3, which is correct for a plan. The other "Leader key" lines in `docs/qmk-migration.md` (274, 346) name QMK's Leader feature, not Etienne's leader.

Compliance: unchanged from round 5; every test named in `## Proof` exists, and no base test is weakened or skipped. Phase 3 is out of scope.

Design: no code changed since a76fc78. `GLOSSARY.md` lists no `Avoid:` words.

Nothing found.
