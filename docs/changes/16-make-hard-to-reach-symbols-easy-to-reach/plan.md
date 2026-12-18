# Plan: Make hard-to-reach symbols easy to reach

Author: Etienne van Delden de la Haije. Status: accepted (2026-12-18). Type: feature. Delivery: autonomous. Codex: no.

## Problem

Many symbols are slow to type on the Model 100. The typing profile of 2026-12-10 (old layout = the current keymap, mods on row 1) measured the time from the previous key press to the symbol. Letters take a median of 121 ms. These symbols take far longer:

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

## Proposed outcome

Holding the left palm key gives every commonly used programming symbol within one row of the home row, with the busiest symbols on the home row itself. Digits stay on row 1 of that layer, so the layer still reads like a number row with its shifted symbols nearby. The old copies on the base outer keys and on the right palm layer are gone, so the new habit forms. Two copies stay on purpose: Shift + the base number row still types `! @ # $ % ^ & * ( )`, and `}` `]` keep their old outer keys on the symbol layer.

The left palm layer, as agreed:

```
base letters:  '  ,  .  p  y  |  f  g  c  r  l

 row 1    }  |  1  2  3  4  5  |  6  7  8  9  0  |
 home     %  |  ~  +  &  (  !  |  ?  )  =  /  *  |  ^
 row 3    ]  |  `  [  {  |  #  |  @  \  }  ]  $  |

row 1 mod-taps (as today): Ctl Alt Cmd Sft . | . Sft Cmd Alt Ctl
```

## Affected users and systems

- Etienne, typing on the Model 100 with macOS set to Dvorak in software.
- `keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c`: the base, left palm and right palm layers.
- `bin/keymap-parity` and its Ruby library and tests: removed.
- `docs/qmk-migration.md`: its layer description and parity text.
- A new GitHub issue for the five emptied base outer keys.

## Constraints

- The Mac does Dvorak in software: every key uses the `DV_*` names from QMK's `keymap_dvorak.h`.
- Mod-tap tap keys must be basic keycodes. The row 1 digit mod-taps stay as they are; the symbols are plain keys.
- The tap-hold rules in `tap_hold.c` (Chordal Hold, Flow Tap, Permissive Hold, the same-hand roll rule) stay unchanged.
- QMK builds against the pinned checkout at `user.qmk_home`. Run `qmk` from the worktree root with `QMK_USERSPACE="$PWD"`: QMK searches the current directory's `qmk.json` and `QMK_USERSPACE` before `user.overlay_dir` (`qmk_userspace_paths()` in `lib/python/qmk/userspace.py`), so the global QMK config is never changed. The build needs the keg-only ARM compiler on `PATH`: `export PATH=/opt/homebrew/opt/arm-none-eabi-gcc@8/bin:/opt/homebrew/opt/arm-none-eabi-binutils/bin:$PATH`.
- Approved permissions: none needed. No dependency, system tool, migration or deploy file changes. Flashing the keyboard is Etienne's manual step.
- The Chrysalis JSON and the `Model100/` sketch stay; #13 removes them.

## In scope

- The left palm layer grid above, replacing today's shifted-number home row.
- Clearing `=` `/` `` ` `` `_` `|` `]` `)` `}` from the right palm layer; the cleared keys show the base key, so `c`, `r` and the `` ` `` key keep Cmd, Alt and Ctrl on hold.
- Renaming the layer `NUMBERS` to `SYMBOLS`, with a comment in `keymap.c` that explains how to read `LAYOUT` and draws the symbol grid.
- Base outer keys `{` `(` `[` `=` `\` send nothing; `-` stays.
- Removing the keymap-parity tool, its library and tests.
- Updating `docs/qmk-migration.md`.
- Creating the follow-up issue for the five emptied base outer keys.

## Out of scope

- New jobs for the five emptied base outer keys (the follow-up issue).
- `-` and `_`: they stay on base only.
- The eight base-row symbols `'` `,` `.` `;` `"` `<` `>` `:`.
- The base number row, letters, mods, thumb keys, inner keys and the media layer.
- Tap-hold timing and `tap_hold.c`.
- The Spotlight key and Sol.
- Removing Chrysalis files or the Kaleidoscope sketch (#13).
- The 30 ms event batching (#17).
- Reading the raw typing-profile log: it is a key log and stays out of this work.

## Acceptance criteria

- Left palm + home row `a o e u i | d h t n s` types `~ + & ( ! | ? ) = / *`: palm + `u` types `(`, palm + `h` types `)`, palm + `t` types `=`, palm + `n` types `/`, palm + `d` types `?`.
- Left palm + row 3 `; q j k x | b m w v z` types `` ` [ { | # | @ \ } ] $ ``: palm + `j` types `{`, palm + `b` types `@`, palm + `z` types `$`.
- Left palm + the left outer home key types `%`; left palm + the right outer home key types `^`.
- Left palm + the left outer row 1 key still types `}`, and the left outer row 3 key still types `]`.
- Holding the left palm key and the base `.` key types `3`; holding that key longer acts as Cmd, as today.
- Holding the right palm key and pressing the base `c` key types `c` (Cmd on hold), not `=`; the base `r` key types `r` (Alt on hold), not `/`.
- Pressing the base layer's left outer home key types nothing (it typed `(` before).
- Pressing the base layer's right outer home key still types `-`.
- `bin/keymap-parity` no longer exists, and the remaining host tests still pass.
- The keymap builds with `qmk compile -kb keyboardio/model100 -km eirvandelden`.

## Flagged concerns

None.

## Decisions

- Type: feature — the change alters what the keyboard types, so it gets the full interview.
- Digits stay together on one row — it matches the number row on other keyboards.
- Move all programming symbols Etienne commonly needs, not only the slow ones in the profile — one coherent place for symbols.
- The layer holds 22 symbols: `` ` `` `~` `!` `@` `#` `$` `%` `^` `&` `*` `(` `)` `=` `+` `[` `]` `{` `}` `\` `|` `/` `?`. The eight base-row symbols `'` `,` `.` `;` `"` `<` `>` `:` stay where they are only — fewer keys to fill.
- `-` and `_` stay on the base layer only (Dvorak's `-` key, Shift + `-` for `_`), never on the symbol layer — Etienne would never reach for them there; the habit is ingrained.
- `@` `#` `$` stay on the main rows, and `%` `^` go to the outer keys (C3b) — Etienne picked this over demoting `@` and `$`.
- The final grid is C4 with `&` and `*` swapped: `&` on the left middle finger, `*` on the right pinky — Etienne's pick after seeing both drawn.
- Clear `` ` `` `_` `|` `]` `)` `}` from the right palm layer (NAVIGATION) too; the `` ` `` key keeps Ctrl on hold — one home per symbol everywhere.
- Keep `}` and `]` on the left palm layer's row 1 and row 3 outer keys, as today — the old habit still works beside the new row 3 spots.
- Remove `bin/keymap-parity`, `lib/keymap_parity*` and their tests in this change — the tool compares against a Chrysalis layout the keymap no longer matches, so it would only report noise.
- The base layer's outer bracket keys `{` `(` `[` get no bracket or parenthesis — another bracket there conflicts with Etienne's mental model.
- The five base outer keys `{` `(` `[` (left) and `=` `\` (right) send nothing (`XXXXXXX`) in this change; `-` stays. Their new jobs go in a new GitHub issue with the ideas discussed — Etienne decides later.
- Create that follow-up issue with the text Etienne approved on 2026-12-11, right after the plan is accepted — Etienne asked for it.
- Delivery: autonomous, without Codex — Etienne's pick; a fresh Claude critiques the plan and Claude alone reviews the code.
- Design: rename `NUMBERS` to `SYMBOLS`, cleared right-palm keys transparent (they keep Cmd, Alt and Ctrl on hold), and a drawing of the symbol grid in a `keymap.c` comment — Etienne picked the clearest design over the smallest diff and over the hybrid without the drawing.
- Accept the fast digit-roll risk; no extra test or tuning in this change — it already happens today and needs real typing to judge.
- Digits 1–0 stay on the left palm layer's row 1, with today's mod-taps (Ctrl, Alt, Cmd, Shift) — Etienne picked this variant (C2) over digits on the home row after seeing both drawn.
- The busiest symbols go on the left palm layer's home row, the rest on row 3 and the rarest on the outer keys — shortest reach for the symbols used most.
- `( ) = / ? + ~` are the symbols Etienne uses most; they get the strongest keys.
- `=` and `/` move to the left palm layer, on `t` and `n` (home row, same columns as `c` and `r`); right palm + `c` and `r` no longer give them — one home per symbol, and Etienne is willing to relearn.

## Open questions

None.

## Design

### Domain terms

No `GLOSSARY.md` exists in this repository. Terms used in this plan:

- **Symbol layer** (`SYMBOLS` in code, `NUMBERS` before): the layer held by the left palm key, or locked by the top-right key. It holds the digits with their mod-taps and the 22 symbols.
- **Outer key**: the first or last key of rows 1–3 on either half.
- **Cleared key**: a key that loses its symbol. On an upper layer it becomes `_______` and shows the base key; on the base layer it becomes `XXXXXXX` and sends nothing.

### Diagrams

```mermaid
stateDiagram-v2
    BASE --> SYMBOLS : hold left palm / TG top-right
    BASE --> NAVIGATION : hold right palm
    SYMBOLS --> MEDIA : hold right palm
    NAVIGATION --> MEDIA : hold left palm
```

Before (left palm layer today):

```
 row 1    }  |  1  2  3  4  5  |  6  7  8  9  0  |
 home     )  |  !  @  #  $  %  |  ^  &  *  (  )  |
 row 3    ]  |  (transparent: base letters)        |
```

After: the grid in Proposed outcome.

### Signatures

`keymap.c` after the change (only `MEDIA` is untouched):

```c
// BASE is always on. Hold the left palm key for SYMBOLS (the top-right key
// locks it), the right palm key for NAVIGATION, and both for MEDIA.
enum layers { BASE,
              SYMBOLS,
              NAVIGATION,
              MEDIA };

// LAYOUT order, left to right. Row 0 (number row): left outer key, five left,
// five right, right outer key. Rows 1-3: left outer key, five left keys (pinky
// to index stretch), two inner keys, five right keys (index stretch to pinky),
// right outer key. The row 1 inner keys are the LED and Any keys, which sit
// higher on the board. Last row: eight thumb keys, alternating left and right,
// then the left and right palm keys.
// _______ shows the key of the layer below; XXXXXXX sends nothing.
//
// SYMBOLS (digits keep the base layer's dual-use modifiers):
//   row 1   }   1 2 3 4 5   6 7 8 9 0
//   home    %   ~ + & ( !   ? ) = / *   ^
//   row 3   ]   ` [ { | #   @ \ } ] $

    [BASE] = LAYOUT(
    XXXXXXX        , DV_1           , DV_2           , DV_3           , DV_4           , DV_5           , DV_6           , DV_7           , DV_8           , DV_9           , DV_0           , TG(SYMBOLS)    ,
    XXXXXXX        , LCTL_T(DV_QUOT), LALT_T(DV_COMM), LGUI_T(DV_DOT) , LSFT_T(DV_P)   , DV_Y           , RM_NEXT        , KC_MPRV        , DV_F           , LSFT_T(DV_G)   , LGUI_T(DV_C)   , LALT_T(DV_R)   , LCTL_T(DV_L)   , XXXXXXX        ,
    XXXXXXX        , DV_A           , DV_O           , DV_E           , DV_U           , DV_I           , LGUI(KC_SPC)   , KC_MPLY        , DV_D           , DV_H           , DV_T           , DV_N           , DV_S           , DV_MINS        ,
    XXXXXXX        , DV_SCLN        , DV_Q           , DV_J           , DV_K           , DV_X           , LCTL(DV_S)     , KC_MNXT        , DV_B           , DV_M           , DV_W           , DV_V           , DV_Z           , XXXXXXX        ,
    KC_ESC         , KC_BSPC        , KC_ENT         , KC_SPC         , KC_TAB         , KC_DEL         , KC_LSFT        , KC_RSFT        , MO(SYMBOLS)    , MO(NAVIGATION)
  ), [SYMBOLS] = LAYOUT(
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        ,
    DV_RCBR        , LCTL_T(DV_1)   , LALT_T(DV_2)   , LGUI_T(DV_3)   , LSFT_T(DV_4)   , DV_5           , _______        , _______        , DV_6           , LSFT_T(DV_7)   , LGUI_T(DV_8)   , LALT_T(DV_9)   , LCTL_T(DV_0)   , _______        ,
    DV_PERC        , DV_TILD        , DV_PLUS        , DV_AMPR        , DV_LPRN        , DV_EXLM        , _______        , _______        , DV_QUES        , DV_RPRN        , DV_EQL         , DV_SLSH        , DV_ASTR        , DV_CIRC        ,
    DV_RBRC        , DV_GRV         , DV_LBRC        , DV_LCBR        , DV_PIPE        , DV_HASH        , _______        , _______        , DV_AT          , DV_BSLS        , DV_RCBR        , DV_RBRC        , DV_DLR         , _______        ,
    _______        , _______        , _______        , _______        , KC_BSPC        , _______        , _______        , _______        , _______        , MO(MEDIA)
  ), [NAVIGATION] = LAYOUT(
    _______        , ... row 0 unchanged (all _______)
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        ,
    _______        , KC_LCTL        , KC_LALT        , KC_LGUI        , KC_LSFT        , _______        , _______        , _______        , KC_CAPS        , KC_LEFT        , KC_DOWN        , KC_UP          , KC_RGHT        , _______        ,
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , KC_INS         , KC_HOME        , KC_PGDN        , KC_PGUP        , KC_END         , _______        ,
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , MO(MEDIA)      , _______
  ), [MEDIA] = ... unchanged
```

What each cleared key sends:

| Key | Before | After | Sends now |
|---|---|---|---|
| NAVIGATION left pinky, row 1 | `LCTL_T(DV_GRV)` | `_______` | Ctrl on hold, `'` on tap |
| NAVIGATION right middle, row 1 | `LGUI_T(DV_EQL)` | `_______` | Cmd on hold, `c` on tap |
| NAVIGATION right ring, row 1 | `LALT_T(DV_SLSH)` | `_______` | Alt on hold, `r` on tap |
| NAVIGATION outer-L, rows 1–3 | `]` `)` `}` | `_______` | nothing (base is `XXXXXXX`) |
| NAVIGATION outer-R, home | `_` | `_______` | `-` |
| NAVIGATION outer-R, row 3 | `\|` | `_______` | nothing |
| BASE outer `{` `(` `[` `=` `\` | symbols | `XXXXXXX` | nothing |
| SYMBOLS outer-R, rows 1 and 3 | `_______` | `_______` | nothing |

Not checked: no Ruby or Steep in this change; `keymap.c` is C configuration.

### Complexity

Not affected: a key lookup stays one read from a fixed table.

### Invariants

- Every mod-tap's tap key is a basic keycode. The change adds no mod-tap and removes three from `NAVIGATION` row 1 (`LCTL_T(DV_GRV)`, `LGUI_T(DV_EQL)`, `LALT_T(DV_SLSH)`). The compiler does not catch a shifted tap key; the grid check below does.
- The symbol layer sends no `-` and no `_`. Enforced by the grid; checked by the grid check.
- Every symbol uses a `DV_*` name, because the Mac does Dvorak in software.
- No `//` comment line ends in `\` (it would join the next line). Checked by the compile.
- Layer order stays `BASE`=0, `SYMBOLS`=1, `NAVIGATION`=2, `MEDIA`=3; `tap_hold.c` reads no layer.

### Alternatives

- **Smallest diff (rejected)**: keep the name `NUMBERS`, set cleared NAVIGATION keys to `XXXXXXX` and the `` ` `` key to `KC_LCTL`. Rejected: `c` and `r` on the right palm layer would lose Cmd and Alt on hold, and `NUMBERS` misnames a layer of symbols.
- **Hybrid without the grid picture (rejected)**: as chosen, minus the drawing in `keymap.c`. Rejected by Etienne: the picture next to the code helps relearning, worth keeping two copies in step.
- **Chosen (clearest)**: rename to `SYMBOLS`, upper-layer cleared keys transparent like their neighbours, base cleared keys `XXXXXXX`, a comment on how to read `LAYOUT`, and a drawing of the symbol grid in `keymap.c`. The drawing and the `SYMBOLS` grid change together; the grid check below catches a drifted grid, review catches a drifted drawing.

## Follow-up issue

Created by the accepting session before `commit-plan`, with this text, which Etienne approved on 2026-12-11. Issue number: #19 (created 2026-12-18).

Title: Pick jobs for the five empty base-layer outer keys

````markdown
#16 moves the symbols to the left palm layer. It also empties five base-layer outer keys that typed symbols: `{` `(` `[` on the left (row 1, home row, row 3) and `=` `\` on the right (row 1, row 3). `-` on the right home row stays. The five keys send nothing (`XXXXXXX`) until Etienne picks their jobs.

No bracket or parenthesis goes back on them: that clashes with the symbol layer in Etienne's mental model.

## Ideas so far

- **Hyper on hold, Esc on tap** (`HYPR_T(KC_ESC)`): Cmd+Ctrl+Alt+Shift, a modifier no app uses. Sol could open apps with Hyper + a letter. Bind it by pressing the keys in Sol's shortcut field, not by typing the letter, because the Mac does Dvorak in software. Not checked yet: whether Sol binds a hotkey per app. Raycast, Hammerspoon or Keyboard Maestro can.
- **Meh on hold** (Ctrl+Alt+Shift): a second shortcut family, for example window tiling. Its tap key is still open.
- **Caps Word**: capitals until the word ends. Needs the Dvorak rule in `docs/qmk-migration.md` ("Caps Word").
- **Repeat Key** (`QK_REP`): sends the last key again. Saves a same-finger double tap on `ll`, `ss` and `ee`.
- **Undo and redo**: Cmd+Z and Cmd+Shift+Z, one key each.

Hold-then-press keys (Hyper, Meh) suit these pinky stretches: speed matters less for them than for a symbol.

Related, outside these five keys: the left inner middle key sends Cmd+Space for Spotlight. Sol replaces Spotlight, so that key could open Sol if Sol's hotkey differs.

Done when each of the five keys has a job, or is left empty on purpose, and the keymap builds.
````

## Design decisions

None beyond `## Decisions`. The architects' smaller design (keep `NUMBERS`, cleared right-palm keys send nothing) was shown and rejected by Etienne; no step contradicts a decision.

## Integration points

- QMK at `user.qmk_home`, `eirvandelden/qmk_firmware` at `d2ffda2765`: the pinned commit `2c74538` plus one commit that only adds a `lefthook.yml`. Used: `keymap_dvorak.h` names, `LAYOUT()` order, `qmk compile`, `qmk c2json`.
- `tap_hold.c` reads keycodes, not layers; it needs no change. The row 1 digit mod-taps it treats (Shift keys out of Flow Tap) stay.
- GitHub: one new issue on `eirvandelden/keyboardio-config` for the emptied base outer keys.

## Files that change

- `keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c` — rename `NUMBERS` to `SYMBOLS`, the two comment blocks, the `BASE`, `SYMBOLS` and `NAVIGATION` grids as in `### Signatures`, all at 15-character columns. `MEDIA` stays as it is.
- `bin/keymap-parity`, `lib/keymap_parity.rb`, `lib/keymap_parity/chrysalis_layout.rb`, `lib/keymap_parity/comparison.rb`, `lib/keymap_parity/qmk_keymap.rb`, `lib/keymap_parity/qmk_names.rb`, `test/keymap_parity/` (three tests, two fixtures), `test/test_helper.rb` — deleted. Only the parity tests load `test_helper.rb`; no Gemfile or Rakefile refers to them.
- `docs/qmk-migration.md`:
  - Line 5: replace the parity sentence. The keymap differs from the Chrysalis JSON on purpose since #16; that JSON is now only the way back to Kaleidoscope. Update the "updated" date.
  - Layer table (line 112): only the QMK column changes, to `SYMBOLS` (1); the Contents cell describes Kaleidoscope layer 1 and stays. One sentence under the table: since #16 the QMK `SYMBOLS` layer holds digits with mods on the top letter row and symbols on the home and bottom rows, so the QMK layers differ from Chrysalis.
  - Lines 147–149: drop the parity text. Add a short "Symbol layer" paragraph: what moved there, which base and navigation keys were cleared and what they send now, and a pointer to the drawing in `keymap.c`.
  - Lines 165 and 215: "numbers layer" becomes "symbol layer". Line 215 drops "`LGUI_T(DV_EQL)` on the navigation layer" and the parity sentence.
  - Line 219: "seven dual-use keys" becomes "six".
  - Line 317 ("not the numbers and navigation layer ones") stays: it records what was checked in pull request #12.

## Order of work

No criterion needs an automated test: the keymap is configuration, and the parity tool is removed, not changed. Each step is one commit. Run the build check after each keymap step.

0. Done by the accepting session, before `commit-plan`: create the follow-up issue with `gh issue create` and the text in `## Follow-up issue`, then record its number there.
1. Remove the parity tool, its library, its tests and `test/test_helper.rb`. The parity-removed check passes after step 6, when the docs no longer name the tool.
2. Rename `NUMBERS` to `SYMBOLS` and add the layer comment and the `LAYOUT` comment in `keymap.c`. Build.
3. Write the new `SYMBOLS` grid and its drawing in the `LAYOUT` comment, in one commit. Build.
4. Make the cleared `NAVIGATION` keys transparent. Build.
5. Set the five base outer keys to `XXXXXXX`. Build, run the grid check, `bin/tap-hold-test`, and the clang-format check.
6. Update `docs/qmk-migration.md`.
7. Run the lefthook hooks once. Never add a disable comment to pass them.

## Risks

- **Fast digit rolls**: a row 1 digit mod-tap followed quickly by an opposite-hand symbol (`1)`, `0+`) can settle as a modifier chord through Permissive Hold; Flow Tap skips digits. This happens today too; more symbols now sit near the digits. Etienne's on-keyboard check covers it; tuning stays out of scope.
- **Both palm keys (`MEDIA`)**: its transparent keys show `SYMBOLS` when the left palm is pressed first, so its outer home keys now show `%` and `^`. Cosmetic.
- **Drawing drift**: the comment drawing and the `SYMBOLS` grid sit about 20 lines apart. Review checks they match.
- **No automated keymap check remains** after the parity tool goes. The grid check covers this change; nothing guards later edits.
- **The way back**: importing the Chrysalis JSON restores the old Kaleidoscope layout, not this one. The docs say so.
- **No on-keyboard check in delivery**: agents cannot flash. Etienne flashes and checks before he approves the merge.

## Proof

Every check runs from the worktree root with `QMK_USERSPACE="$PWD"` and the ARM compiler `PATH` from `## Constraints`. "The grid check" is: `qmk c2json -kb keyboardio/model100 -km eirvandelden --no-cpp keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c`, read per layer and `LAYOUT` position.

- Left palm + home row types `~ + & ( ! | ? ) = / *`, outer keys `%` `^` → check: the grid check lists layer 1 home row as `DV_PERC DV_TILD DV_PLUS DV_AMPR DV_LPRN DV_EXLM KC_TRNS KC_TRNS DV_QUES DV_RPRN DV_EQL DV_SLSH DV_ASTR DV_CIRC`.
- Left palm + row 3 types `` ` [ { | # | @ \ } ] $ ``, outer `]` kept → check: the grid check lists layer 1 row 3 as `DV_RBRC DV_GRV DV_LBRC DV_LCBR DV_PIPE DV_HASH KC_TRNS KC_TRNS DV_AT DV_BSLS DV_RCBR DV_RBRC DV_DLR KC_TRNS`.
- Left palm + `.` types `3` and holds as Cmd; outer `}` kept → check: the grid check lists layer 1 row 1 unchanged from today (`DV_RCBR`, `LCTL_T(DV_1)` … `LCTL_T(DV_0)`).
- Right palm + `c` types `c` and holds as Cmd; right palm + `r` types `r` and holds as Alt → check: the grid check lists every layer 2 row 1 key and every layer 2 outer key as `KC_TRNS`.
- The base left outer home key types nothing; the right outer home key still types `-` → check: the grid check lists the five layer 0 outer keys as `KC_NO`, `DV_MINS` on the right home outer key, and `TG(SYMBOLS)`, `MO(SYMBOLS)` in place.
- `bin/keymap-parity` no longer exists → check: `test ! -e bin/keymap-parity && test ! -e lib/keymap_parity.rb && test ! -e test/test_helper.rb`, and `grep -rnE 'keymap[-_]parity' --exclude-dir=.git --exclude-dir=changes .` prints nothing (this covers `docs/qmk-migration.md` too).
- The remaining host tests still pass → check: `bin/tap-hold-test`.
- The keymap builds → check: `qmk compile -kb keyboardio/model100 -km eirvandelden` exits 0 with no multi-line-comment warning.
- The keymap stays formatted → check: `clang-format --dry-run --Werror keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c`.
- Invariant: every mod-tap's tap key is a basic keycode, enforced by the grid → check: `comm -12 <(qmk c2json -kb keyboardio/model100 -km eirvandelden --no-cpp keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c | grep -oE '[A-Z]+_T\(DV_[A-Z0-9]+\)' | grep -oE 'DV_[A-Z0-9]+' | sort -u) <(grep -oE '^#define DV_[A-Z0-9]+ +S\(' "$(qmk config -ro user.qmk_home | cut -d= -f2)/quantum/keymap_extras/keymap_dvorak.h" | grep -oE 'DV_[A-Z0-9]+' | sort -u)` prints nothing.
- Invariant: the symbol layer sends no `-` and no `_`, enforced by the grid → check: the grid check shows no `DV_MINS` or `DV_UNDS` on layer 1.
- On the keyboard (Etienne, after `qmk flash -kb keyboardio/model100 -km eirvandelden`): each `SYMBOLS` row typed in a text field gives `}12345 67890`, `%~+&(! ?)=/*^`, and ``]`[{|# @\}]$``; base outer keys type nothing except `-`; right palm + `c`, `r`, `'` hold as Cmd, Alt, Ctrl; the top-right key locks `SYMBOLS`. Recorded as a delivery limitation until Etienne does it.

Per changed file, the unit tests expected:
- `keymap.c`: none; configuration has no tests.
- Removed parity files: none; their tests go with them.

Test setup: none; the checks run QMK's own tools against the worktree.

---
Domain skills applied: software-design (architects, alternatives), glossary (no glossary file; terms listed in the plan), diagrams.

## Critique

### Round 1 (Claude, claude -p --model opus)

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
