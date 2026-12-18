# Plan: Make hard-to-reach symbols easy to reach

Author: Etienne van Delden de la Haije. Status: accepted (2026-12-18). Type: feature. Delivery: autonomous. Codex: no.

This plan replaces the plan accepted on 2026-12-18 for the same issue. That plan was delivered as PR #20 on `main`. This version stacks the change on PR #18 (`semicolon-space-key`), which moves the base-layer mods to the home row.

## Problem

Many symbols are slow to type on the Model 100. The typing profile of 2026-12-10 (keymap with mods on the top letter row) measured the time from the previous key press to the symbol. Letters take a median of 121 ms. These symbols take far longer:

| Symbol | n | Median (ms) | 90th percentile (ms) |
|---|---|---|---|
| `\` | 6 | 778 | 898 |
| `6` | 3 | 666 | 693 |
| `4` | 3 | 660 | 748 |
| `1` | 8 | 452 | 785 |
| `$` | 6 | 446 | 511 |
| `[` | 3 | 359 | 539 |
| `{` | 8 | 340 | 658 |
| `<` | 3 | 328 | 621 |
| `#` | 4 | 299 | 353 |
| `2` | 12 | 299 | 540 |
| `-` | 11 | 266 | 330 |
| `(` | 10 | 150 | 861 |

Quick already (median 150 ms or less): `*` `|` `.` `:` `_` `}` `?` `=` `!` `/`.

Samples are small (3–32 per symbol) and every time carries about 30 ms of error (#17).

Etienne uses the palm keys a lot and likes them. The symbols he types most are spread over pinky stretches (base outer keys), Shift + number row, and two palm layers, with no single logic.

The keyboard now runs PR #18 (not merged): mods on the home row (`a o e u` / `h t n s`), F13 keys on the base outer home keys, and digits with mods on the home row of the left palm layer. PR #20, the first delivery of this plan, was built on `main` without #18. Its symbol layer puts the mods on the digits of the top letter row, which no longer matches where the mods are, and it conflicts with #18 in `keymap.c`, `docs/qmk-migration.md` and `GLOSSARY.md`.

## Proposed outcome

Holding the left palm key gives every commonly used programming symbol within one row of the home row, with the busiest symbols on the home row itself. The home-row symbols hold the same mods as the base home row, under the same fingers. The digits sit plain on the top letter row. The old copies on the base outer keys and on the right palm layer are gone, so the new habit forms.

Copies that stay on purpose: Shift + the base number row still types `! @ # $ % ^ & * ( )`; `}` `]` keep their outer keys on the symbol layer; the base layer's left outer home key still taps `(` and its right outer home key still taps `-` (both hold F13, from PR #18).

The left palm layer:

```
base letters:      '  ,  .  p  y  |  f  g  c  r  l
                   a  o  e  u  i  |  d  h  t  n  s

 top letter row  }  |  1  2  3  4  5  |  6  7  8  9  0  |
 home row        %  |  ~  +  &  (  !  |  ?  )  =  /  *  |  ^
   hold             Ctl Alt Cmd Sft .  |  . Sft Cmd Alt Ctl
 bottom row      ]  |  `  [  {  |  #  |  @  \  }  ]  $  |
```

## Affected users and systems

- Etienne, typing on the Model 100 with macOS set to Dvorak in software.
- `keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c`: the base, left palm and right palm layers.
- `keyboards/keyboardio/model100/keymaps/eirvandelden/tap_hold.c` and `tap_hold.h`: the symbol keys and the character a tap sends.
- `test/tap_hold/test_tap_hold.cpp`: host tests, run by `bin/tap-hold-test`.
- `docs/qmk-migration.md` and `GLOSSARY.md`.
- PR #20: rebased onto `semicolon-space-key`, base branch changed to it.
- Issue #19: its text names five emptied base outer keys; four are emptied now.

## Constraints

- Stacked on PR #18: the branch is rebased onto `origin/semicolon-space-key` and PR #20 targets `semicolon-space-key`. #18 merges first. If #18 changes before it merges, rebase again (`sync` skill, onto the named base).
- The Mac does Dvorak in software: every key uses the `DV_*` names from QMK's `keymap_dvorak.h`.
- A QMK mod-tap stores only a basic tap keycode (`MT()` keeps the low byte, `quantum_keycodes.h:170`). The shifted symbols `~ + & ( ) *` are stored as their unshifted key, and `tap_hold_process_record()` sends the symbol on a tap, as PR #18 already does for `LPRN_F13`.
- The tap-hold rules stay as PR #18 tuned them: Chordal Hold, Flow Tap (`is_flow_tap_key()`, `get_flow_tap_term()`), Permissive Hold and the same-hand roll rule. `config.h` does not change.
- QMK builds against the pinned checkout at `user.qmk_home`. Run `qmk` from the worktree root with `QMK_USERSPACE="$PWD"`, so the global QMK config is never changed. The build needs the keg-only ARM compiler on `PATH`: `export PATH=/opt/homebrew/opt/arm-none-eabi-gcc@8/bin:/opt/homebrew/opt/arm-none-eabi-binutils/bin:$PATH`.
- Approved permissions: none needed. No dependency, system tool, migration or deploy file changes. Flashing the keyboard is Etienne's manual step; agents cannot flash.
- GitHub text as Etienne (issue #19) is posted only after Etienne approves that exact text.

## In scope

- Rebasing the branch onto `origin/semicolon-space-key`, dropping what #18 already does (the parity tool removal), and setting PR #20's base to `semicolon-space-key`.
- The left palm layer grid above: plain digits on the top letter row, symbols with mods on the home row, symbols on the bottom row, `%` `^` `}` `]` on the outer keys.
- Eight named symbol keys in `tap_hold.h` for the home-row symbols, and their taps in `tap_character()`. This is new behaviour: PR #18's Shift mod-taps type their stored key on purpose (right for its digits and letters), so `LSFT_T(DV_9)` would type `9` without the new `switch`.
- Renaming the layer `NUMBERS` to `SYMBOLS`, with the comment in `keymap.c` that explains how to read `LAYOUT` and draws the symbol grid.
- Clearing the eight right palm layer symbol keys to transparent.
- Base outer keys `{` `[` (left, top letter and bottom rows) and `=` `\` (right, top letter and bottom rows) send nothing.
- Host tests for the symbol keys.
- Updating `docs/qmk-migration.md` and `GLOSSARY.md`.
- Drafting the new text of issue #19 for Etienne's approval.

## Out of scope

- Changing the tap-hold rules or their timing: tune later from a new typing profile of this layer.
- The F13 keys (`LPRN_F13`, `MINS_F13`): exactly as PR #18 has them.
- The Ctrl+S key becoming F13: its own plan, `ctrl-s-key-sends-f13`.
- New jobs for the four emptied base outer keys (issue #19).
- `-` and `_` on the symbol layer: they stay on the base layer only.
- The eight base-row symbols `'` `,` `.` `;` `"` `<` `>` `:`.
- The base number row, letters, mods, thumb keys, inner keys and the media layer.
- The cheat sheet generator outside the repository: it needs a redraw after this change, by hand.
- The Kaleidoscope sketch and fork (#13). The Chrysalis files and the parity tool are already gone in #18.
- The 30 ms event batching (#17), and reading the raw typing-profile log.

## Acceptance criteria

- Left palm + the home row `a o e u i | d h t n s`, tapped, types `~ + & ( ! | ? ) = / *`: palm + `u` types `(` (not `9`), palm + `h` types `)`, palm + `t` types `=`, palm + `n` types `/`, palm + `d` types `?`.
- Left palm + a home-row symbol key held, then a key on the other hand, gives the base layer's mod under that finger: palm + `a` held is Ctrl, `o` Alt, `e` Cmd, `u` Shift; `h` Shift, `t` Cmd, `n` Alt, `s` Ctrl.
- A symbol key never repeats its symbol: after `l`, palm + `e` held for a second types one `&`; palm + `e` tapped quickly and then held for a second types `&&` and nothing more. Palm + `u` held alone for a second and let go types nothing: it acts as Shift, as the base home-row mods do.
- Left palm + the top letter row `' , . p y | f g c r l` types `1 2 3 4 5 | 6 7 8 9 0`; holding the `.` key long never acts as Cmd.
- Left palm + the bottom row `; q j k x | b m w v z` types `` ` [ { | # | @ \ } ] $ ``: palm + `j` types `{`, palm + `b` types `@`, palm + `z` types `$`.
- Left palm + the left outer home key types `%`; left palm + the right outer home key types `^`; the left outer top letter key types `}` and the left outer bottom key types `]`.
- Right palm + `c` types `c` and right palm + `r` types `r` (not `=` and `/`); right palm + the left pinky top letter key types `'`, not `` ` ``.
- Right palm + the right outer home key acts as the base `-` key (tap `-`, hold F13), not `_`; right palm + the right outer bottom key types nothing, not `|`.
- On the base layer, the left outer top letter and bottom keys and the right outer top letter and bottom keys type nothing; the left outer home key still taps `(` and holds F13; the right outer home key still taps `-` and holds F13.
- The keymap builds with `qmk compile -kb keyboardio/model100 -km eirvandelden`, and the host tests pass.
- PR #20 targets `semicolon-space-key`, and its diff against that branch adds no parity-tool or Chrysalis change.

## Flagged concerns

- The `glossary` skill writes agreed terms at acceptance, before the rebase, and `GLOSSARY.md` conflicts with #18. Chosen side (Etienne): write them at acceptance and resolve the extra conflict in the rebase. The "Home-row mod" entry exists only on #18, so its new text goes in during the rebase (Order of work step 1).

## Decisions

Decisions of 2026-12-18, stacking on PR #18:

- Stack PR #20 on PR #18 now: rebase onto `semicolon-space-key` and set PR #20's base to it — Etienne wants the work to go on now; #18 merges first.
- Keep the symbols on the home row of the symbol layer, and add the home-row mods to them (Ctrl, Alt, Cmd, Shift under the same fingers as the base layer) — Etienne: "keep symbols on home row, add mods".
- Keep both F13 keys exactly as PR #18 has them: left outer home taps `(` and holds F13, right outer home taps `-` and holds F13 — the herdr-app leader needs F13.
- The Ctrl+S key becomes F13 in a separate plan, `ctrl-s-key-sends-f13`, not in #16 — independent change.
- Drop the parity tool and Chrysalis removal from #20 after the rebase — #18 already removes them.
- The digits on the symbol layer's top letter row become plain keys, with no mods — mods sit on the home row of every layer, and a fast digit roll can no longer become a mod chord.
- Clear all eight right palm layer symbol keys (`` ` `` `=` `/` on the top letter row, `]` `)` `}` on the left outer keys, `_` `|` on the right outer keys) to transparent — the right palm layer types no symbols.
- The symbol-layer home-row mods keep PR #18's tap-hold rules unchanged — tune later from a new typing profile of this layer.
- Claude drafts an update of issue #19 (four emptied keys, not five) and posts it only after Etienne approves that exact text — nothing posts without approval.
- Delivery: autonomous, without Codex — Etienne's pick, as in the first delivery.
- Design A: eight named symbol keys in `tap_hold.h`, one `switch` in `tap_character()` that maps each name to its `DV_*` symbol, names only in `keymap.c` — Etienne picked the clearest design over raw keycodes and over Shift derived by group.
- Glossary term "symbol key" covers the eight home-row symbol keys and the two F13 keys — Etienne's pick: one term for every named key that types a symbol on a tap.
- Write the glossary terms at acceptance, as the `glossary` skill says, and resolve the `GLOSSARY.md` conflict in the rebase — Etienne's pick over writing them after the rebase.
- `=` and `/` (`EQL_CMD`, `SLSH_ALT`) stay out of `tap_character()`: QMK taps them, so they auto-repeat like the base Cmd and Alt letters — Etienne's pick over one no-repeat rule for all eight.
- A symbol key held alone past the tapping term and let go types nothing, as the base home-row mods do; the criterion that promised one `(` is reworded to the no-repeat cases — Etienne's pick over per-key Retro Tapping, which would change `config.h` and the tap-hold rules this plan keeps out of scope (review round 3, 2026-12-18).

Decisions of the first plan that still hold:

- Type: feature — the change alters what the keyboard types.
- Digits stay together on one row — it matches the number row on other keyboards.
- Move all programming symbols Etienne commonly needs, not only the slow ones — one coherent place for symbols.
- The layer holds 22 symbols: `` ` `` `~` `!` `@` `#` `$` `%` `^` `&` `*` `(` `)` `=` `+` `[` `]` `{` `}` `\` `|` `/` `?`. The eight base-row symbols stay where they are only — fewer keys to fill.
- `-` and `_` stay on the base layer only — the habit is ingrained.
- `@` `#` `$` stay on the main rows, and `%` `^` go to the outer keys (C3b) — Etienne's pick over demoting `@` and `$`.
- The grid is C4 with `&` and `*` swapped — Etienne's pick after seeing both drawn.
- Keep `}` and `]` on the left palm layer's top letter row and bottom row outer keys — the old habit still works beside the new spots.
- The busiest symbols go on the home row, the rest on the bottom row and the rarest on the outer keys — shortest reach for the symbols used most.
- `( ) = / ? + ~` are the symbols Etienne uses most; they get the strongest keys.
- `=` and `/` live on the left palm layer, on `t` and `n`; the right palm layer no longer gives them — one home per symbol.
- Rename `NUMBERS` to `SYMBOLS`, cleared upper-layer keys transparent, and a drawing of the symbol grid in a `keymap.c` comment — the clearest design over the smallest diff.

Decisions of the first plan that this version replaces:

- "Digits 1–0 stay on row 1 with today's mod-taps" — replaced: PR #18 moved the mods to the home row; digits are plain.
- "The base outer keys `{` `(` `[` get no bracket or parenthesis" and "five base outer keys send nothing" — replaced: the left outer home key stays PR #18's `(` / F13 key, so four keys send nothing.
- "Remove the keymap-parity tool in this change" — replaced: PR #18 removes it.
- "The `` ` `` key keeps Ctrl on hold" and "cleared right-palm keys keep Cmd, Alt and Ctrl on hold" — replaced: PR #18's base top letter row has no mods, so the cleared keys type plain `'` `c` `r`.
- "Accept the fast digit-roll risk" — no longer applies: the digits hold no mods.

## Open questions

None.

## Design

### Domain terms

From `GLOSSARY.md` (after the rebase it holds #18's and #16's terms):

- **Symbol layer** (`SYMBOLS` in code; avoid: numbers layer): the layer held by the left palm key, or locked by the top-right key. New text: plain digits on the top letter row, symbol keys with home-row mods on the home row, and the other programming symbols on the bottom and outer keys.
- **Symbol key** (new, agreed): a tap-hold key named in `tap_hold.h` after the symbol it types on a tap: the two F13 keys and the eight home-row keys of the symbol layer (`TILD_CTL` … `ASTR_CTL`). A tap-hold keycode cannot store a shifted symbol, so `tap_character()` sends the tap of those that need Shift; QMK taps `EQL_CMD` and `SLSH_ALT` itself.
- **Home-row mod**: new text ends "or a symbol key on the home row of the symbol layer" instead of "or on row 2 of NUMBERS with digits".
- **F13 key**, **Leader**, **Shift Flow Tap window**, **Tap-hold key**, **Typing profile** (#18's), **Outer key**, **Cleared key** (#16's): unchanged.

### Diagrams

```mermaid
stateDiagram-v2
    BASE --> SYMBOLS : hold left palm / TG top-right
    BASE --> NAVIGATION : hold right palm
    SYMBOLS --> MEDIA : hold right palm
    NAVIGATION --> MEDIA : hold left palm
```

```mermaid
sequenceDiagram
    participant QMK as QMK tapping
    participant TH as tap_hold_process_record
    QMK->>TH: LPRN_SFT press, tap.count 1
    TH->>TH: tap_character(LPRN_SFT) = DV_LPRN
    TH->>QMK: tap_code16(DV_LPRN), return false
    QMK->>TH: LPRN_SFT release, tap.count 1
    TH-->>QMK: return false (nothing down, no repeat)
    Note over QMK,TH: Hold: tap.count 0, TH returns true, QMK registers Shift
```

Before (PR #18's left palm layer):

```
 top letter row  }  |  !  @  #  $  %  |  ^  &  *  (  )  |
 home row        )  |  1  2  3  4  5  |  6  7  8  9  0  |     digits hold Ctl Alt Cmd Sft / Sft Cmd Alt Ctl
 bottom row      ]  |  (transparent: base letters)        |
```

After: the grid in Proposed outcome.

### Signatures

C, so each item has a one-line comment instead of an RBS annotation.

`tap_hold.h` — names the symbol keys and the entry points of the keymap. The two F13 keys stay as they are; eight names are new:

```c
// Symbol layer home row: the base layer's mod under each finger on hold, the
// symbol in the name on a tap. A mod-tap stores only an unshifted tap key, so
// tap_character() in tap_hold.c sends the shifted symbols; QMK taps = and /
// itself. keymap.c uses these names only, never the raw mod-tap.
#define TILD_CTL LCTL_T(DV_GRV)   // tap `~`, hold Ctrl
#define PLUS_ALT LALT_T(DV_EQL)   // tap `+`, hold Alt
#define AMPR_CMD LGUI_T(DV_7)     // tap `&`, hold Cmd
#define LPRN_SFT LSFT_T(DV_9)     // tap `(`, hold Shift
#define RPRN_SFT LSFT_T(DV_0)     // tap `)`, hold Shift
#define EQL_CMD  LGUI_T(DV_EQL)   // tap `=`, hold Cmd
#define SLSH_ALT LALT_T(DV_SLSH)  // tap `/`, hold Alt
#define ASTR_CTL LCTL_T(DV_8)     // tap `*`, hold Ctrl

// Call from process_record_user(). A held F13 key registers F13 until release.
// A tapped F13 key, shifted symbol key or Shift mod-tap sends its character
// once and ignores the release, so it cannot auto-repeat. False for those
// keys, true otherwise.
bool tap_hold_process_record(uint16_t keycode, keyrecord_t* record);  // prototype unchanged
```

`tap_hold.c` — decides how each tap-hold key settles and what a tap sends. Only `tap_character()` and `tap_hold_process_record()` change; `is_flow_tap_key()`, `get_flow_tap_term()`, `get_permissive_hold()`, `chordal_hold_handedness()`, `tap_hold_track_event()` and `is_shift_mod_tap()` keep their code.

```c
// The character a tap of this key types, sent by tap_hold_process_record(), or
// KC_NO when QMK types the tap itself. The one place that says which symbol
// each symbol key types.
static uint16_t tap_character(uint16_t keycode) {
  switch (keycode) {
    case LPRN_F13: return DV_LPRN;
    case MINS_F13: return DV_MINS;
    case TILD_CTL: return DV_TILD;
    case PLUS_ALT: return DV_PLUS;
    case AMPR_CMD: return DV_AMPR;
    case LPRN_SFT: return DV_LPRN;
    case RPRN_SFT: return DV_RPRN;
    case ASTR_CTL: return DV_ASTR;
  }
  // EQL_CMD and SLSH_ALT store their own symbol: QMK taps them, so they
  // auto-repeat like the base Cmd and Alt letters.
  // A base-layer Shift letter types its own letter.
  return is_shift_mod_tap(keycode) ? QK_MOD_TAP_GET_TAP_KEYCODE(keycode) : KC_NO;
}

bool tap_hold_process_record(uint16_t keycode, keyrecord_t* record) {
  uint16_t character = tap_character(keycode);
  if (character == KC_NO) return true;          // QMK handles every other key.
  if (record->tap.count == 0) {                 // a hold
    if (!is_f13_key(keycode)) return true;      // QMK holds the modifier.
    record->event.pressed ? register_code(KC_F13) : unregister_code(KC_F13);
    return false;
  }
  if (record->event.pressed) tap_code16(character);
  return false;
}
```

clang-format decides the final line breaks.

`keymap.c` — the layer grids, at 15-character columns:

- `enum layers { BASE, SYMBOLS, NAVIGATION, MEDIA }`; `TG(SYMBOLS)` and `MO(SYMBOLS)`.
- Above `keymaps`: the `LAYOUT` order comment from the first delivery (row 0, rows 1–3 with outer and inner keys, the LED and Any keys, the thumb and palm keys; `_______` and `XXXXXXX`), and this drawing:

  ```
  // SYMBOLS (the home row holds the base layer's mod under each finger):
  //   top     }   1 2 3 4 5   6 7 8 9 0
  //   home    %   ~ + & ( !   ? ) = / *   ^
  //               Ctl Alt Cmd Sft     Sft Cmd Alt Ctl
  //   bottom  ]   ` [ { | #   @ \ } ] $
  ```

- `SYMBOLS` row 0 and thumb row unchanged. Rows 1–3:

  ```
  DV_RCBR, DV_1,     DV_2,     DV_3,     DV_4,     DV_5,    _______, _______, DV_6,    DV_7,     DV_8,    DV_9,     DV_0,     _______,
  DV_PERC, TILD_CTL, PLUS_ALT, AMPR_CMD, LPRN_SFT, DV_EXLM, _______, _______, DV_QUES, RPRN_SFT, EQL_CMD, SLSH_ALT, ASTR_CTL, DV_CIRC,
  DV_RBRC, DV_GRV,   DV_LBRC,  DV_LCBR,  DV_PIPE,  DV_HASH, _______, _______, DV_AT,   DV_BSLS,  DV_RCBR, DV_RBRC,  DV_DLR,   _______,
  ```

- `NAVIGATION`: `DV_RBRC`, `LCTL_T(DV_GRV)`, `LGUI_T(DV_EQL)`, `LALT_T(DV_SLSH)` (top letter row), `DV_RPRN`, `DV_UNDS` (home row outer), `DV_RCBR`, `DV_PIPE` (bottom row outer) become `_______`.
- `BASE`: outer `DV_LCBR`, `DV_LBRC` (left) and `DV_EQL`, `DV_BSLS` (right) become `XXXXXXX`; `LPRN_F13` and `MINS_F13` stay.

What each cleared key sends now:

| Key | Before (#18) | After | Sends now |
|---|---|---|---|
| NAVIGATION left pinky, top letter row | `LCTL_T(DV_GRV)` | `_______` | `'` |
| NAVIGATION right middle, top letter row | `LGUI_T(DV_EQL)` | `_______` | `c` |
| NAVIGATION right ring, top letter row | `LALT_T(DV_SLSH)` | `_______` | `r` |
| NAVIGATION left outer, top letter / bottom | `]` `}` | `_______` | nothing |
| NAVIGATION left outer, home | `)` | `_______` | tap `(`, hold F13 |
| NAVIGATION right outer, home | `_` | `_______` | tap `-`, hold F13 |
| NAVIGATION right outer, bottom | `\|` | `_______` | nothing |
| BASE outer `{` `[` `=` `\` | symbols | `XXXXXXX` | nothing |

What the unchanged tap-hold rules do with the symbol keys (all eight are real `MT()` keycodes, so every rule reaches them as it reaches the base home-row mods):

- **Flow Tap** reads the stored tap key. `&` `(` `)` `*` store `KC_7` `KC_9` `KC_0` `KC_8`, so they are flow-tap keys: `(` `)` use the Shift Flow Tap window (150 ms), `&` `*` use `FLOW_TAP_TERM` (200 ms). `~` `+` `=` `/` store `KC_GRV` `KC_RBRC` `KC_LBRC` and never flow-tap. QMK records the palm key press as the previous key (`flow_tap_update_last_event()` ignores only the releases of modifiers, `MO()`, `TT()` and one-shot keys, `action_tapping.c:1011-1025`), so the first symbol after pressing the palm key never flow-taps.
- **Chordal Hold**: a symbol key followed by a key on the same hand settles as a tap.
- **Same-hand roll rule**: a same-hand roll of two symbol keys, such as `&(`, takes Permissive Hold away from both.
- **Permissive Hold**: a symbol key with a key on the other hand pressed and released inside it becomes the mod, outside Flow Tap. Example: after a pause, `(` held and `)` tapped inside it types only `)`, with Shift. Accepted; see Risks.

Checked by: `bin/tap-hold-test` and `qmk compile`. Not checked by Steep: the change has no Ruby.

### Complexity

`tap_character()` is one constant `switch` of ten labels per key event: O(1), no RAM, a few dozen bytes of flash. No new timers or scan work.

### Invariants

- No two symbol keys share a keycode. For the eight keys in the `switch` (the F13 keys and the six shifted symbol keys) a duplicate `case` label stops the build. `EQL_CMD` and `SLSH_ALT` are not `case` labels: `SymbolKeysTapTheirSymbols` catches a duplicate of those two.
- No other key in `keymap.c` shares a symbol key's keycode. `TILD_CTL` equals #18's `NAVIGATION` key `LCTL_T(DV_GRV)`, so the `NAVIGATION` keys are cleared before the first `case` label lands (Order of work step 2). Enforced by convention: `keymap.c` writes symbol keys by name only, and its raw mod-taps tap letters only. Checked by the raw mod-tap check in Proof.
- Each symbol key stores a basic tap key (no `S()` inside `_T(`): checked by the mod-tap check in Proof.
- A tapped shifted symbol key (`~ + & ( ) *`) sends one character and leaves no key down: enforced in `tap_hold_process_record()`; host tests. `=` and `/` follow QMK's own tap, as the base Cmd and Alt letters do.
- A held symbol key sends only the base layer's mod under the same finger: enforced by the `_T()` in each name; host tests.
- The symbol layer sends no `-` and no `_`: enforced by the grid; the grid check.
- Every symbol uses a `DV_*` name. No `//` comment line ends in `\`. Layer order stays `BASE`=0, `SYMBOLS`=1, `NAVIGATION`=2, `MEDIA`=3; `tap_hold.c` reads no layer.

### Alternatives

- **B, raw keycodes (rejected)**: `LCTL_T(DV_GRV)` … in `keymap.c` with one comment line, and the raw keycodes in the `switch`. Fewest lines and no new names, but `LGUI_T(DV_7)` types `&` and misleads every later reader.
- **C, names with Shift derived by group (rejected)**: as A, but `tap_character()` returns `S(get_tap_keycode())` for a group of six keys. Leans on QMK helpers, but each key's symbol is derived, not written down.
- **QMK-native features (rejected by every architect)**: key overrides replace the held mod too (`process_key_override.c` never checks `tap.count`); custom `QK_USER` keycodes and Tap Dance lose Chordal Hold, Flow Tap and the roll rule, which act only on `MT()` and `LT()` (`action_tapping.c:86-88`); `LT(0, kc)` with mods registered by hand needs more C and loses the Shift Flow Tap window; right-hand mods as a "shifted" marker change the held mod.
- **A, chosen**: named symbol keys and one explicit `switch`. The cost: a name and its `case` must change together; `SymbolKeysTapTheirSymbols` catches a drift.

## Design decisions

- `DigitsFastNeverTriggerModsOrF13` becomes `DigitsAndMinusFastNeverTriggerF13`: plain `KC_1` and `KC_0` with `MINS_F13`, because the digits hold no mods now and the docs still claim a fast `10-5` never triggers F13. `SymbolExpressionFastTypesSymbols` is added beside it.
- Rebase mechanics: the first delivery's code and docs commits are dropped, not resolved, because their layer work is redone on top of #18 in the steps below. Its plan, glossary, review and account commits stay as history; the new review appends a round to `review.md`, and the new account replaces `deliver.md`.

## Integration points

- PR #18 (`semicolon-space-key`): the base for the rebase; its `tap_hold.c`, `tap_hold.h`, `keymap.c`, `GLOSSARY.md`, `docs/qmk-migration.md` and host tests.
- QMK at `user.qmk_home`, `eirvandelden/qmk_firmware` at `d2ffda2765` (the pinned commit `2c74538` plus one commit that only adds a `lefthook.yml`): `keymap_dvorak.h`, `MT()`, `tap_code16()`, `LAYOUT()`, `qmk compile`, `qmk c2json`, the host test build that `bin/tap-hold-test` drives.
- GitHub: PR #20's base branch (`gh pr edit 20 --base semicolon-space-key`); issue #19's text, after approval.

## Files that change

- `keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c` — rename, the two comment blocks, the `BASE`, `SYMBOLS` and `NAVIGATION` grids as in Signatures. `MEDIA` unchanged.
- `keyboards/keyboardio/model100/keymaps/eirvandelden/tap_hold.h` — eight symbol-key names and the updated comment on `tap_hold_process_record()`.
- `keyboards/keyboardio/model100/keymaps/eirvandelden/tap_hold.c` — `tap_character()` and `tap_hold_process_record()` as in Signatures. The comment above `is_flow_tap_key()` may name the symbol keys that flow-tap through their digit tap keys; no code change there.
- `test/tap_hold/test_tap_hold.cpp` — the host tests in Proof; `DigitsFastNeverTriggerModsOrF13` becomes `DigitsAndMinusFastNeverTriggerF13`.
- `GLOSSARY.md` — at acceptance (before the rebase): add "Symbol key" and rewrite "Symbol layer" as in Domain terms. In the rebase: merge with #18's terms and rewrite "Home-row mod".
- `docs/qmk-migration.md` (line numbers are #18's):
  - Line 5: update the "updated" date; the rest stays (#18 already says the keymap is the one copy).
  - Layer table, line 112: #18 rewrote the Contents cells to describe its QMK layers, so row 1's Contents cell becomes the symbol layer: plain digits on the top letter row, symbols with home-row mods on the home row, the rest on the bottom row. The QMK column becomes `SYMBOLS` (1).
  - Line 143: "Mod-tap tap keys must be basic keycodes. Every dual-use key in my layout already is." — add that the symbol keys store the unshifted key and `tap_character()` sends the shifted symbol.
  - After line 147: a short "Symbol layer" paragraph: what moved there, the symbol keys and why `tap_character()` sends their taps, which base and navigation keys were cleared and what they send now, and a pointer to the drawing in `keymap.c`.
  - Line 161: "a fast `10-5` on the numbers layer" — the digits are plain now; say that digits and `-` are flow-tap keys so a fast `10-5` on the symbol layer never triggers F13 (proved by `DigitsAndMinusFastNeverTriggerF13`).
  - Line 167: "`4` and `7` on the numbers layer" becomes "`(` and `)` on the symbol layer".
  - Line 191: the numbers-layer sentence becomes the symbol layer's grid in one sentence.
  - Line 253: "the same digits-with-mods on the numbers layer, `LGUI_T(DV_EQL)` on the navigation layer" becomes "the symbol keys on the symbol layer".
  - Line 355 stays: it records what pull request #12 checked.
- Issue #19 (GitHub, after Etienne's approval) — text in `## Follow-up issue`.

## Order of work

Each step is one commit. Run the build after each keymap step and `bin/tap-hold-test` after each `tap_hold` step.

1. Rebase onto `origin/semicolon-space-key` (`sync` skill, onto the named base). Each commit of the first delivery has a stated fate:
   - Keep `e833444` (first plan) and `daa509c` (first glossary terms), `3a37ec1` (`review.md`), `27c6e4b` (`deliver.md`), and the acceptance commits of this plan (`docs: plan …`, `docs: glossary terms …`).
   - Drop `714a02e` (parity removal; #18 already removes those files) and the five layer commits `f301824`, `d9c0694`, `3800568`, `41f1de6`, `a4e7da3`: their work is redone below on top of #18. Drop them in the rebase todo (non-interactive, for example with `GIT_SEQUENCE_EDITOR`), never by resolving their hunks.
   - In `GLOSSARY.md` keep both sides' terms: #18's six (F13 key, Home-row mod, Leader, Shift Flow Tap window, Tap-hold key, Typing profile) and #16's four (Cleared key, Outer key, Symbol layer, Symbol key as written at acceptance); rewrite #18's "Home-row mod" as in Domain terms.
   - End check: `git diff origin/semicolon-space-key -- keyboards/ docs/qmk-migration.md test/ bin/` prints nothing. Build and run `bin/tap-hold-test` on the result.
   - Mark PR #20 as a draft (`gh pr ready 20 --undo`) and set its base (`gh pr edit 20 --base semicolon-space-key`) before the push, then push with `--force-with-lease`.
2. Clear the eight `NAVIGATION` symbol keys to transparent, before any symbol key exists, because `TILD_CTL` equals `NAVIGATION`'s `LCTL_T(DV_GRV)`. Build, and run the raw mod-tap check.
3. Write the test `ShiftSymbolKeyTapTypesParenNotNine` and add the `LPRN_SFT` name to `tap_hold.h`; run it and watch it type `9` (PR #18's Shift-letter fallback).
4. Add the other seven names and the `switch` in `tap_character()`, with the remaining host tests. Run `bin/tap-hold-test`.
5. Rename `NUMBERS` to `SYMBOLS` and add the `LAYOUT` comment in `keymap.c`. Build.
6. Write the new `SYMBOLS` grid with the symbol-key names, and its drawing, in one commit. Build, run the grid check and the raw mod-tap check.
7. Set the four base outer keys to `XXXXXXX`. Build, run the grid check, `bin/tap-hold-test` and the clang-format check.
8. Update `docs/qmk-migration.md`.
9. Run the lefthook hooks once. Never add a disable comment to pass them.
10. Put the issue #19 draft from `## Follow-up issue` in the delivery account. Post it with `gh issue edit 19 --body-file` only after Etienne approves that exact text; it does not block the pull request.

## Risks

- **Overlapping symbol rolls**: after a pause, a symbol key held while a key on the other hand is pressed and released becomes its mod through Permissive Hold, so the first symbol is lost (`(` then `)` overlapped types only `)`). The base layer's mods work the same way. Accepted; tune later from a typing profile of this layer.
- **No Flow Tap for some symbols**: `~ + = /` never flow-tap, and the first symbol after the palm press never flow-taps. Same acceptance.
- **No auto-repeat for six keys**: holding `~ + & ( ) *` never repeats the symbol, and a quick tap-then-hold types it again with no mod. `=` and `/` repeat, and a quick tap-then-hold repeats them, as QMK does for the base letters.
- **Stacked pull request**: if #18 changes before it merges, this branch needs another rebase. When #18 merges, PR #20's base moves to `main`.
- **Keycode reuse**: a later edit that writes a raw `LCTL_T(DV_GRV)` elsewhere would type `~` there. The raw mod-tap check catches it in this change; nothing guards later edits beyond review.
- **Both palm keys (`MEDIA`)**: its transparent keys show `SYMBOLS` when the left palm is pressed first, so its outer home keys show `%` and `^`. Cosmetic.
- **Drawing drift**: the comment drawing and the `SYMBOLS` grid sit apart. Review checks they match.
- **No on-keyboard check in delivery**: agents cannot flash. Etienne flashes and checks before he approves the merge.

## Proof

Every check runs from the worktree root with `QMK_USERSPACE="$PWD"` and the ARM compiler `PATH` from Constraints. "The grid check" is `qmk c2json -kb keyboardio/model100 -km eirvandelden --no-cpp keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c`, read per layer and `LAYOUT` position (with `--no-cpp` the symbol-key names appear as written).

- Left palm + home row types `~ + & ( ! | ? ) = / *`, outer `%` `^` → check: the grid check lists layer 1 home row as `DV_PERC TILD_CTL PLUS_ALT AMPR_CMD LPRN_SFT DV_EXLM KC_TRNS KC_TRNS DV_QUES RPRN_SFT EQL_CMD SLSH_ALT ASTR_CTL DV_CIRC`; and `test/tap_hold/test_tap_hold.cpp` `SymbolKeysTapTheirSymbols`.
- Palm + `u` types `(`, not `9` → `test/tap_hold/test_tap_hold.cpp` `ShiftSymbolKeyTapTypesParenNotNine` (fails first, typing `9`, once step 3 adds the `LPRN_SFT` name and before step 4 adds its `case`).
- Home-row symbol keys hold the base layer's mods → `test/tap_hold/test_tap_hold.cpp` `SymbolKeysHoldTheirModifiers`.
- A symbol key never repeats its symbol; a lone long hold types nothing → `test/tap_hold/test_tap_hold.cpp` `FlowTappedSymbolKeySendsOneCharacterWhileHeld`, `SymbolKeyTapThenHoldDoesNotRepeat` and `SymbolKeyHeldAloneTypesNothing`.
- Left palm + top letter row types plain digits, outer `}` kept → check: the grid check lists layer 1 top letter row as `DV_RCBR DV_1 DV_2 DV_3 DV_4 DV_5 KC_TRNS KC_TRNS DV_6 DV_7 DV_8 DV_9 DV_0 KC_TRNS`.
- Left palm + bottom row types `` ` [ { | # | @ \ } ] $ ``, outer `]` kept → check: the grid check lists layer 1 bottom row as `DV_RBRC DV_GRV DV_LBRC DV_LCBR DV_PIPE DV_HASH KC_TRNS KC_TRNS DV_AT DV_BSLS DV_RCBR DV_RBRC DV_DLR KC_TRNS`.
- Right palm types no symbols; its outer home keys act as the F13 keys → check: the grid check lists every layer 2 top letter row key and every layer 2 outer key as `KC_TRNS`.
- Base outer keys → check: the grid check lists the four layer 0 outer top letter and bottom keys as `KC_NO`, `LPRN_F13` and `MINS_F13` on the outer home keys, and `TG(SYMBOLS)`, `MO(SYMBOLS)` in place.
- The keymap builds → check: `qmk compile -kb keyboardio/model100 -km eirvandelden` exits 0 with no multi-line-comment warning.
- The host tests pass → check: `bin/tap-hold-test`.
- The keymap stays formatted → check: `clang-format --dry-run --Werror` on `keymap.c`, `tap_hold.c` and `tap_hold.h`.
- PR #20 adds no parity or Chrysalis change → check: `git diff --stat origin/semicolon-space-key...HEAD` lists none of `bin/keymap-parity`, `lib/`, `test/keymap_parity/`, `test/test_helper.rb` or `Chrysalis*`; `gh pr view 20 --json baseRefName` prints `semicolon-space-key`.
- Invariant: each symbol key stores a basic tap key → check: `comm -12 <(grep -oE '_T\(DV_[A-Z0-9]+\)' keyboards/keyboardio/model100/keymaps/eirvandelden/tap_hold.h | grep -oE 'DV_[A-Z0-9]+' | sort -u) <(grep -oE '^#define DV_[A-Z0-9]+ +S\(' "$(qmk config -ro user.qmk_home | cut -d= -f2)/quantum/keymap_extras/keymap_dvorak.h" | grep -oE 'DV_[A-Z0-9]+' | sort -u)` prints nothing.
- Invariant: `keymap.c` writes no raw mod-tap that shares a symbol key's keycode → check: `grep -oE '[A-Z]+_T\(DV_[A-Z0-9_]+\)' keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c | grep -vE '_T\(DV_[A-Z]\)$'` prints nothing.
- Invariant: the symbol layer sends no `-` and no `_` → check: the grid check shows no `DV_MINS` or `DV_UNDS` on layer 1.
- Flow Tap terms of the symbol keys are as stated → `test/tap_hold/test_tap_hold.cpp` `FlowTapTermsOfSymbolKeys`.
- On the keyboard (Etienne, after `qmk flash -kb keyboardio/model100 -km eirvandelden`): each `SYMBOLS` row typed in a text field gives `}12345 67890`, `%~+&(! ?)=/*^`, and ``]`[{|# @\}]$``; palm + `a`/`o`/`e`/`u` held with a right-hand key gives Ctrl/Alt/Cmd/Shift; base outer keys type nothing except the two F13 keys; right palm + `c`, `r`, `'` type `c`, `r`, `'`; the top-right key locks `SYMBOLS`. Recorded as a delivery limitation until Etienne does it.

Per changed file, the unit tests expected:

- `test/tap_hold/test_tap_hold.cpp` (for `tap_hold.c`): `ShiftSymbolKeyTapTypesParenNotNine`, `SymbolKeysTapTheirSymbols` (eight keys tapped alone: `KC_GRV KC_RBRC KC_7 KC_9 KC_0 KC_RBRC KC_LBRC KC_8`, Shift on the six shifted ones only), `SymbolKeysHoldTheirModifiers` (`LCTL LALT LGUI LSFT LSFT LGUI LALT LCTL`), `SymbolKeyWithSameHandKeyTypesSymbol` (Chordal Hold), `SymbolRollWithNestedKeyTypesSymbols` (roll rule), `ParenPairOverlapAfterPauseShifts` (pins the accepted Permissive Hold result), `FlowTappedSymbolKeySendsOneCharacterWhileHeld` (`AMPR_CMD`), `SymbolKeyTapThenHoldDoesNotRepeat` (`AMPR_CMD`), `SymbolKeyHeldAloneTypesNothing` (`LPRN_SFT`, no Retro Tapping), `FlowTapTermsOfSymbolKeys` (`LPRN_SFT` 150, `AMPR_CMD` 200, `TILD_CTL` and `EQL_CMD` 0, after a letter), `SymbolExpressionFastTypesSymbols` (`(1*2)` fast), `DigitsAndMinusFastNeverTriggerF13` (replaces `DigitsFastNeverTriggerModsOrF13`: plain `KC_1` `KC_0`, `MINS_F13`, `KC_5`), `ProcessRecordPassesOtherKeysThrough` extended with `DV_EXLM`, `DV_1`, `EQL_CMD`, `SLSH_ALT` and a held symbol key.
- `keymap.c`: none; configuration has no tests. Its grid is checked by the grid check.

Test setup: the existing host harness (`test/tap_hold/test_keymap.c`, `KeymapKey` positions per test; left hand rows 0–1, right hand rows 2–3). No new fixtures.

## Follow-up issue

Issue #19, created 2026-12-18. Draft of its new text; posted only after Etienne approves this exact text (accepting this plan is not that approval).

Title: Pick jobs for the four empty base-layer outer keys

````markdown
#16 moves the symbols to the left palm layer. On top of #18 it empties four base-layer outer keys that typed symbols: `{` and `[` on the left (top letter row and bottom row) and `=` and `\` on the right (top letter row and bottom row). The two outer home keys stay #18's F13 keys: tap `(` or `-`, hold F13. The four keys send nothing (`XXXXXXX`) until Etienne picks their jobs.

No bracket goes back on them: that clashes with the symbol layer in Etienne's mental model.

## Ideas so far

- **Hyper on hold, Esc on tap** (`HYPR_T(KC_ESC)`): Cmd+Ctrl+Alt+Shift, a modifier no app uses. Sol could open apps with Hyper + a letter. Bind it by pressing the keys in Sol's shortcut field, not by typing the letter, because the Mac does Dvorak in software. Not checked yet: whether Sol binds a hotkey per app. Raycast, Hammerspoon or Keyboard Maestro can.
- **Meh on hold** (Ctrl+Alt+Shift): a second shortcut family, for example window tiling. Its tap key is still open.
- **Caps Word**: capitals until the word ends. Needs the Dvorak rule in `docs/qmk-migration.md` ("Caps Word").
- **Repeat Key** (`QK_REP`): sends the last key again. Saves a same-finger double tap on `ll`, `ss` and `ee`.
- **Undo and redo**: Cmd+Z and Cmd+Shift+Z, one key each.

Hold-then-press keys (Hyper, Meh) suit these pinky stretches: speed matters less for them than for a symbol.

Related, outside these four keys: the left inner middle key sends Cmd+Space for Spotlight. Sol replaces Spotlight, so that key could open Sol if Sol's hotkey differs.

Done when each of the four keys has a job, or is left empty on purpose, and the keymap builds.
````

---
Domain skills applied: software-design (three architects, alternatives), glossary (terms in Domain terms; written at acceptance, merged in the rebase), diagrams, sync (rebase onto the named base).

## Critique

### Round 1 (Claude, claude -p --model opus; critique of the plan accepted on 2026-12-18 for PR #20's first delivery, so its step and line numbers refer to that version)

- Invariants named two removed mod-taps; `NAVIGATION` row 1 also loses `LCTL_T(DV_GRV)` → fixed (the invariant names all three)
- Proposed outcome claimed one home per symbol, but Shift + number row and the kept outer `}` `]` remain → fixed (the outcome names both kept copies)
- The follow-up issue was not in the order of work and its approved text was not in the plan → fixed (step 0 and a `## Follow-up issue` section with the approved text)
- Step 2 added the grid drawing before step 3 wrote the grid → fixed (the drawing moves into step 3's commit)
- The line 112 edit would overwrite the Kaleidoscope Contents cell → fixed (only the QMK column changes; the new contents go in the sentence under the table)
- The `LAYOUT` comment skipped row 0 and misplaced the row 1 inner keys → fixed (the comment covers row 0 and names the LED and Any keys)
- The mod-tap invariant check was a manual read → fixed (a `comm` of mod-tap tap keys against the shifted `DV_*` names in `keymap_dvorak.h`)
- The parity-removed check skipped `docs/` → fixed (the search covers everything except `docs/changes/` and passes after the docs step)
- Line 317 of the guide still says "numbers" → fixed (listed as left on purpose: it records pull request #12's checks)
- The pinned QMK commit differs from the checkout's HEAD → fixed (Integration points names `d2ffda2765` and what it adds)

### Round 2 (Claude, claude -p --model opus; critique of this version)

- The order of work added `case TILD_CTL` before clearing `NAVIGATION`'s `LCTL_T(DV_GRV)`, so right palm + `'` would type `~` for two commits → fixed (clearing `NAVIGATION` is now step 2, before any symbol key; the raw mod-tap check runs after it; the invariant names `TILD_CTL`)
- The rebase step did not say what happens to each first-delivery commit, so clean hunks could survive silently → fixed (step 1 names each commit kept or dropped, drops the layer commits in the todo, and ends with a `git diff origin/semicolon-space-key` check that prints nothing)
- The layer table's Contents cell was said to describe Kaleidoscope, but #18 rewrote it for its QMK layer → fixed (row 1's Contents cell is rewritten for the symbol layer)
- The docs keep the fast `10-5` claim while its only test was replaced → fixed (`DigitsAndMinusFastNeverTriggerF13` keeps the `10-5` case with plain digits; `SymbolExpressionFastTypesSymbols` is added beside it)
- `docs/qmk-migration.md` line 143 says every dual-use key taps a basic keycode, which no longer tells the whole story → fixed (line 143 is in Files that change)
- The glossary step said #18 has five terms; it has six → fixed (step 1 and Domain terms list all six, with Leader and Typing profile)
- Round 1 belongs to the replaced plan, and the QMK pin was no longer named → fixed (Round 1 is labelled; Integration points names `d2ffda2765`; this round is Round 2)
- The plan called the `(` tap a latent bug in #18, and said its test fails on #18, where `LPRN_SFT` does not exist → fixed (described as new behaviour; the test fails, typing `9`, after step 3 adds the name)
- The duplicate-keycode invariant claimed the `switch` guards all ten symbol keys; `EQL_CMD` and `SLSH_ALT` are not `case` labels → fixed (the invariant limits the `switch` to eight keys and names `SymbolKeysTapTheirSymbols` for the other two)
- The Flow Tap claim said QMK ignores only `MO()` releases → fixed (the claim names the releases of modifiers, `MO`, `TT` and one-shot keys, `action_tapping.c:1011-1025`)
- The force push came before the base change, so open PR #20 would show all of #18 → fixed (step 1 marks PR #20 as a draft and sets its base before the push)
