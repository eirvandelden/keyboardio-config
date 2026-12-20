# Plan: The left inner bottom key sends F13+Space

Author: Etienne van Delden de la Haije. Status: accepted (2026-12-20). Type: feature. Delivery: autonomous. Codex: no.

## Problem

PR #21 (`ctrl-s-key-sends-f13`, merged 2026-12-19) made the left inner bottom key a plain F13 key: base layer row 3 of `LAYOUT`, 7th key; QMK matrix `[2,1]`, Kaleidoscope r2c6. It sits below the Spotlight key (`LGUI(KC_SPC)`). Etienne wants F13+Space from one press of that key. Today F13+Space needs two keys: hold an F13 key (`(` or `-`) and tap Space.

## Proposed outcome

One press of the left inner bottom key sends F13+Space: F13 down, Space down, Space up, F13 up. Holding it sends nothing more. Plain F13 stays reachable as the hold of the `(` key (`LPRN_F13`) and the `-` key (`MINS_F13`), unchanged.

## Affected users and systems

- Etienne, typing on the Model 100 with the QMK keymap `keyboards/keyboardio/model100/keymaps/eirvandelden`.
- herdr-app, which reads F13 as its leader and now gets F13+Space from one key.

## Constraints

- F13 is not a modifier, so QMK has no `LGUI(KC_SPC)`-style wrapper for F13+Space.
- Etienne flashes and checks the keyboard. He flashes from `main` after the merge (`/finish`), never from this branch. Agents never flash.
- A firmware compile from this worktree leaves `*.d` files in `~/Developer/qmk_firmware/.build/obj_keyboardio_model100_eirvandelden/` that name the worktree. Delete that folder after any worktree compile.
- Permissions: none needed. No packages, system tools, migrations or deploy files.

## In scope

- The left inner bottom key sends F13+Space once per press, on every layer.
- A QMK macro keycode for it, `F13_SPC` (`QK_MACRO_0`), sent with `SEND_STRING`, in one shared function that `keymap.c` and the test keymap both call.
- Host tests for the key.
- `GLOSSARY.md`: **Plain F13 key** becomes **F13+Space key**.
- `docs/qmk-migration.md`: the base-layer summary (line 111) and the plain F13 key paragraph (line 193).

## Out of scope

- The `(` and `-` keys (`LPRN_F13`, `MINS_F13`): unchanged.
- The Spotlight key (`LGUI(KC_SPC)`) and every other key.
- Keeping an F13 that `(` or `-` already holds (see Decisions).
- The herdr-app F13 bindings in dotfiles.
- The Kaleidoscope sketch (`Model100/`, `Model01/`); its removal is #13.
- Renaming `test/tap_hold/` or `bin/tap-hold-test`, which now also test the macro. A follow-up proposal for another branch.

## Acceptance criteria

- Pressing the left inner bottom key once gives F13 down, Space down, Space up, F13 up in a key tester, all on press; releasing it sends nothing.
- Holding the left inner bottom key for a second gives one F13+Space, with no repeated Space or F13.
- Pressing it twice gives two F13+Space.
- Holding a palm key (SYMBOLS or NAVIGATION) and pressing the left inner bottom key still gives F13+Space.
- Holding `-` past the tapping term and then pressing the left inner bottom key gives a short F13 up and down, then F13+Space, and leaves F13 up, although `-` is still held (accepted).
- Holding home-row Cmd (`t`) and pressing the left inner bottom key gives Cmd+F13+Space: a held modifier goes with it, as with every plain key (default, not asked).
- Holding `(` past the tapping term still gives F13, and tapping `(` still types `(` (unchanged).
- The glossary and the QMK guide name the F13+Space key and no longer describe a plain F13 key.

## Decisions

- The key sends F13+Space instead of plain F13 — Etienne's request.
- Plain F13 stays reachable on the `(` key — Etienne: "keep only f13 to the ( key".
- The `-` key (`MINS_F13`) keeps its F13 hold — smallest change, and left-hand F13 chords still need the right pinky.
- One F13+Space per press: F13 down, Space down, Space up, F13 up, all on press; release sends nothing — a held key cannot fire a herdr-app action twice.
- F13+Space on every layer (upper layers keep `_______`) — a held palm key does not block it; no upper-layer change.
- Autonomous delivery without Codex — PR #21 was the same size and used this mode.
- An F13 already held by `(` or `-` is released by the key's F13 up; accepted, no extra code — the new key replaces the `(`+Space chord, so both at once is rare.
- The key is named **F13+Space key**, keycode `F13_SPC`; it replaces **Plain F13 key** in the glossary — the name says what the key sends, like `LPRN_F13`.
- Build it with a QMK macro keycode (`QK_MACRO_0`) and `SEND_STRING`, not a custom `SAFE_RANGE` keycode with hand-written `register_code`/`tap_code` calls, and not a branch in `tap_hold.c` — Etienne prefers QMK built-ins over custom code.
- No delay between the four reports; add `SS_DELAY(n)` only if the keyboard check shows a missed Space — the symbol keys already tap with no delay, and there is no evidence of a problem yet.
- The `SEND_STRING` case lives once, in `macros_process_record()` in `macros.c`, called from `keymap.c` and `test_keymap.c` — a tested copy could drift from the real one.

## Open questions

None.

## Design

### Domain terms

- **F13+Space key** (new, replaces **Plain F13 key**): the left inner bottom key (QMK matrix `[2,1]`, Kaleidoscope r2c6), keycode `F13_SPC` (`QK_MACRO_0`). One press sends F13 down, Space down, Space up, F13 up; release sends nothing; every layer. Not an **F13 key**, not a **Tap-hold key**.
- **F13 key**, **Leader**, **Tap-hold key**, **Cleared key**: unchanged.
- "Leader" stays out of code names: QMK has its own Leader Key feature (`QK_LEAD`).

### Diagrams

Before: `process_record_user()` returns `tap_hold_process_record()`; the key is `KC_F13`, which QMK registers on press and unregisters on release.

After:

```mermaid
sequenceDiagram
  participant Q as QMK action layer
  participant K as process_record_user
  participant M as macros_process_record
  participant T as tap_hold_process_record
  participant H as Host
  Q->>K: F13_SPC pressed
  K->>M: keycode, record
  M->>H: [F13]
  M->>H: [F13, Space]
  M->>H: [F13]
  M->>H: []
  M-->>K: false (stop)
  Q->>K: F13_SPC released
  K->>M: keycode, record
  M-->>K: false, no report
  Q->>K: any other key
  K->>M: true (not mine)
  K->>T: keycode, record
```

### Signatures

`macros.h` (new): the keymap's QMK macro keycodes and the hook that sends them.

```c
#define F13_SPC QK_MACRO_0  // F13+Space key: F13 down, Space tap, F13 up, on press

// Call from process_record_user() before tap_hold_process_record(). Sends a
// macro key's string on press and ignores its release, so it cannot
// auto-repeat. False for a macro key, true for every other key.
bool macros_process_record(uint16_t keycode, keyrecord_t* record);
```

`macros.c` (new):

```c
bool macros_process_record(uint16_t keycode, keyrecord_t* record) {
  if (keycode != F13_SPC) {
    return true;
  }
  if (record->event.pressed) {
    SEND_STRING(SS_DOWN(X_F13) SS_TAP(X_SPC) SS_UP(X_F13));
  }
  return false;
}
```

`keymap.c` and `test/tap_hold/test_keymap.c`:

```c
bool process_record_user(uint16_t keycode, keyrecord_t* record) {
  return macros_process_record(keycode, record) && tap_hold_process_record(keycode, record);
}
```

Not checked: keyboardio-config is C, with no Steep or rbs_rails.

### Complexity

- Per key event: one compare in `macros_process_record()`; other keys go on to `tap_hold_process_record()` as before.
- Per press of the F13+Space key: four HID reports back to back (`SEND_STRING` send interval 0). Per release: none.
- No state, no timers, no RAM.

### Invariants

- A press of the F13+Space key sends exactly `[F13]`, `[F13 Space]`, `[F13]`, `[]`, in order; its release sends none. Enforced by the `SEND_STRING` constant and the `event.pressed` guard in `macros_process_record()`.
- No key stays down while the F13+Space key is held. Enforced because every `SS_DOWN` has its `SS_UP`.
- The F13+Space key is not a tap-hold key and not a Flow Tap key, as `KC_F13` was: `is_tap_hold()` and `is_flow_tap_key()` are false for `QK_MACRO_0`, so a home-row mod right after it gets no Flow Tap window (`get_flow_tap_term()` gives 0). `tap_hold.c` sees the key only in `tap_hold_track_event()` and as `prev_keycode`; `macros_process_record()` stops it before `tap_hold_process_record()`.
- `SS_DOWN`/`SS_TAP`/`SS_UP` with `X_` codes call `register_code()`/`tap_code()` directly, so Dvorak and send-string language tables play no part.

### Alternatives

- QMK macro keycode with `SEND_STRING`, in a shared `macros.c` — chosen: Etienne prefers QMK built-ins over custom code.
- A separate `f13_space.c` module with a `SAFE_RANGE` keycode and `register_code`/`tap_code`/`unregister_code` — rejected: custom logic where a QMK built-in does the job.
- A branch in `tap_hold.c` — rejected: the key has no tap/hold decision, so `tap_hold` names and the glossary's **Tap-hold key** would no longer fit the file.
- No QMK built-in works with zero C: `keymap.json` macros clash with this C keymap's `process_record_user()`, VIA macros live in EEPROM, dynamic macros are lost at power-off, Key Overrides and Combos send one keycode.

## Design decisions

- The architects' `is_key_pressed(KC_F13)` guard is left out: it contradicts the decision to accept the release.
- The architects' name `F13_SPACE` is not used: Etienne chose `F13_SPC`.
- The macro tests go in a new `test/tap_hold/test_macros.cpp` with its own fixture, using QMK's `EXPECT_REPORT`; QMK's full test build compiles every `*.cpp` in the test path.
- A held modifier goes with F13+Space (QMK default, not stripped); pinned by a test so a change is visible.

## Integration points

- herdr-app reads F13 as its leader (dotfiles).
- QMK `send_string` (`SEND_STRING_ENABLE ?= yes` by default, in the firmware and test builds) and the `QK_MACRO_0` keycode range, which QMK maps to no action, so the release sends nothing.
- `tap_hold.c` sees one more non-tap-hold key in `tap_hold_track_event()` and as Flow Tap's `prev_keycode`; it does not change.

## Files that change

- `keyboards/keyboardio/model100/keymaps/eirvandelden/macros.h` — new: `#pragma once`, `#include "quantum.h"` (for `QK_MACRO_0`, `keyrecord_t` and `SEND_STRING`), `F13_SPC` and `macros_process_record()`.
- `keyboards/keyboardio/model100/keymaps/eirvandelden/macros.c` — new: `macros_process_record()`.
- `keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c` — `#include "macros.h"`; base row 3, 7th key `KC_F13` → `F13_SPC`, column alignment kept; `process_record_user()` chains `macros_process_record()` before `tap_hold_process_record()`.
- `keyboards/keyboardio/model100/keymaps/eirvandelden/rules.mk` — `SRC += macros.c`.
- `test/tap_hold/test.mk` — `SRC += macros.c`.
- `test/tap_hold/test_keymap.c` — include `macros.h`; the same chain; top comment names `macros.c`.
- `test/tap_hold/test_macros.cpp` — new: the F13+Space key tests, with `extern "C" { #include "macros.h" }`.
- `test/tap_hold/test_tap_hold.cpp` — `extern "C" { #include "macros.h" }`; `is_flow_tap_key(F13_SPC)` is false; `get_flow_tap_term(LGUI_T(DV_E), &record, F13_SPC)` is 0.
- `bin/tap-hold-test` — also copies `macros.c` and `macros.h`; header comment says it tests the macros too.
- `GLOSSARY.md` — **Plain F13 key** → **F13+Space key**, as in Domain terms.
- `docs/qmk-migration.md` — line 111: "a plain F13 key" → "an F13+Space key"; line 193: rewrite the paragraph for the F13+Space key (one F13+Space per press, no repeat, every layer, sent once an undecided tap-hold key settles, a held F13 is released, `QK_MACRO_0` with `SEND_STRING` in `macros.c`).

## Order of work

1. Add `macros.h`, a stub `macros.c` whose `macros_process_record()` returns true, and the wiring in `test.mk`, `test_keymap.c` and `bin/tap-hold-test`. Write `test/tap_hold/test_macros.cpp` `F13SpaceKeySendsF13ThenSpaceOnPress`, run `bin/tap-hold-test --gtest_filter='*F13SpaceKey*'`, watch it fail on the missing reports.
2. Write the real `macros_process_record()`; the first test passes.
3. Add the remaining `test_macros.cpp` tests and the two `test_tap_hold.cpp` assertions; make them pass.
4. `keymap.c` and `rules.mk`: the key and the chain.
5. Compile the firmware from the worktree (`QMK_USERSPACE=<worktree> qmk compile -kb keyboardio/model100 -km eirvandelden`), then delete `~/Developer/qmk_firmware/.build/obj_keyboardio_model100_eirvandelden/`.
6. `GLOSSARY.md` and `docs/qmk-migration.md`.
7. Full `bin/tap-hold-test`, `clang-format` and `cpplint` on touched C files.

## Risks

- An F13 held by `-` (or `(` after the tapping term) is released by the F13+Space key and does not come back until the next hold. Before the chord the host also sees a short F13 up and down, because `register_code()` forces a new press of a key that is already down (`quantum/action.c`). Accepted.
- A held modifier goes with F13+Space (for example Cmd+F13+Space) and may start another host shortcut.
- Four reports back to back: if macOS misses the Space, add `SS_DELAY(n)` after `SS_DOWN(X_F13)`. `TAP_CODE_DELAY` is no fix: it only spaces Space down from Space up, and it slows every symbol key's `tap_code16()`. Only the keyboard check after the merge shows this.
- If VIA is enabled one day, it also claims `QK_MACRO_0`; `process_record_user()` runs first and returns false, so this key keeps working.
- Rejected: the separate C module and the `tap_hold.c` branch (see Alternatives).

## Proof

- One press gives F13 down, Space down, Space up, F13 up, release sends nothing → `test/tap_hold/test_macros.cpp` `F13SpaceKeySendsF13ThenSpaceOnPress`
- Held for a second gives one F13+Space → `test/tap_hold/test_macros.cpp` `F13SpaceKeyHeldDoesNotRepeat`
- Two presses give two F13+Space → `test/tap_hold/test_macros.cpp` `F13SpaceKeyEachPressSendsOnce`
- Palm key held still gives F13+Space → `test/tap_hold/test_macros.cpp` `F13SpaceKeyWorksOnUpperLayer`
- `-` held, then the key: the hold's `[F13]` first (before the key), then `[]`, `[F13]`, `[F13 Space]`, `[F13]`, `[]`, and no report on the `-` release → `test/tap_hold/test_macros.cpp` `F13SpaceKeyWhileF13HeldReleasesF13`
- Home-row Cmd held gives Cmd+F13+Space → `test/tap_hold/test_macros.cpp` `F13SpaceKeyWithHeldCmdSendsCmd` (Cmd mod-tap on the right half, rows 2–3, held past `TAPPING_TERM`; F13+Space key on the left half, rows 0–1; expects `[LGUI]`, `[LGUI F13]`, `[LGUI F13 Space]`, `[LGUI F13]`, `[LGUI]`)
- `(` still taps `(` and holds F13 → existing `test/tap_hold/test_tap_hold.cpp` `F13KeyTapTypesLeftParen`, `F13KeyHeldAloneSendsF13`
- Glossary and guide name the F13+Space key → check: `grep -n -i "plain F13" GLOSSARY.md docs/qmk-migration.md` prints nothing
- The firmware builds → check: step 5's `qmk compile` exits 0
- On the keyboard → check: after `/finish`, Etienne flashes from `main` and presses the key in a key tester
- Invariant: the key is not a Flow Tap key, enforced by `is_flow_tap_key()` → `test/tap_hold/test_tap_hold.cpp` `IsFlowTapKeyAcceptsF13KeysDigitsAndLetters`, `GetFlowTapTermGivesShiftItsOwnWindow`

Per changed file, the unit tests expected:
- `macros.c`: `MacrosProcessRecordClaimsOnlyF13Space` (with a live `TestDriver` that expects the four reports of the press call: false for `F13_SPC` on press and on release; true for `KC_A`, `KC_F13`, `LPRN_F13`, `MO(1)`).
- `tap_hold.c` (unchanged): `is_flow_tap_key(F13_SPC)` is false; `get_flow_tap_term(LGUI_T(DV_E), &record, F13_SPC)` is 0.

Test setup: QMK's host test fixture with `KeymapKey` positions (rows 0–1 left, 2–3 right); a test with `MO(1)` held maps `KeymapKey(1, <col>, <row>, KC_TRNS)` at the F13+Space key's position, as the real keymap's `_______`, because the fixture fails on an unmapped key; `EXPECT_REPORT`/`EXPECT_EMPTY_REPORT`/`EXPECT_NO_REPORT` in `testing::InSequence`, run by `bin/tap-hold-test`.

---
Domain skills applied: software-design, glossary, diagrams.

## Critique

### Round 1 (claude -p --model opus)

- `F13SpaceKeyWorksOnUpperLayer` fails: the test fixture fails on an unmapped key on an active layer → fixed (Test setup maps `KC_TRNS` on layer 1 at the key's position)
- `MacrosProcessRecordClaimsOnlyF13Space` crashes: a press sends reports with no live `TestDriver` → fixed (the unit test uses a live `TestDriver` and expects the four reports)
- `F13SpaceKeyWhileF13HeldReleasesF13` misses the forced F13 up and down that `register_code()` sends for a key already down → fixed (Proof line lists the exact six reports and no report on the `-` release; Risks and the acceptance criterion name the short F13 up and down)
- The glossary check `grep -i "plain F13"` fails on the term's own "Avoid: plain F13 key" → fixed (Avoid clause removed from the term)
- `F13SpaceKeyWithHeldCmdSendsCmd` does not fix hands or timing, so Chordal Hold or the tapping buffer changes the result → fixed (Cmd on the right half held past `TAPPING_TERM`, key on the left half, exact reports listed)
- The Decision "not a separate C module" contradicts the new `macros.c` → fixed (Decision now rejects a custom `SAFE_RANGE` keycode with hand-written register calls)
- `TAP_CODE_DELAY` is no fallback: `SEND_STRING` interval is 0 and `TAP_CODE_DELAY` slows every symbol key → fixed (Risks and Complexity name only `SS_DELAY` and the send interval)
- The `tap_hold_process_record(F13_SPC)` assertion tests a path that never runs → fixed (replaced by a `get_flow_tap_term` assertion that gives 0 after `F13_SPC`; Invariant and Integration points reworded)
- Include changes are missing from the file list → fixed (`quantum.h` in `macros.h`, `extern "C"` include of `macros.h` in both test files)
- Order of work step 1 fails to compile instead of failing on behaviour → fixed (step 1 adds the header, a stub and the wiring first)
- The line 193 rewrite drops that the key waits for an undecided tap-hold key → fixed (added to the rewrite list)
