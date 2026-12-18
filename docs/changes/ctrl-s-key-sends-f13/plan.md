# Plan: The Ctrl+S key sends F13

Author: Etienne van Delden de la Haije. Status: accepted (2026-12-18). Type: feature. Delivery: autonomous. Codex: no.

## Problem

On the Model 100 the left inner bottom key (base row 3 of `LAYOUT`, the 7th of its 14 keys; QMK matrix `[2,1]`, Kaleidoscope r2c6) sends Ctrl+S. F13 is the herdr-app leader since PR #18, but only the two outer home-row keys send it, and only on a hold, after the tap/hold decision. No key sends F13 the moment it goes down.

## Proposed outcome

The left inner bottom key is a plain F13 key: it has no tap/hold decision of its own, so F13 goes down on press and up on release, on every layer, unless another tap-hold key is still undecided. Ctrl+S has no dedicated key; home-row Ctrl gives it.

## Affected users and systems

- Etienne, typing on the Model 100 with the QMK keymap `keyboards/keyboardio/model100/keymaps/eirvandelden`.
- herdr-app, which receives F13 from one more key.
- Any app where Etienne saved with the dedicated Ctrl+S key.

## Constraints

- Stacked on PR #18 (`semicolon-space-key`): this branch is rebased onto `origin/semicolon-space-key` (done before the plan commit), and the PR is opened with `--base semicolon-space-key`, not `main`.
- Etienne flashes and tests; agents cannot flash. The keyboard check is a stop-and-ask point in the autonomous delivery.
- Permissions: none needed. No gems, packages, system tools, migrations or deploy files.

## In scope

- `keymap.c`: base layer row 3, 7th key: `LCTL(DV_S)` becomes `KC_F13`.
- `docs/qmk-migration.md`: the two mentions of the Ctrl+S key and `LCTL(DV_S)` (lines 120 and 127 on `semicolon-space-key`), the base-layer summary (line 111), and a paragraph on the plain F13 key in "F13 leader keys and home-row mods".
- `test/tap_hold/test_tap_hold.cpp`: one assertion that `tap_hold_process_record()` passes `KC_F13` through.
- `GLOSSARY.md`: the new term **Plain F13 key**.

## Out of scope

- A key that types `;` then space.
- A dedicated Ctrl+S key anywhere else, or a Ctrl+S combo.
- `tap_hold.c`: the plain F13 key is not a tap-hold key.
- The Kaleidoscope sketch (`Model100/Model100.ino`, `Model01/`); their removal is #13.
- The herdr-app F13 bindings in dotfiles (PR #18's phase 3).
- The Mac keyboards (Jomaa, built-in).

## Acceptance criteria

- Pressing the left inner bottom key alone sends F13 down on press and F13 up on release, with no Ctrl and no `s`, in a key tester.
- Holding the left inner bottom key and tapping Space gives F13+Space, with F13 held through the chord.
- Pressing the left inner bottom key straight after a letter, such as `e` then the key within 100 ms, gives `e` then F13, with no wait for a tap/hold decision.
- Holding a palm key (NUMBERS or NAVIGATION) and pressing the left inner bottom key still sends F13.
- Holding `a` (home-row Ctrl) and tapping `s` gives Ctrl+S, so saving still works.
- The QMK guide no longer names `LCTL(DV_S)` or a Ctrl+S key, and its base-layer description names the plain F13 key.

## Decisions

- The Ctrl+S key sends F13, not `;` then space — Etienne's correction: "the ctrl+s key should become f13 not ;space".
- This is its own change, separate from #16 (PR #20) — it ships on its own.
- Make it a plain `KC_F13` key, not an `LT(0, KC_F13)` tap-hold key — tap and hold would both be F13, so a tap/hold decision only adds delay.
- Drop the dedicated Ctrl+S key — home-row Ctrl+S (hold `a`, tap `s`) is an opposite-hand chord that already works.
- Autonomous delivery without Codex — a one-key change does not need a second model.
- Add a new glossary term, **Plain F13 key**, and leave **F13 key** as it is — code and glossary keep one meaning per word.
- Update every mention of the Ctrl+S key in `docs/qmk-migration.md`, the Chrysalis conversion notes included — a guide naming a gone key misleads.
- The plain F13 key sends F13 on every layer (upper layers keep `_______`) — agreed design: a held palm key does not block the leader.
- Accept the muscle-memory risk (a habitual save press sends F13, and once the F13 bindings land the next key can run a herdr-app action such as `x` → pane.close) without extra mitigation — Etienne accepted it after the critique corrected the earlier "times out" premise; no further reason given.

## Open questions

None.

## Design

### Domain terms

- **F13 key** (existing, unchanged): a base-layer `LT(0, kc)` key that taps its symbol and holds F13: `LPRN_F13`, `MINS_F13`.
- **Plain F13 key** (new): the `KC_F13` key at the left inner bottom position (QMK matrix `[2,1]`, Kaleidoscope r2c6); F13 down on press, up on release, no tap/hold decision of its own.
- **Leader** (existing): F13, the key that starts every herdr-app shortcut sequence.

### Diagrams

Base layer, left half row 3, before and after:

```text
before: DV_LBRC  DV_SCLN  DV_Q  DV_J  DV_K  DV_X  LCTL(DV_S)
after:  DV_LBRC  DV_SCLN  DV_Q  DV_J  DV_K  DV_X  KC_F13
```

Upper layers keep `_______` there, so the key falls through to `KC_F13` on NUMBERS, NAVIGATION and MEDIA.

### Signatures

Not affected: no function changes; one keycode in the `keymaps` array.

Not checked: keyboardio-config is C and Ruby, with no Steep or rbs_rails.

### Complexity

Not affected: one keycode lookup, as before.

### Invariants

- `tap_hold_process_record()` returns true for `KC_F13`, so QMK registers it as a plain key. Enforced by `is_f13_key()` matching only `LPRN_F13` and `MINS_F13`, and `is_shift_mod_tap()` matching only mod-taps; proved by `ProcessRecordPassesOtherKeysThrough`.
- A plain F13 press ends a same-hand roll (`tap_hold_track_event()` records it as not a tap-hold key), as any plain key does.

### Alternatives

- Plain `KC_F13` — chosen: F13 on press, no new code.
- `LT(0, KC_F13)` handled in `tap_hold.c` like the outer F13 keys — rejected: tap and hold give the same F13, so the decision only adds `TAPPING_TERM` delay and code.
- Keep Ctrl+S on the key and send F13 from a combo — rejected: Etienne wants this key to be F13.

Architects were not run: the only design choice, plain against tap-hold, was compared and settled in the interview.

## Design decisions

None beyond `## Decisions`.

## Integration points

- herdr-app reads F13 as its leader (dotfiles, PR #18 phase 3).
- QMK's tap-hold logic sees one more plain key; `tap_hold.c` does not change.

## Files that change

- `keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c` — base row 3 inner left key `LCTL(DV_S)` → `KC_F13`, column alignment kept.
- `docs/qmk-migration.md` — line 111 base-layer summary names the plain F13 key; line 120 drops its last sentence ("`Ctrl+S` on the left inner key becomes `LCTL(DV_S)`."); line 127 keeps `DV_LPRN` alone as the example; one paragraph on the plain F13 key in "F13 leader keys and home-row mods", with its position (QMK matrix `[2,1]`, Kaleidoscope r2c6). Line 271 (combos, "`Ctrl+S` without a dedicated key") names no Ctrl+S key and reads true after the change, so it stays.
- `test/tap_hold/test_tap_hold.cpp` — `ProcessRecordPassesOtherKeysThrough` also asserts `EXPECT_TRUE(tap_hold_process_record(KC_F13, &record))`.
- `GLOSSARY.md` — **Plain F13 key** entry (committed at plan acceptance, with the agreed terms).

## Order of work

1. Rebase this branch onto `origin/semicolon-space-key` — done before the plan commit.
2. Add the `KC_F13` assertion to `ProcessRecordPassesOtherKeysThrough`; run `bin/tap-hold-test` (it passes at once: the invariant already holds, and the test guards it).
3. Change the keycode in `keymap.c`.
4. Run `qmk compile -kb keyboardio/model100 -km eirvandelden`; check the build succeeds.
5. Update `docs/qmk-migration.md`.
6. Run `clang-format --dry-run --Werror` on `keymap.c` and `test/tap_hold/test_tap_hold.cpp`, and markdownlint on the changed Markdown.
7. Ask Etienne to flash the build and run the keyboard check below in a key tester; record the result with `delivery-evidence record --kind check`.

## Risks

- Muscle memory: Etienne presses the key to save and sends F13 instead. Once herdr-app binds F13 as its leader, the next key runs its binding, such as `x` → pane.close or `p` → tab.prev. Accepted.
- While an opposite-hand tap-hold key is undecided (for example, right `t` still held), QMK holds back the F13 press. If the plain F13 key is released first, Permissive Hold settles `t` as Cmd and sends Cmd+F13.
- Holding the key alone auto-repeats F13 through macOS, like the outer F13 keys on a hold.
- A same-hand chord with a home-row mod (left Ctrl/Alt/Cmd/Shift + this key) settles the mod as a tap under Chordal Hold unless both are held for `TAPPING_TERM`. Same as any left-hand plain key today.

## Proof

- Pressing the key alone sends F13 → check: Etienne flashes the build; key tester shows F13 down then up, no Ctrl, no `s`.
- Hold the key + tap Space gives F13+Space → check: key tester shows F13 held while Space goes down and up.
- Key straight after a letter gives the letter then F13 → check: key tester, type `e` then the key fast.
- Palm key + the key still sends F13 → check: key tester, hold each palm key and press the key.
- Hold `a` + tap `s` gives Ctrl+S → check: key tester shows Ctrl held with `s`.
- Guide names no `LCTL(DV_S)` or Ctrl+S key → check: `git grep -n -E 'LCTL\(DV_S\)|Ctrl\+S' -- docs ':!docs/changes'` lists only the combos line, which says Ctrl+S has no dedicated key.
- Build → check: `qmk compile -kb keyboardio/model100 -km eirvandelden` exits 0.
- Invariant: `tap_hold_process_record()` passes `KC_F13` through, enforced by `is_f13_key()` and `is_shift_mod_tap()` in `tap_hold.c` → `test/tap_hold/test_tap_hold.cpp` `TapHold.ProcessRecordPassesOtherKeysThrough`; `bin/tap-hold-test` exits 0.
- Lint → check: `clang-format --dry-run --Werror` on `keymap.c` and `test/tap_hold/test_tap_hold.cpp`; markdownlint on `docs/qmk-migration.md` and `GLOSSARY.md`.

Per changed file, the unit tests expected:
- `keymap.c`: none; a keycode in the keymap array is configuration, proved by the build and the keyboard check.
- `tap_hold.c` (unchanged): `TapHold.ProcessRecordPassesOtherKeysThrough` now also covers `KC_F13`.

Test setup: the existing host test harness, `bin/tap-hold-test`; no new fixtures.

---
Domain skills applied: glossary, software-design, diagrams.

## Critique

### Round 1 (claude)

- The plan names the key Kaleidoscope r3c6; it is QMK matrix `[2,1]`, Kaleidoscope r2c6 (r3c6 is the left palm key) → fixed (Problem, Domain terms and the guide paragraph name `[2,1]` and r2c6)
- The muscle-memory risk is understated: herdr-app runs the next bound key after the leader, such as `x` running pane.close, so a stray F13 can close a pane → fixed (Risks state the real consequence; Etienne accepted the corrected risk and the decision line records it)
- Rewriting lines 120 and 127 with `LGUI(KC_SPC)` makes the Chrysalis conversion record false, since that key came from consumer usage `0x2A2` → fixed (line 120 drops its last sentence; line 127 keeps `DV_LPRN` alone)
- The grep proof also matches `docs/changes/`, so it fails as written → fixed (the check excludes `docs/changes` with a pathspec)
- The doc scope is imprecise: line 111 mentions no Ctrl+S and line 271 already reads true → fixed (line 111 is named as the summary; line 271 stays, as it names no Ctrl+S key)
- No test guards the invariant that `tap_hold_process_record()` passes `KC_F13` through → fixed (`ProcessRecordPassesOtherKeysThrough` asserts it; the optional `e` then `KC_F13` host test is left out because the host keymap does not hold `KC_F13`, and the keyboard check covers that criterion)
- "F13 down on press" claims too much: an undecided opposite-hand tap-hold key holds the press back, and can give Cmd+F13 → fixed (Proposed outcome adds the exception; Risks name the Cmd+F13 case)
- Step 1 is already done, and the PR must not default to `main` → fixed (step 1 is marked done; Constraints name `--base semicolon-space-key`; `git push -u origin HEAD` sets the upstream to the branch itself)
