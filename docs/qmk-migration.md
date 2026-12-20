# Switching the Model 100 to QMK

This guide covers three things: how to put QMK on the Model 100, how to carry the current Chrysalis layout over, and which QMK features are worth opting into.

Written 2026-09-25, updated 2026-12-18. The keymap in `keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c` was first flashed on 2026-10-02 and kept on 2026-10-05: it is the firmware on the keyboard. It no longer follows the Chrysalis layout: the parity tool and the Chrysalis files are removed, and the keymap is the one copy.

## Where QMK support stands

- Pull request: [qmk/qmk_firmware#26397](https://github.com/qmk/qmk_firmware/pull/26397), "[Keyboard] Add Keyboardio Model 100", by Daniel Shields (`shieldsd`).
- State on 2026-09-25: open, approved by a QMK collaborator (`drashna`), targets `master`, last updated 2026-08-16. Not merged yet.
- The author reports daily-driving it on their own Model 100 ([forum post](https://community.keyboard.io/t/trying-to-reach-the-support-line-at-support-keyboard-io/13875/12)).
- Until it merges, the keyboard only exists on the branch `keyboardio-model100-pr` of `shieldsd/qmk_firmware`.

What the port supports, from its readme:

- The full 64-key matrix over the same I2C protocol as Kaleidoscope.
- Mouse keys, media keys, per-key RGB (`rgb_matrix`) on both halves.
- Settings in flash-emulated EEPROM.

What it does not support:

- Mouse warping (`Key_mouseWarp*`). QMK has no absolute mouse positioning. My live layout does not use it.
- Software entry into the bootloader via `QK_BOOT` is not reliable. Holding `Prog` while plugging in is.
- LED gamma correction and the fast batch LED update.

The bootloader (Keyboardio's DAPBoot) stays untouched. QMK is flashed after it, at `0x08002000`, the same way Kaleidoscope is. The readme states the Model 100 is very hard to brick short of overwriting that bootloader, so going back to Kaleidoscope stays possible.

## What I lose by leaving Kaleidoscope

- Chrysalis. It speaks Kaleidoscope's Focus protocol, which QMK does not implement. The keymap moves into a C file in this repository.
- My opposite-hands change to Qukeys ([keyboardio/Kaleidoscope#1539](https://github.com/keyboardio/Kaleidoscope/pull/1539)) and the fork that carries it. QMK has the same behaviour built in as Chordal Hold. See below.
- The availability light plugin. It is shelved and not flashed, so nothing is lost today. QMK's Raw HID could carry the same idea later.

## Step 1: prepare a way back

Do this before flashing QMK.

1. Build the current Kaleidoscope firmware and keep the `.bin` outside this repository. Build it from commit `1ee038c` of this repository (the last one before the availability light, which was never flashed), against my fork at `~/Developer/Kaleidoscope`, in the Arduino IDE. It was built on 2026-10-02 with the `arduino-cli` that comes with the Arduino IDE (`keyboardio:gd32` 1.99.9, whose `Kaleidoscope` and `Kaleidoscope-Qukeys` libraries link to the fork) and kept as `~/Documents/keyboardio/model100-kaleidoscope-1ee038c.bin` (SHA-256 `c6d9e223bac5d8d183056e1691886d66d6a6c2b95a57fbef0075c8e17874ebd1`). It contains the opposite-hands rule and no availability light.
2. The Chrysalis layout export and the parity tool are gone from this repository (the QMK keymap is the one copy). If you go back, the keyboard needs a layout in Chrysalis again: export one from a Kaleidoscope build, or rebuild it from `keymap.c`.
3. Expect the saved settings area to be overwritten. QMK and Kaleidoscope both keep settings in the same flash.

Going back (not tried yet): hold `Prog`, plug in, and flash the kept `.bin` with `dfu-util -d 3496:0005 -a 0 -R -D ~/Documents/keyboardio/model100-kaleidoscope-1ee038c.bin` (the command QMK runs in step 4), or upload from the Arduino IDE as before. Then set the layout up in Chrysalis again, because QMK overwrote the settings area.

## Step 2: install the QMK tools

- Homebrew refuses formulas from a tap it does not trust. The QMK formula comes from `qmk/qmk` and needs compilers from `osx-cross/arm` and `osx-cross/avr`. Trust all three first: `brew trust qmk/qmk && brew tap osx-cross/arm && brew tap osx-cross/avr && brew trust osx-cross/arm && brew trust osx-cross/avr`.
- QMK CLI: `brew install qmk/qmk/qmk`. It brings the ARM compiler and `dfu-util`.
- Check afterwards with `qmk doctor`.
- Homebrew installs both compilers keg-only, so `qmk doctor` reports `arm-none-eabi-gcc` and `avr-gcc` as missing, and `qmk compile` fails with `arm-none-eabi-gcc: command not found`. Builds work with them on `PATH`: `export PATH=/opt/homebrew/opt/arm-none-eabi-gcc@8/bin:/opt/homebrew/opt/arm-none-eabi-binutils/bin:$PATH`. `qmk c2json` and `qmk info` need no compiler.

## Step 3: get the Model 100 into a QMK checkout

Until the pull request merges, use the author's branch through my fork `eirvandelden/qmk_firmware`, so a force-push to `shieldsd` cannot change my builds:

```sh
git clone --recurse-submodules -b keyboardio-model100-pr \
  https://github.com/eirvandelden/qmk_firmware.git ~/Developer/qmk_firmware
git -C ~/Developer/qmk_firmware remote add shieldsd https://github.com/shieldsd/qmk_firmware.git
qmk config user.qmk_home="$HOME/Developer/qmk_firmware"
qmk compile -kb keyboardio/model100 -km default
```

The last command builds the port's own default keymap. If it builds, the tools work. It built on 2026-10-01.

Pinned QMK commit: `2c745388201b633ba04036b17157669632d1740a` (2026-08-15, "[Keyboard] Add Keyboardio Model 100"). A rebuild months later checks that commit out first. To take newer work from the author, fetch the `shieldsd` remote and move the pin on purpose.

Once the pull request merges, point `user.qmk_home` at an upstream clone instead (`qmk setup`).

## Step 4: first flash with the default keymap

Flash the untouched default keymap first. That separates "does the port work on my keyboard" from "did I convert my layout correctly".

1. Unplug the keyboard. Hold `Prog` (top left). Plug it in. The keyboard now shows up as `3496:0005`.
2. Run `qmk flash -kb keyboardio/model100 -km default`. According to the port's `rules.mk`, that runs `dfu-util -d 3496:0005 -a 0 -R -D <firmware>.bin`.
3. Type on it for a while. The keyboard shows up as `3496:0006` when it is running.

Things to check: every key registers, including the palm keys and both inner columns. The LEDs light on both halves. There are no doubled letters. Doubled letters were the reason for `setKeyscanInterval(2)` with my third-party switches.

## Step 5: keep my keymap in this repository

QMK's external userspace lets a keymap live outside the QMK checkout. This repository becomes that userspace:

```
qmk.json
keyboards/keyboardio/model100/keymaps/eirvandelden/
  keymap.c
  config.h
  rules.mk
```

Set it up once:

```sh
qmk config user.overlay_dir="$HOME/Developer/keyboardio-config"
qmk userspace-add -kb keyboardio/model100 -km eirvandelden
qmk compile -kb keyboardio/model100 -km eirvandelden
```

QMK only detects a userspace that already has a valid `qmk.json`, so `qmk.json` was first written by hand (`userspace_version` and empty `build_targets`), and `qmk userspace-add` then added the target.

The overlay is combined with the QMK checkout from `user.qmk_home`, so it works with the author's branch. QMK's GitHub Actions template for userspace builds against upstream `master`. It will not find the Model 100 until the pull request merges.

## Converting the Chrysalis layout

### What is actually on the keyboard

The keyboard runs the Chrysalis layout, not the keymap in `Model100.ino` (`keymap.onlyCustom = true`). Four layers are in use:

| Kaleidoscope layer | Reached by | Contents | QMK layer |
|---|---|---|---|
| 0 | default | Dvorak letters, mods on the home row, F13 keys at the home-row ends, an F13+Space key at the left inner bottom, media keys on the right inner column | `BASE` (0) |
| 1 | hold left palm key, or `LockLayer(1)` top right | plain digits on the top letter row, symbols with the home-row mods on the home row, the other programming symbols on the bottom row | `SYMBOLS` (1) |
| 2 | hold right palm key | arrows, Home/End/PgUp/PgDn, Insert, Caps Lock, plain mods on the left | `NAVIGATION` (2) |
| 4 | hold both palm keys | LED controls, volume, track, screen brightness, mute | `MEDIA` (3) |

Layers 3, 5, 6 and 7 are empty.

### Dvorak on the Mac

The Mac does Dvorak in software. The keyboard sends QWERTY positions. QMK ships `keymap_dvorak.h`, whose `DV_*` names map a Dvorak character to the QWERTY position that produces it. `DV_S` is `KC_SCLN`, for example. Using those names lets the keymap read as Dvorak while sending the same codes Chrysalis sends today.

### How each kind of key translates

| Kaleidoscope / Chrysalis | QMK |
|---|---|
| plain key | `DV_*` or `KC_*` |
| key with modifier, such as `Shift+9` | `DV_LPRN` |
| Qukeys dual-use modifier (`DUM`) | mod-tap: `LCTL_T(DV_QUOT)` and so on |
| `ShiftToLayer(n)` | `MO(n)` |
| `LockLayer(n)` | `TG(n)` |
| media and brightness keys | `KC_MPRV`, `KC_MPLY`, `KC_MNXT`, `KC_MUTE`, `KC_VOLD`, `KC_VOLU`, `KC_BRID`, `KC_BRIU` |
| `LEDEffectNext`, `Previous`, `Toggle` | `RM_NEXT`, `RM_PREV`, `RM_TOGG` |
| transparent | `_______` on upper layers, `XXXXXXX` (nothing) on the base layer |

Key positions do not carry over by number. Kaleidoscope's left hand runs `r0c0`–`r3c7` and the right `r0c8`–`r3c15`. QMK's matrix is 8×8 with the columns mirrored: left `[row][7 - col]`, right `[row + 4][15 - col]`. QMK's `LAYOUT()` macro then lists keys in physical order. The inner-column keys (LED/Any, Tab/Enter, the lower "butterfly" keys) sit in the middle of rows 1–3, as the 7th and 8th of each row's 14 keys, between the two halves. The thumb keys come last, alternating left and right, then the two palm keys.

### Keys that need a decision

- **Top-left `Prog` key**: transparent in Chrysalis, so `XXXXXXX` here. Holding it while plugging in still starts the bootloader. That is handled by the bootloader, not the keymap.
- **Left inner middle key**: Chrysalis sends consumer usage `0x2A2` and labels it "Mission Control", but on the Mac it opened Spotlight. QMK's `KC_MCTL` sends `0x29F` and opens Mission Control, which was wrong. The keymap sends Cmd+Space (`LGUI(KC_SPC)`), Spotlight's own shortcut.
- **Both-palms layer**: done here as `MO(MEDIA)` on the opposite palm key of layers 1 and 2, as in Chrysalis. QMK's Tri Layer feature (`TRI_LAYER_ENABLE = yes`, `TL_LOWR`/`TL_UPPR`) does the same thing without the extra keys.
- **The `LEDEffect` toggle appears twice** on the media layer (`r1c12`, `r1c13`). Copied as is.
- **Mod-tap tap keys must be basic keycodes.** Every dual-use key in my layout already is. The symbol keys store the unshifted key, and `tap_character()` in `tap_hold.c` sends the shifted symbol.

### The keymap

The keymap is `keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c`. It started as a script-generated draft that matched the Chrysalis export key for key, apart from the Spotlight key (Cmd+Space instead of `0x2A2`) and transparent keys on the base layer (no key). That file is the one copy of the keymap. Its `LAYOUT` grids follow the port's physical key order.

### The symbol layer

Holding the left palm key gives `SYMBOLS`: plain digits on the top letter row, the busiest symbols (`~ + & ( !` and `? ) = / *`) on the home row, and `` ` [ { | # `` and `@ \ } ] $` on the bottom row. `%` and `^` sit on the outer home keys, and `}` and `]` keep their outer keys. The home-row symbols hold the base layer's mod under the same finger: Ctrl, Alt, Cmd, Shift on `a o e u`, and Shift, Cmd, Alt, Ctrl on `h t n s`. Each has a name in `tap_hold.h` after the symbol it types on a tap, such as `LPRN_SFT`. A mod-tap stores only an unshifted key, so `tap_character()` in `tap_hold.c` sends `~ + & ( ) *`; QMK taps `=` and `/` itself. The right palm layer types no symbols now: its keys show the base keys, so they type `'`, `c` and `r`, and the outer home keys stay the F13 keys. The base keys `{` `[` (left) and `=` `\` (right) on the top letter and bottom rows send nothing. `keymap.c` draws the grid above the `keymaps` array.

## Dual-use timing

The keymap uses QMK's default timing plus three features. This was a choice on 2026-09-30, instead of porting the Qukeys values. The timing lines in the keymap's `config.h` are:

```c
#define PERMISSIVE_HOLD_PER_KEY
#define CHORDAL_HOLD
#define TAPPING_TERM 250
#define FLOW_TAP_TERM 200
#define SHIFT_FLOW_TAP_TERM 150
```

`TAPPING_TERM` is 250 ms, QMK's starting point for home-row mods and the old Kaleidoscope hold timeout (`QUICK_TAP_TERM` follows it). The three values come from the typing profile of 2026-12-10 (below). Permissive Hold makes a mod-tap a hold when another key is pressed and released inside it. QMK's documentation says Chordal Hold is meant to be used with Permissive Hold or Hold On Other Key Press, and without one of them it adds nothing for opposite-hand chords. Flow Tap keeps the home-row modifiers from firing while typing. Flow Tap is not a copy of the Qukeys minimum prior interval: it is off during some modifier chords and while a tap-hold is undecided. `is_flow_tap_key()` in `tap_hold.c` is QMK's default set (letters, space, `.`, `,`, `;`, `/`) plus the digits and the key that types `-`, so a fast `10-5` on the symbol layer never triggers F13 (the digits are plain keys there; `DigitsAndMinusFastNeverTriggerF13` proves it).

The tap-hold code lives in `tap_hold.c` in the keymap folder, not in `keymap.c`, so the host tests can compile it on its own. `PERMISSIVE_HOLD_PER_KEY` keeps Permissive Hold on for every key except tap-hold keys in a same-hand roll, as described below.

### Shift Flow Tap window

The Shift mod-taps (`u` and `h` on the base layer, `(` and `)` on the symbol layer) get their own, shorter Flow Tap window, `SHIFT_FLOW_TAP_TERM` (150 ms), through `get_flow_tap_term()` in `tap_hold.c`. Shift right after a letter is ordinary typing (`word?`), so a Shift key pressed after that window is free to be a hold, while a Shift key pressed inside it is a tap: a roll such as `he` or `tE` must not give a capital.

A Shift mod-tap that settles as a tap sends its letter once on press and ignores the release (`tap_hold_process_record()`, a one-shot tap). Earlier, with Flow Tap on `p`, typing `word?` at speed gave `ppp/`: the Shift key followed a letter within 150 ms, Flow Tap settled it as a tap, and macOS key repeat typed more `p` while the key stayed down. The one-shot tap puts no key down, so nothing repeats. The cost: holding `u` or `h` no longer auto-repeats.

The Qukeys values in `Model100.ino`, kept for reference:

| Kaleidoscope | Value | Used in QMK |
|---|---|---|
| `setHoldTimeout` | 250 | `TAPPING_TERM 250` |
| `setEnableOppositeHandsRule(true)` | on | `CHORDAL_HOLD` |
| `setMinimumPriorInterval` | 150 | `FLOW_TAP_TERM 200`, and `SHIFT_FLOW_TAP_TERM 150` for the Shift keys |
| `setOverlapThreshold` | 60% | `PERMISSIVE_HOLD_PER_KEY`, nearest, not identical |
| `setMinimumHoldTime` | 100 | none |
| `setMaxIntervalForTapRepeat` | 300 | no, QMK default `QUICK_TAP_TERM` (200) |
| `setKeyscanInterval(2)` | 2 ms | the port already sets the scanner chips' interval to 2 in `matrix.c` (`matrix_init_custom()`) |

`"debounce": 0` in the port's `keyboard.json` is a separate QMK setting and stays. If doubled letters appear, try `#define DEBOUNCE 5` with `DEBOUNCE_TYPE = sym_eager_pk` in `rules.mk`, and open an issue for the doubled letters.

## F13 leader keys and home-row mods

Etienne starts every herdr-app shortcut with the leader, now F13. Zed keeps `;` as its own leader, and neovim's leader moves from Space to `;` with the same dotfiles change. Two keys on the base layer's home row send it when held: `LPRN_F13` (QMK matrix `[2,7]`, Kaleidoscope r2c0) taps `(`, and `MINS_F13` (`[6,0]`, r2c13) taps `-`. Both are `LT(0, kc)` keys. QMK's mod-taps hold only modifiers, and `LT()` keeps only the low byte of its tap key, so `tap_hold_process_record()` in `tap_hold.c` (called from `process_record_user()`) sends the real tap (`DV_LPRN` is shifted) and registers F13 on a hold. This is QMK's documented `LT(0, kc)` override (`docs/mod_tap.md` in the QMK checkout). A tap sends its character once and ignores the release, so `(` and `-` no longer auto-repeat.

The F13+Space key (`F13_SPC`, QMK matrix `[2,1]`, Kaleidoscope r2c6) is the left inner bottom key. One press sends F13 down, Space down, Space up and F13 up, so one key starts herdr-app's leader followed by Space. Release sends nothing, so holding it never repeats F13 or Space. It works on every layer, and it sends once an undecided tap-hold key has settled. It is not a tap-hold key. `macros_process_record()` in `macros.c` (called from `process_record_user()`) sends it with `SEND_STRING` on the QMK macro keycode `QK_MACRO_0`. F13 alone now comes only from holding `(` or `-`. The key releases an F13 that one of them still holds, and a held modifier goes with it (Cmd+F13+Space). If a keyboard check shows a missed Space, add `SS_DELAY(n)` after `SS_DOWN(X_F13)`.

Same-hand chords use the opposite F13 key, like Shift: Chordal Hold settles an F13 key as a tap when the next key is on the same hand, so pressing Space (a right thumb key) while the right F13 key is still undecided types `- `. Chordal Hold decides only within `TAPPING_TERM`: a hold of the right F13 key longer than that gives F13 before Space, so the right pinky can start F13+Space too. Holding the left F13 key and tapping Space gives F13+Space. F13 is also not available within the Flow Tap window after a letter: a deliberate F13 chord needs a short pause. A same-hand F13 + modifier chord needs both keys held for `TAPPING_TERM`.

The base layer's home-row mods are `a o e u` (Ctrl, Alt, Cmd, Shift) and `h t n s` (Shift, Cmd, Alt, Ctrl); row 1 is plain `' , . p y` and `f g c r l`. The symbol layer has plain digits on the top letter row and its symbol keys on the home row with the same mods. The navigation layer is unchanged. The roll rule, Flow Tap and the Shift window above keep fast typing from misfiring. If a keyboard check shows misfires that two rounds of tuning `SHIFT_FLOW_TAP_TERM` do not fix, the mods go back to row 1 and the F13 keys stay.

## Typing profile

`TYPING_PROFILE` is a keymap build option that is off by default (`rules.mk`). The debug build prints one line per raw key press and release to the QMK console: `tp <ms> <matrix row> <matrix col> <d|u>`, with `timer_read32()` milliseconds. It is a keylogger: the key positions rebuild the text. Build and use it only to record a prepared practice text (`docs/typing-practice.md`):

```sh
qmk compile -kb keyboardio/model100 -km eirvandelden -e TYPING_PROFILE=yes
```

Flash it, run `qmk console` with its output saved outside this repository, type the practice text, flash the default build back, and run `bin/typing-profile` on the log. It maps each matrix position to a hand and finger and prints, per finger, the gaps between key presses (pauses of a second or longer left out), how long a key overlaps the earlier key still down (rolls), and how long single taps stay down. It then suggests `TAPPING_TERM` (2.5 times the 90th percentile tap length, 150–300 ms), `FLOW_TAP_TERM` (the 75th percentile gap, 80–200 ms) and `SHIFT_FLOW_TAP_TERM` (the median gap, at most `FLOW_TAP_TERM`). Delete the raw log afterwards; only the summary statistics belong in this repository.

### Profile of 2026-12-10

Recorded on the layout with the mods on row 1, so the home-row letters were plain keys; 5,013 key events.

| Measure (home-row fingers) | Median | 90th percentile |
|---|---|---|
| Gap between key presses | 118–158 ms | 210–479 ms |
| Overlap of a key with the earlier key still down | 31–62 ms | 92–150 ms |
| Tap length | 114–142 ms | 141–204 ms |

The script suggested 300 / 200 / 150 ms. `TAPPING_TERM` 300 and `FLOW_TAP_TERM` 200 are its clamp limits, not measurements. The chosen values are `TAPPING_TERM` 250 (every home-row finger releases a tap within 204 ms at the 90th percentile), `FLOW_TAP_TERM` 200 (more of the 118–158 ms letter gaps fall inside it) and `SHIFT_FLOW_TAP_TERM` 150 (the median gap).

The timestamps come in steps of about 30 ms: 59% of the gaps lie within 2 ms of a multiple of 30 ms, and no gap lies between 11 and 20 ms. Key events reach the firmware in batches, so every value above has about 30 ms of error. The firmware sees the same batches in daily use.

The Ruby tests run with `ruby -Ilib -Itest -e 'ARGV.each { |file| require File.expand_path(file) }' test/typing_profile/*_test.rb`.

## Lights

The port enables 29 light effects. The keymap keeps breathing and rainbow wave (`CYCLE_LEFT_RIGHT`), with `#undef` lines in `config.h`; QMK's solid colour effect is always built in. `rgb_matrix_user.inc` adds two custom effects after them. `lights_off` paints every key black. `key_fade` lights a pressed key in the current colour and fades it to dark over 5 seconds. The LED key cycles off, key-press fade, solid colour, breathing, rainbow wave, and back to off. `keyboard_post_init_user()` starts in `lights_off` on every power-up without saving it, as Kaleidoscope returned to its default mode, so the first LED next goes to the fade.

The fade uses its own record of when each key was last pressed (`pre_process_record_user()` in `keymap.c`), not QMK's built-in key-press fade or its shared list of recent presses. The built-in fade lasts about half a second, set by the speed that breathing and rainbow wave share, and comes before off in the cycle. The shared list drops the newest presses once its oldest is about 65 seconds old, which would blank a 5-second fade during slow typing.

The rainbow trail, per-layer colours, and lights turning off when idle or asleep are [#11](https://github.com/eirvandelden/keyboardio-config/issues/11).

## Opposite-hands rule: Chordal Hold

My Kaleidoscope pull request makes a Qukeys key resolve as a tap when the next key is on the same hand, deciding hand by column. QMK's Chordal Hold does the same: a mod-tap followed by a key on the same hand settles as a tap, and on the opposite hand it can become a hold. The hold timeout still applies either way, which keeps `Ctrl` + mouse click working.

QMK needs to know which half each key is on. The keymap answers with a callback instead of a hand-typed 64-entry table, which would have to follow `LAYOUT()` order:

```c
char chordal_hold_handedness(keypos_t key) {
  return key.row < MATRIX_ROWS / 2 ? 'L' : 'R';
}
```

Matrix rows 0–3 are the left half and rows 4–7 the right half, the same split as Kaleidoscope columns 0–7 against 8–15, thumbs and palm keys included. Returning `'*'` for a key lets it chord with either hand. That is worth trying for the thumb and palm keys, so a left mod plus left-thumb `Enter` or `Tab` still counts as a hold. Kaleidoscope's version could not do this.

After `TAPPING_TERM` (250 ms), Chordal Hold no longer stops a hold, so a slow same-hand chord is a hold.

### Same-hand rolls

Typing `claude` straight after a pause sent `a` and `u` as Ctrl+Cmd chords and dropped the `c` and the `l` (`7;13u17;13ude` in a herdr pane). On the old layout `c` was `LGUI_T(DV_C)` and `l` was `LCTL_T(DV_L)` on the row above the home row; the same rule now guards the home-row mods. After a pause Flow Tap does not apply, so `c` starts undecided, and `l` waits behind it. When the left-hand `a` is pressed and released inside both, Permissive Hold settles `c` as a hold without asking Chordal Hold about `c` and `l`, and Chordal Hold settles `l` as a hold because `a` is on the opposite hand. QMK documents this as intended: Chordal Hold allows several same-side modifiers within the tapping term. Mid-word, Flow Tap settles `c` as a tap, which is why the fault shows only after a pause.

The fix is a roll rule in `tap_hold.c`. `tap_hold_track_event()`, called from `pre_process_record_user()`, notes a tap-hold key (a mod-tap or a layer-tap, so the F13 keys count too) pressed while another tap-hold key on the same hand is still held. Both keys then lose Permissive Hold until their next press (`get_permissive_hold()`): each becomes a tap on release, or a hold once the tapping term runs out. Only tap-hold pairs count, so a held `MO()` layer key plus a mod-tap plus an opposite-hand key still chords. Chordal Hold and Flow Tap stay as they were.

The trade-off: a deliberate same-hand multi-modifier chord, such as `c` + `l` + left `a` for Ctrl+Cmd+A, needs both keys held past the tapping term before the other hand presses. Single-modifier chords (`c` + left `a`, `l` + left `a`) are unchanged. A slow roll from a plain key into a mod-tap with an opposite-hand key nested inside it can still make that mod-tap a hold.

### Left-side modifiers

Every dual-use Shift, Command, Alt and Control key sends the left-side variant: `LCTL_T(DV_A)`, `LALT_T(DV_O)`, `LGUI_T(DV_E)`, `LSFT_T(DV_U)` and their right-hand mirrors on the base layer, the symbol keys on the symbol layer. The Chrysalis layout kept the right-side variants; QMK has no reason to.

### Host tests

`bin/tap-hold-test` builds and runs the tests in `test/tap_hold/` with QMK's host test framework, against the checkout at `qmk config user.qmk_home`. It stages the test folder, `tap_hold.c`, `tap_hold.h`, `macros.c`, `macros.h` and the keymap's `config.h` under QMK's `.build/`, so the tap-hold and macro tests always run with the keymap's real timing settings. Pass `--gtest_filter='*Claude*'` to run a subset. The runner relies on QMK's internal `builddefs/build_test.mk`; after moving the pinned QMK commit, run it again. The host tests do not cover `keymap.c` itself. After flashing, check it by hand: typing `claude` straight after opening a herdr pane gives `claude`; holding `c` or `l` and pressing `a` with the left hand gives Cmd+A or Ctrl+A; a key-event viewer reports left-side modifiers for the dual-use keys above.

## Worth opting into later

Grouped by the problem each one solves. Each is off unless enabled.

Typing accuracy with top-row mods:

- **Chordal Hold**, **Permissive Hold** and **Flow Tap** are already on, as above. They replace most of the Qukeys tuning.
- **Per-key tapping term** (`TAPPING_TERM_PER_KEY`, `get_tapping_term()`): a longer term for the ring and little finger mods only.
- **Speculative Hold** (`SPECULATIVE_HOLD`): sends the modifier on key down, so Cmd+click and Shift+click feel instant.

Fewer keys, more reach:

- **Combos**: two keys pressed together send a third. Useful for `Esc`, brackets, or `Ctrl+S` without a dedicated key.
- **Tap Dance**: one key, different output on single or double tap.
- **Key Overrides**: change what `Shift` + a key sends.
- **Leader key**: a key followed by a short sequence triggers an action.
- **Layer Lock**: lock whatever layer is held.
- **Repeat Key**: a key that repeats the previous key.

Caps Word and Autocorrect are left out of the first switch. They need extra work because of software Dvorak. See [Features that read key codes as letters](#features-that-read-key-codes-as-letters).

Lights:

- **Per-layer colours**: my Chrysalis colormap (red, blue, yellow, green on black, per layer) becomes code in `rgb_matrix_indicators_advanced_user()`. It has not been converted here. The order Chrysalis stores colours in has not been mapped to the port's `rgb_matrix` LED order yet, and that mapping has to be checked on the keyboard.
- **Idle timeout**: `#define RGB_MATRIX_TIMEOUT 900000` replaces IdleLEDs' 900 seconds.
- **Sleep with the computer**: `#define RGB_MATRIX_SLEEP` replaces the `HostPowerManagement` handler.

Talking to the computer:

- **Raw HID** (`RAW_ENABLE = yes`): a direct channel between a computer program and the keyboard. This is where the shelved availability light would go.

## Features that read key codes as letters

The keyboard does not know the Mac uses Dvorak. It sends the code for a physical position, named after the QWERTY letter there, and macOS turns that into a Dvorak letter. Features that run on the keyboard and look at letters see the QWERTY name, not the letter I see.

Neither Caps Word nor Autocorrect is enabled on the first switch to QMK. This section records what each would need.

### Caps Word

Caps Word types capitals until the end of the word. QMK's default `caps_word_press_user()` shifts and continues on `KC_A`–`KC_Z` and `KC_MINS`, continues without shift on digits, `KC_BSPC`, `KC_DEL` and `KC_UNDS`, and ends on anything else. Under software Dvorak:

| I type | Key code sent | Default Caps Word | Result |
|---|---|---|---|
| `s`, `w`, `v`, `z` | `KC_SCLN`, `KC_COMM`, `KC_DOT`, `KC_SLSH` | ends the word | `MAX_RETRIES` becomes `MAX_RETRIEs` |
| `'` `,` `.` `;` | `KC_Q`, `KC_W`, `KC_E`, `KC_Z` | shifts them | `,` becomes `<`, `.` becomes `>` |
| `-` | `KC_QUOT` | ends the word | `FOO-BAR` stops after `FOO` |

To enable it later, add `CAPS_WORD_ENABLE = yes` to `rules.mk` and override the rule with Dvorak names:

```c
bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        case DV_A: case DV_B: case DV_C: case DV_D: case DV_E: case DV_F:
        case DV_G: case DV_H: case DV_I: case DV_J: case DV_K: case DV_L:
        case DV_M: case DV_N: case DV_O: case DV_P: case DV_Q: case DV_R:
        case DV_S: case DV_T: case DV_U: case DV_V: case DV_W: case DV_X:
        case DV_Y: case DV_Z:
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case DV_MINS:
        case DV_UNDS:
            return true;
        default:
            return false;
    }
}
```

This keeps `-` unshifted inside a word. Moving `DV_MINS` into the shifted group turns `-` into `_` instead.

A way to turn it on is also needed: a key (`CW_TOGG`) or `#define BOTH_SHIFTS_TURNS_ON_CAPS_WORD`.

### Autocorrect

Autocorrect keeps a list of recent keys and compares it with a list of typos built into the firmware. On a match it sends backspaces and the correct letters. Three things break under software Dvorak:

1. The typo list is converted to QWERTY key codes. `teh -> the` watches for `KC_T KC_E KC_H`, which I type as `y.d`, and replaces it with what the Mac shows as `yd.`. The list would have to be translated into QWERTY positions first.
2. Only `KC_A`–`KC_Z` count as letters. My `s`, `w`, `v` and `z` send punctuation codes and count as word breaks, so no typo containing them can ever match.
3. My `'` `,` `.` `;` send letter codes, so a comma after a word does not end the word.

`process_autocorrect_user()` can redefine which keys count as letters, which fixes points 2 and 3. With point 1 as well, that means keeping a custom version of the feature. The simpler choice is macOS's own spelling correction, which works after the Dvorak translation and sees real letters.

### Other features that care

- **Leader key** sequences are key codes: write `DV_S`, not `KC_S`.
- **Typed text** (`SEND_STRING`) goes through a QWERTY table by default, so `SEND_STRING("hello")` shows up as `d.nnr`. Add `#include "sendstring_dvorak.h"` to the keymap before using it.
- Combos, Tap Dance, Key Overrides, Chordal Hold and Flow Tap only deal with positions and are not affected.

## Proposed order of work

1. Step 1: keep a way back.
2. Steps 2–4: tools, the author's branch, flash the default keymap, and type on it.
3. Step 5: the userspace files, keymap and timing settings are in this repository and compile (done 2026-10-01), were flashed on 2026-10-02, and were kept on 2026-10-05. Flash with `qmk flash -kb keyboardio/model100 -km eirvandelden`.
4. Check every key and the dual-use timing on the keyboard against the Kaleidoscope feel. Partly done between 2026-10-02 and 2026-10-05 (pull request #12): the left-hand letter and symbol keys of the base layer, the top-row dual-use keys' tap, hold and same-hand rolls (not the numbers and navigation layer ones), holding both palm keys for volume, and brightness. QMK was kept before every key was checked.
5. Per-layer colours, then anything from the opt-in list.
6. When qmk/qmk_firmware#26397 merges, move `user.qmk_home` to upstream QMK. Removing the `Model100/` sketch and deciding what happens to the Kaleidoscope fork is #13 (the Chrysalis files are already gone), which does not wait for that.
