# Plan: F13 leader keys, home-row mods and a typing profile

Author: Etienne van Delden de la Haije. Status: accepted (2026-12-10). Type: feature. Delivery: autonomous. Codex review: no.

Slug and branch: `semicolon-space-key` in both repositories (kept from the first request, so the worktree and tooling stay valid).

## Problem

Etienne starts every herdr-app and Zed shortcut with the `;` leader (`; space` opens Space finder, `; a n` the next agent). In Dvorak, `;` sits on the lower left, under the left pinky, so many leader combinations are physically uncomfortable, and the right pinky has no way to start a shortcut at all. On the Model 100 the home-row mods sit one row above the home row, on `' , . p` / `g c r l`, and Etienne wants them on the home row. Moving them there raises the risk of accidental mods, and today's timing values are generic, not tuned to how Etienne types.

## Proposed outcome

- On the Model 100 either pinky starts a shortcut from the home row: a held outer home-row key sends F13, and F13 is the herdr-app leader. Hold the left one and tap space to open Space finder. The Mac keyboards get the same from their home-row pinky keys. Zed keeps `;` as its leader, and neovim moves its leader from Space to `;`, so both editors share one leader and Etienne relearns less.
- Tapping those keys still types what they type today: `(` and `-` on the Model 100, Caps Lock and `-` on the Jomaa and the built-in keyboard.
- The Model 100 home-row mods sit on the home row (`a o e u` / `h t n s`), and NUMBERS has its digits on the home row with the same mods.
- The tap-hold timing comes from a recording of Etienne's own typing, so fast typing gives letters and deliberate holds give mods.

## Affected users and systems

- Etienne, the only user of both repositories, on the Model 100 (QMK), the Jomaa Bluetooth keyboard and the MacBook built-in keyboard, with macOS software Dvorak.
- keyboardio-config: the QMK keymap, `tap_hold.c`/`.h`, `config.h`, `rules.mk`, the host tests in `test/tap_hold/`, the parity tool and the Chrysalis files, `docs/qmk-migration.md`, a new typing-profile tool.
- dotfiles: herdr-app `keys.json` and `test/herdr_app_keys_test.rb`, `GLOSSARY.md`, comments in `herdr-app/.config/herdr-app/scripts/hand-off-plan.sh` and `herdr-app/.local/share/herdr-app-pane/panes.rb`, the neovim config (`neovim/.config/nvim/lua/config/options.lua`, `keymaps.lua`), `packages.conf`, a new `karabiner` stow package.

## Constraints

- macOS does Dvorak in software; keyboards send QWERTY positions. The keymap uses `DV_*` names. On the Mac keyboards the key that types `-` is QWERTY `'` (Karabiner `quote`).
- QMK mod-taps hold only modifiers, and an `LT()` tap key must be a basic keycode (`LT()` keeps its low byte). A hold that sends F13 uses the documented `LT(0, kc)` override in `process_record_user` (`docs/mod_tap.md:95-123` in the QMK checkout). `(` is shifted (`DV_LPRN` = `S(DV_9)`), so the override sends its tap.
- Chordal Hold, Permissive Hold per key and Flow Tap stay on. `tap_hold.c`'s same-hand roll rule (PR #14, the "claude" bug) stays and widens to every tap-hold key.
- herdr-app spike (2026-12-10, separate instance, live config untouched): `"f13-space"` is refused because F13 is not a modifier; `"f13 space"` and `"f13 a n"` fire, as taps and with F13 held. The dotfiles change is the `; ` → `f13 ` prefix swap.
- `hidutil` maps keys one to one and cannot tap-hold; Karabiner-Elements can. Karabiner must leave out the Model 100, whose firmware already tap-holds.
- The typing log is a keylogger: key positions rebuild the text. It exists only in a debug build that is never the default, only while Etienne types a prepared practice text, and the raw log is deleted after the analysis. Only summary statistics are committed.
- The `qmk` CLI on this Mac is broken today (`bad interpreter: /opt/homebrew/Cellar/qmk/1.1.8/libexec/bin/python`). `qmk compile`, `qmk flash`, `qmk console` and `bin/tap-hold-test` need it.
- One PR per repository: keyboardio-config first, then dotfiles.
- Permissions approved by Etienne for this delivery: `brew reinstall qmk` (rule 8); `karabiner-elements` in `packages.conf` (rule 11); `brew install --cask karabiner-elements` and `stow karabiner` on this Mac (rules 8, 12); a new `karabiner` stow package (rule 12); `gh issue create` on keyboardio-config with the approved parentheses text. Etienne flashes the keyboard (PROG key) and approves the Karabiner driver and input monitoring himself.

## In scope

Phase 0 — before costly work (coordinator):

- Run `brew reinstall qmk`; check `qmk --version` and `qmk config -ro user.qmk_home`.
- Create the keyboardio-config issue "Find a better place for the parentheses" with the approved text (below, under Integration points).

Phase 1 — typing profile (keyboardio-config, PR 1):

- A keymap build option `TYPING_PROFILE` (off by default) that prints every raw key press and release with its matrix position and a 32-bit millisecond timestamp (`timer_read32()`, which does not wrap within a session) to the QMK console.
- `docs/typing-practice.md`: a practice text of English prose, Dutch prose, Ruby, Markdown and LaTeX snippets, with capitals and symbols.
- `bin/typing-profile`: reads a console log (lines may carry the `qmk console` device prefix), maps each matrix position to a hand and finger with a fixed table, and prints, per hand and finger, the gaps between key presses, how long nested keys overlap in rolls, and how long single taps stay down; then suggests `TAPPING_TERM`, `FLOW_TAP_TERM` and `SHIFT_FLOW_TAP_TERM`.
- A stop for Etienne's recording session; his confirmed values go into `config.h`, and the summary statistics (no raw log) into `docs/qmk-migration.md`.

Phase 2 — F13 keys and home-row mods (keyboardio-config, PR 1):

- Remove the parity tool and the Chrysalis files: `bin/keymap-parity`, `lib/keymap_parity.rb`, `lib/keymap_parity/`, `test/keymap_parity/`, `test/test_helper.rb` (the typing-profile tests do not use it), `Chrysalis_Keyboardio-Model-100_layout.json`, `Chrysalis_Keyboardio-Model-01_layout.json`, `Chrysalis.pdf`, and the parity text in `docs/qmk-migration.md`.
- Base r2c0 `LPRN_F13` (QMK matrix [2,7]): tap `(`, hold F13. Base r2c13 `MINS_F13` (QMK matrix [6,0]): tap `-`, hold F13. (`rNcM` names a Kaleidoscope position: row N, column M of 0–15.)
- Base mods move from row 1 to row 2 in the same order (pinky Ctrl, ring Alt, middle Cmd, index Shift); row 1 becomes plain `' , . p` / `g c r l`.
- NUMBERS: the ten main keys of rows 1 and 2 swap (digits with mods on row 2, `! @ # $ %` / `^ & * ( )` on row 1); outer and inner columns stay.
- `tap_hold.c`: F13 key handling, the widened roll rule, Flow Tap for the F13 keys and digits, a separate Shift Flow Tap window, and one-shot taps for the Shift mod-taps so a flow-tapped `u`/`h` that stays down cannot repeat (`ppp/`, `docs/qmk-migration.md` "Dual-use timing").
- Timing: `TAPPING_TERM` 250 ms, `FLOW_TAP_TERM` 150 ms, `SHIFT_FLOW_TAP_TERM` 100 ms as starting values, replaced by the values Etienne confirms in phase 1.
- Host tests; `docs/qmk-migration.md` for the F13 keys, home-row mods, timing and the opposite-hand F13 rule.
- A stop for the keyboard check before PR 1 opens.

Phase 3 — dotfiles (PR 2):

- A dotfiles worktree `semicolon-space-key` that commits a copy of the accepted plan in `docs/changes/semicolon-space-key/plan.md`.
- `keys.json`: every `; ` prefix becomes `f13 `; the `; ;` → `send:;` binding goes. `test/herdr_app_keys_test.rb` follows.
- `GLOSSARY.md`: **Leader** becomes the F13 key; **Leader category** and the terms that quote `; x` sequences follow. Every other place that quotes a `; x` sequence follows: the comments in `hand-off-plan.sh`, `panes.rb` and `test/herdr_app_keys_test.rb`, `agents/.agents/skills/dotfiles-maintenance/references/herdr-app-cores.md`, `agents/.agents/skills/plan/SKILL.md`.
- Neovim: the leader becomes `;` (`vim.g.mapleader` in `lua/config/options.lua`, which LazyVim loads before its plugins), and the `;` `<Nop>` reservation for herdr-app in `lua/config/keymaps.lua` goes.
- Karabiner: `karabiner-elements` in `BREW_MACOS` and `karabiner` in `STOW` in `packages.conf`; a `karabiner` stow package that links the whole `~/.config/karabiner` directory (Karabiner replaces a symlinked file when it saves), with `automatic_backups/` gitignored. Its rules apply to the Jomaa and the built-in keyboard only: Caps Lock taps Caps Lock and holds F13; the `-` key (`quote`) taps `-` and holds F13. The Model 100 is set to `"ignore": true` under `devices`, so Karabiner does not grab its events.

## Out of scope

- A new place for the parentheses (follow-up issue).
- The rest of issue #13: the Kaleidoscope sketches, the Model 01 configuration, the way-back firmware, the Kaleidoscope fork.
- The Zed keymap: Zed keeps its `; ` sequences.
- `.vimrc`.
- An F14 key.
- A `terminal` section in herdr-app `keys.json` that passes F13 to programs.
- NAVIGATION and MEDIA layers, including NAVIGATION's row-1 mod-taps (`LCTL_T(DV_GRV)`, `LGUI_T(DV_EQL)`, `LALT_T(DV_SLSH)`): that layer has its plain mods on the home row already.
- `hidutil` and LaunchAgents.
- Logging during everyday typing; the typing profile only runs in its debug build.
- The old `;`+space key: r3c6 stays Ctrl+S.

## Acceptance criteria

- Typing the practice text on the `TYPING_PROFILE` build and running `bin/typing-profile` on the log prints the gaps, overlaps and tap lengths per finger and three suggested timing values.
- The default build logs no key events: it has no `typing_profile` code, and `qmk console` shows no `tp` lines while typing. (The Model 100 keyboard definition turns the console on in every build, `keyboard.json:117` in the QMK checkout.)
- Holding the Model 100's left home-row outer key and tapping space opens Space finder; tapping that key alone types `(`.
- Holding the right home-row outer key and tapping `a` then `n` moves to the next agent; tapping it alone types `-`; typing `well-known` and `foo(bar)` at speed gives exactly that text, with no F13.
- Holding the right F13 key and tapping space (same hand) types `- `: same-hand chords use the opposite F13, like Shift.
- Holding `a` and tapping `d` gives Ctrl+D; typing `the`, `on`, `sh`, `claude` and `he` at speed, also straight after a pause, gives those letters with no mods and no stray capitals.
- Typing `word?` and `Hello` with home-row Shift gives `word?` and `Hello`.
- Holding the left palm key and tapping the `e` position types `3`; typing `10-5` fast on NUMBERS gives `10-5`, with no mod and no F13.
- In herdr-app, F13 then `t` opens a tab; `; t` typed in a terminal pane reaches the terminal as `; t`.
- In neovim normal mode, `; b d` deletes the buffer (today Space `b d`), and Space no longer starts a leader sequence.
- On the Jomaa and the built-in keyboard, tapping Caps Lock toggles Caps Lock; holding it and tapping space opens Space finder; tapping the `-` key types `-`, holding it gives F13, and typing `well-known` at speed gives `well-known`.
- The Model 100's own Caps Lock (NAVIGATION layer) still toggles Caps Lock.
- `qmk compile -kb keyboardio/model100 -km eirvandelden` builds, and keyboardio-config holds no parity tool or Chrysalis file.

## Decisions

- The `;`+space key is dropped for a dedicated F13 leader — Etienne likes F13 as the prefix.
- Key chords over tap sequences: F13 held with the next key — Etienne's preference; the spike shows herdr-app takes both.
- Both F13 keys sit on the same height, the home row — Etienne: "f13 needs to be on the same height on both keyboards".
- The right F13 is a hold on `-` — "tap still gives - and hold gives f13".
- The left F13 is a hold on `(`, mirroring the right — `(` keeps its place.
- The parentheses move splits off into a new issue — "i still want a better location for parenthesis, but maybe not now".
- F13 is only the herdr-app leader — Etienne confirmed it in the main session (2026-12-11).
- Neovim's leader moves from Space to `;`, and Zed keeps `;` — Etienne (2026-12-11): "move neovim and zed to ; as a leader, so i dont have to relearn as much". This replaces the earlier decisions "Neovim keeps Space" and "Zed moves to F13"; `;` is free in neovim once herdr-app moves to F13.
- Tap-hold on the Jomaa and the built-in keyboard with Karabiner-Elements (new dependency, approved) — hidutil cannot tap-hold.
- Caps Lock tap keeps Caps Lock on the Mac keyboards — no reason given.
- Karabiner leaves out the Model 100 — its firmware already tap-holds; this replaces the earlier "remap every keyboard".
- Same-hand F13 chords use the opposite F13 key; Chordal Hold stays on for both — no accidental F13 while typing `-` in a word.
- Home-row mods move back to the home row, keeping the roll rule — Etienne wants the mods on the home row; the roll rule stops the "claude" bug.
- NUMBERS is reworked too: digits with mods on the home row — mods on the home row on BASE and NUMBERS; NAVIGATION already has plain mods on its home row.
- Firmware design B (robust) — no `((((` repeat, and home-row rolls get host tests.
- `TAPPING_TERM` rises to 250 ms — QMK's home-row-mod starting point, and the old Kaleidoscope value.
- Digits join the Flow Tap key set — fast numbers on NUMBERS never trigger mods or F13.
- Home-row Shift gets tuned to Etienne's typing — "loads of people use shift on the homerow, so why wouldnt it work for me?"
- Timing comes from a recording of Etienne's typing, as phase 1 of this plan — "can we record that and use that to configure my keyboard".
- Remove the parity tool and the Chrysalis files in PR 1 — the tool compares with the frozen Chrysalis layout, so every deliberate change breaks it.
- One plan with ordered phases and one PR per repository — Etienne: "just one change".
- The dotfiles worktree commits a copy of the accepted plan — each repository runs the normal stage chain with one plan text.
- Autonomous delivery, no Codex review — the critique and review run with Claude.
- Delivery stops for a keyboard check before PR 1 opens — host tests cannot judge typing feel.
- Claude reinstalls `qmk`, installs Karabiner and runs `stow karabiner` — Etienne approved these.
- If the keyboard check shows home-row mod misfires after two tuning rounds of `SHIFT_FLOW_TAP_TERM`, PR 1 ships the F13 keys and the typing profile with the mods kept on row 1 and NUMBERS unchanged, and the PR body says so — the F13 keys must not wait for the mods.
- Design agreed by Etienne (2026-12-10): design B, phases 0–3.

## Open questions

None.

## Design

### Domain terms

- **Leader**: the key that starts every herdr-app shortcut sequence. Changes from `;` to F13 (dotfiles `GLOSSARY.md`). Zed and neovim use `;` as their own leader.
- **F13 key**: a base-layer `LT(0, kc)` key that types its symbol on a tap and holds F13 on a hold: `LPRN_F13` (r2c0, `(`) and `MINS_F13` (r2c13, `-`).
- **Tap-hold key**: a mod-tap or a layer-tap. `tap_hold.c` checks it with a local `is_tap_hold(keycode)` (`IS_QK_MOD_TAP || IS_QK_LAYER_TAP`), because QMK's `is_mt_or_lt` is `static`. The roll rule now counts these, not only mod-taps.
- **Home-row mod**: a mod-tap on base row 2 (`a` Ctrl, `o` Alt, `e` Cmd, `u` Shift / `h` Shift, `t` Cmd, `n` Alt, `s` Ctrl), or on NUMBERS row 2 with digits.
- **Shift Flow Tap window**: the Flow Tap time for Shift mod-taps (`SHIFT_FLOW_TAP_TERM`), separate from `FLOW_TAP_TERM`.
- **Typing profile**: the timing statistics of Etienne's typing, from a console log of the `TYPING_PROFILE` debug build.
- Existing terms from `docs/qmk-migration.md` keep their meaning: dual-use key, roll, nested press (ABBA), rolling keys (ABAB), Chordal Hold, Flow Tap, Permissive Hold.
- keyboardio-config has no glossary file; on acceptance the terms above go into a new `GLOSSARY.md` there, and Leader into dotfiles' `GLOSSARY.md` in phase 3.

### Diagrams

```mermaid
sequenceDiagram
  participant QMK as QMK action_tapping
  participant Pre as pre_process_record_user (keymap.c)
  participant TH as tap_hold.c
  participant Prof as typing_profile.c (debug build only)
  participant PRU as process_record_user (keymap.c)
  QMK ->> Pre: raw key event, press order
  Pre ->> TH: tap_hold_track_event(keycode, record)
  Pre ->> Prof: typing_profile_log(record)
  QMK ->> TH: is_flow_tap_key / get_flow_tap_term / get_permissive_hold / chordal_hold_handedness
  QMK ->> PRU: settled record (tap.count set)
  PRU ->> TH: tap_hold_process_record(keycode, record)
  TH -->> PRU: false for an F13 key, true otherwise
```

```mermaid
stateDiagram-v2
  [*] --> Tapped : press within the Flow Tap window after a Flow Tap key
  [*] --> Undecided : press otherwise
  Undecided --> Tapped : released first, same-hand key (Chordal Hold), or nested press during a same-hand roll
  Undecided --> Held : nested opposite-hand press (Permissive Hold) or TAPPING_TERM runs out
  Tapped --> [*] : F13 key sends one character on press; release ignored
  Held --> [*] : release unregisters F13
```

```mermaid
flowchart LR
  A[TYPING_PROFILE build] -->|qmk console| B[raw log: t, row, col, down/up]
  B --> C[bin/typing-profile]
  C --> D[gaps, overlaps, tap lengths per finger]
  D --> E[suggested TAPPING_TERM, FLOW_TAP_TERM, SHIFT_FLOW_TAP_TERM]
  E -->|Etienne confirms| F[config.h]
```

### Signatures

`tap_hold.h` — the keymap's dual-use keys and tap-hold rules:

```c
#include "keymap_extras/keymap_dvorak.h"

// LT() keeps only the low byte of its tap key, so `(` is stored as DV_9
// and tap_hold_process_record() sends DV_LPRN.
#define LPRN_F13 LT(0, DV_9)     // tap `(`, hold F13
#define MINS_F13 LT(0, DV_MINS)  // tap `-`, hold F13

// Call for every key event, in press order, from pre_process_record_user().
// Counts mod-taps and layer-taps in a same-hand roll.
void tap_hold_track_event(uint16_t keycode, keyrecord_t* record);

// Call from process_record_user(). A held F13 key registers F13 until release;
// a tapped F13 key or Shift mod-tap sends its character once and ignores the
// release, so it cannot auto-repeat. False for those keys, true otherwise.
bool tap_hold_process_record(uint16_t keycode, keyrecord_t* record);
```

QMK callbacks defined in `tap_hold.c`:

```c
char chordal_hold_handedness(keypos_t key);  // unchanged
bool is_flow_tap_key(uint16_t keycode);      // new: QMK's default body + digits + LPRN_F13, MINS_F13
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t* record, uint16_t prev_keycode);
                                             // Shift mod-taps: SHIFT_FLOW_TAP_TERM; other flow keys: FLOW_TAP_TERM
bool get_permissive_hold(uint16_t keycode, keyrecord_t* record);  // unchanged body
```

`typing_profile.h` — the debug-build key-event log; compiled only with `TYPING_PROFILE = yes` in `rules.mk` (default `no`), which adds `SRC += typing_profile.c` and `OPT_DEFS += -DTYPING_PROFILE`. The console itself is already on in every Model 100 build:

```c
// Prints one line per raw key event: "tp <timer_read32 ms> <matrix row> <matrix col> <d|u>".
void typing_profile_log(keyrecord_t* record);
```

`keymap.c` calls it from `pre_process_record_user` under `#ifdef TYPING_PROFILE`, and gains `process_record_user` returning `tap_hold_process_record(keycode, record)`.

`bin/typing-profile` (Ruby) — `TypingProfile` reads a log and reports timing statistics:

```ruby
#: (IO log) -> TypingProfile
def self.read(log)
#: () -> Hash[Symbol, Integer]   # suggested :tapping_term, :flow_tap_term, :shift_flow_tap_term
def suggestions
#: () -> Array[String]           # report lines: per finger, median and 90th percentile of gaps, overlaps, tap lengths
def report
```

`TypingProfile::FINGERS` maps each QMK matrix position to a hand and finger: rows 0–3 are the left half, rows 4–7 the right half, column 7 of the left half and column 0 of the right half are the outer columns (`keyboard.json` layout in the QMK checkout).

Not checked: keyboardio-config has no Steep or RBS setup; the `#:` comments document the Ruby signatures only.

Karabiner (dotfiles, configuration): two complex-modification rules with a `device_if` condition for the built-in keyboard (`is_built_in_keyboard`) and the Jomaa (`vendor_id`/`product_id`, read before the install from `hidutil list` or System Information), and a `devices` entry that ignores the Model 100. The implementer checks the Karabiner documentation for the tap-hold pattern (`to_if_alone`, `to_if_held_down`, `to_delayed_action`) that keeps `-` on a fast roll, and records why it chose it.

### Complexity

- Firmware: O(1) per key event — one F13 comparison, one switch in `is_flow_tap_key`, one bit operation in the roll tracker. No new RAM. A few hundred bytes of flash; the debug build adds the console.
- `bin/typing-profile`: O(n log n) in the number of log lines (sorting for percentiles); a practice session is a few thousand events.
- Queries: Not affected: no database.

### Invariants

- I1: an F13 key registers F13 only when QMK settles it as held (`tap.count == 0`), and its release always unregisters F13 — `tap_hold_process_record`.
- I2: a tap of an F13 key or a Shift mod-tap sends exactly one character (`(` with Shift, `-`, `u` or `h` without), never F13 or Shift, and never holds the character down — `tap_hold_process_record`.
- I3: an F13 key pressed within `FLOW_TAP_TERM` after a Flow Tap key, with no Ctrl, Alt or Cmd held, is a tap — `is_flow_tap_key`.
- I4: a Shift mod-tap pressed within `SHIFT_FLOW_TAP_TERM` after a Flow Tap key is a tap; after that window it can be held — `get_flow_tap_term`.
- I5: when a tap-hold key is pressed while a same-hand tap-hold key is down, both lose Permissive Hold until their next press — `tap_hold_track_event` / `get_permissive_hold`.
- I6: `tap_hold_process_record` returns true for every key that is not an F13 key.
- I7: the default build has no `typing_profile` code and no `-DTYPING_PROFILE` — `TYPING_PROFILE ?= no` in `rules.mk`.

### Alternatives

- **Design A, smallest** (rejected): register/unregister taps and a special case in `get_flow_tap_term`; fewer lines, but a flow-tapped `(` held down repeats (`((((`, the `ppp/` symptom), and no home-row roll tests.
- **Dedicated F13 keys without tap** (rejected): `(` and `-` would need new places.
- **Tap Dance or a custom `SAFE_RANGE` keycode with its own timer** (rejected): needs a feature flag and loses Chordal Hold, Flow Tap and Permissive Hold.
- **Shift kept out of Flow Tap** (rejected): nested presses inside `u`/`h` give capitals (`tE`).
- **hidutil + LaunchAgent** (rejected): cannot tap-hold.
- **Always-on key logging** (rejected): a permanent keylogger in the daily firmware.

## Design decisions

- The typing-profile log is printed in `pre_process_record_user`, so it sees raw presses before any tap-hold decision; the recording runs on today's layout (mods on row 1), so home-row letters are plain keys and their rolls are natural.
- `bin/typing-profile` only suggests values; Etienne confirms them at the phase 1 stop before they replace the starting values.
- `tap_hold.c` keeps all tap-hold logic in one module (about 130 lines after the change), so `rules.mk`, `test.mk` and `bin/tap-hold-test` stay as they are for phase 2. `typing_profile.c` is a separate module because it is debug-only.
- NUMBERS r2c13 stays transparent, so `MINS_F13` also works on NUMBERS; digits in Flow Tap protect `10-5`.
- Ruby tests for `bin/typing-profile` live in `test/typing_profile/`; they run with `ruby -Ilib -Itest -e 'ARGV.each { |file| require File.expand_path(file) }' test/typing_profile/*_test.rb`.

## Integration points

- QMK core: `process_record_user`, `pre_process_record_user`, `LT()`, `tap_code16`, `register_code16`, `is_flow_tap_key`, `get_flow_tap_term`, Chordal Hold, Permissive Hold, the console (`CONSOLE_ENABLE`, `uprintf`, `qmk console`).
- QMK host test framework through `bin/tap-hold-test`.
- herdr-app `keys.json` live reload; escape hatch for a bad binding: `ctrl-alt-shift-escape`.
- Neovim (LazyVim), Karabiner-Elements, Homebrew, GNU Stow.
- GitHub: the parentheses issue on eirvandelden/keyboardio-config, approved text:

  > Title: Find a better place for the parentheses
  >
  > The left home-row outer key types `(` on tap and F13 on hold. NUMBERS has `(` `)` under the right ring and pinky. Neither is comfortable for Ruby, Markdown, JavaScript and LaTeX.
  >
  > Ideas: a palm-key symbol layer after Getreuer's "Designing a Symbol Layer" (https://getreuer.info/posts/keyboards/symbol-layer/), or combos.
  >
  > Done when `(` and `)` sit on a layer or keys that Etienne picks, and the keymap builds.

## Files that change

keyboardio-config (PR 1):

- `keyboards/keyboardio/model100/keymaps/eirvandelden/keymap.c` — BASE and NUMBERS layers, `process_record_user`, the `TYPING_PROFILE` call.
- `…/tap_hold.h`, `…/tap_hold.c` — F13 keys, `tap_hold_process_record`, `is_flow_tap_key`, `get_flow_tap_term`, widened roll rule.
- `…/typing_profile.h`, `…/typing_profile.c` (new) — the debug log.
- `…/config.h` — `TAPPING_TERM`, `SHIFT_FLOW_TAP_TERM`, confirmed values.
- `…/rules.mk` — `TYPING_PROFILE ?= no` and its conditional `SRC += typing_profile.c` and `OPT_DEFS += -DTYPING_PROFILE`.
- `test/tap_hold/test_keymap.c` — `process_record_user`.
- `test/tap_hold/test_tap_hold.cpp` — fixture records mods per typed key; new tests; `ShiftAfterLetterStillShifts` changes on purpose: its Shift press moves past `SHIFT_FLOW_TAP_TERM`.
- `bin/typing-profile`, `lib/typing_profile.rb` (new), `test/typing_profile/typing_profile_test.rb` (new), `test/typing_profile/fixtures/*.log` (new, synthetic).
- `docs/typing-practice.md` (new); `docs/qmk-migration.md` — typing profile, F13 keys, home-row mods, timing, the Shift Flow Tap window and its one-shot tap (rewrites the `ppp/` paragraph in "Dual-use timing"), parity text removed.
- `GLOSSARY.md` (new) — the domain terms above.
- Removed: `bin/keymap-parity`, `lib/keymap_parity.rb`, `lib/keymap_parity/`, `test/keymap_parity/`, `Chrysalis_Keyboardio-Model-100_layout.json`, `Chrysalis_Keyboardio-Model-01_layout.json`, `Chrysalis.pdf`.

dotfiles (PR 2):

- `docs/changes/semicolon-space-key/plan.md` (copy of the accepted plan).
- `herdr-app/.config/herdr-app/keys.json`, `test/herdr_app_keys_test.rb`, `GLOSSARY.md`, `herdr-app/.config/herdr-app/scripts/hand-off-plan.sh`, `herdr-app/.local/share/herdr-app-pane/panes.rb`, `agents/.agents/skills/dotfiles-maintenance/references/herdr-app-cores.md`, `agents/.agents/skills/plan/SKILL.md`.
- `neovim/.config/nvim/lua/config/options.lua`, `neovim/.config/nvim/lua/config/keymaps.lua`.
- `packages.conf` (`BREW_MACOS`, `STOW`); `karabiner/.config/karabiner/karabiner.json` and `karabiner/.config/karabiner/.gitignore` (new stow package).

## Order of work

Phase 0:

1. `brew reinstall qmk`; `qmk --version`; `qmk config -ro user.qmk_home`. Stop and ask if it still fails.
2. `gh issue create` with the approved parentheses text.

Phase 1 (keyboardio-config worktree `semicolon-space-key`):

3. Write `test/typing_profile/typing_profile_test.rb` (requires only `minitest/autorun` and `typing_profile`) for `TypingProfile.read` and `#report` on a synthetic log; run it, watch it fail.
4. Build `lib/typing_profile.rb` and `bin/typing-profile` until green; add `#suggestions` tests and code.
5. Add `typing_profile.c`/`.h`, the `rules.mk` option and the `keymap.c` call; `qmk compile` the default and the `-e TYPING_PROFILE=yes` build; check that the default build compiles no `typing_profile.o` and has no `-DTYPING_PROFILE`.
6. Write `docs/typing-practice.md`.
7. Stop for Etienne: flash the debug build, run `qmk console` into a log file outside the repository, type the practice text, flash the default build back, run `bin/typing-profile < log`, confirm the values, delete the raw log.

Phase 2:

8. Remove the parity tool, `test/test_helper.rb` and the Chrysalis files; update `docs/qmk-migration.md`.
9. Write the F13 host tests (`F13KeyTapTypesLeftParen` first), wire `test_keymap.c`; run `bin/tap-hold-test --gtest_filter='TapHold.F13*'`, watch them fail.
10. Add `LPRN_F13`/`MINS_F13` and `tap_hold_process_record`; make them pass.
11. Write the Flow Tap, Shift window, Shift one-shot tap, digit and roll tests, and move `ShiftAfterLetterStillShifts`'s Shift press past the Shift window; implement `is_flow_tap_key`, `get_flow_tap_term`, the Shift one-shot tap and the widened roll rule (`is_tap_hold`).
12. Write the home-row roll tests; change `keymap.c` (BASE, NUMBERS) and `config.h` with the confirmed values; run the full `bin/tap-hold-test` and `qmk compile`.
13. Update `docs/qmk-migration.md`; add `GLOSSARY.md`; run `clang-format --dry-run` on the C files and `rubocop` on the Ruby files.
14. Stop for the keyboard check: Etienne flashes and types the checklist (`claude`, `the`, `he`, `un`, `word?`, `Hello`, `well-known`, `foo(bar)`, `10-5`, left palm + `e` position gives `3`, left F13+space, right F13+space gives `- `, right F13 + `a n`, Ctrl+D, NAVIGATION Caps Lock toggles Caps Lock, holding `u` does not repeat). Tune `SHIFT_FLOW_TAP_TERM` on his report, with the tests kept green, at most two rounds. If misfires remain, revert the home-row move and the NUMBERS swap (mods stay on row 1), keep the F13 keys and the typing profile, and say so in the PR body. Record the evidence.
15. Review, then deliver PR 1.

Phase 3 (dotfiles worktree `semicolon-space-key`):

16. Commit the copy of the accepted plan.
17. Change `test/herdr_app_keys_test.rb` to the `f13 ` sequences; run it, watch it fail; change `keys.json`; run it green.
18. Update `GLOSSARY.md`, the script and test comments, the two skill files, and the neovim leader; `grep -rnE '`; (shift-)?[^`]+`' --exclude-dir=.worktrees --exclude-dir=.git .` lists every remaining hit, and each one must be a false positive, such as a closing backtick followed by `;`, or a description of Zed's or neovim's own `;` leader; check in neovim that `:lua print(vim.g.mapleader)` prints `;`, that `:map ;` lists no plugin mapping that shadows the leader, and that `; b d` deletes the buffer; stop and ask if a plugin takes `;`.
19. Read the Jomaa vendor and product IDs (`hidutil list` or System Information) and the Model 100's IDs; write the `karabiner` package, its rules and `.gitignore`; add `karabiner-elements` to `BREW_MACOS` and `karabiner` to `STOW`; move any existing `~/.config/karabiner` aside, `stow karabiner`, then `brew install --cask karabiner-elements`; Etienne approves the driver and input monitoring.
20. Check in herdr-app (F13 then `t` opens a tab; `; t` typed in a terminal pane reaches it) and neovim, and on the Jomaa and the built-in keyboard; record the evidence; review; deliver PR 2.

## Risks

- Home-row mods misfire in fast typing; the typing profile, the widened roll rule, Flow Tap and the keyboard check reduce it, and `SHIFT_FLOW_TAP_TERM` stays tunable.
- F13 is not available within the Flow Tap window after typing a letter; a deliberate F13 chord needs a short pause.
- `(` and `-` no longer auto-repeat.
- A same-hand F13 + mod chord needs both keys held for `TAPPING_TERM`.
- The typing log is a keylogger: only a practice text, only the debug build, raw log deleted after analysis.
- The host tests do not compile `keymap.c`; key positions and the `process_record_user` call are checked by `qmk compile` and the keyboard check.
- Karabiner tap-hold is time-based and has no Chordal Hold; a fast `-` roll on the Mac keyboards may misfire. The acceptance criterion for `well-known` on the Jomaa guards it.
- A neovim plugin may map `;` itself and shadow the leader; step 18 checks `:map ;` and stops if one does. Neovim loses `;` (repeat `f`/`t`), which the herdr-app reservation already took.
- A bad herdr-app binding can lock the window; `ctrl-alt-shift-escape` is the escape.
- Ctrl+S remains at r3c6; nothing else is removed.

## Proof

Phase 1:

- `bin/typing-profile` prints gaps, overlaps, tap lengths and three suggestions → `test/typing_profile/typing_profile_test.rb` `test_report_lists_gaps_overlaps_and_tap_lengths_per_finger`, `test_suggestions_derive_from_the_measured_percentiles`
- The default build logs no key events → check: `qmk compile -kb keyboardio/model100 -km eirvandelden` builds no `typing_profile.o` and passes no `-DTYPING_PROFILE`; Etienne's `qmk console` shows no `tp` lines on the default build
- The debug build prints raw events → check: Etienne's recording session log

Phase 2:

- Left F13 key: tap types `(` → `test/tap_hold/test_tap_hold.cpp` `TapHold.F13KeyTapTypesLeftParen`
- Right F13 key: tap types `-` → `TapHold.F13KeyTapTypesMinus`
- Held F13 key sends F13 until release → `TapHold.F13KeyHeldAloneSendsF13`, `TapHold.F13KeyWithOppositeHandKeySendsF13Chord`
- Same-hand chord types the symbol → `TapHold.F13KeyWithSameHandKeyTypesParen`, `TapHold.F13KeyWithSameHandKeyTypesMinus`
- `well-known` and `foo(bar)` fast never send F13 → `TapHold.WellKnownFastNeverSendsF13`, `TapHold.FooParenBarFastNeverSendsF13`, `TapHold.ParenRollAfterPauseNeverSendsF13`
- Home-row rolls type letters → `TapHold.TheRollAfterPauseTypesLetters`, `TapHold.TheAfterSpaceTypesLetters`, `TapHold.OnRollTypesLetters`, `TapHold.SameHandHomeRowPairsTypeLetters`, `TapHold.ShRollWithNestedLeftKeyTypesLetters`
- Ctrl+D from `a` held → `TapHold.HomeRowCtrlChordSendsCtrl`
- No stray capital in fast rolls; deliberate Shift after the window → `TapHold.HomeRowShiftInsideShiftWindowTypesLetter`, `TapHold.HomeRowShiftAfterShiftWindowShifts`
- `10-5` fast gives no mod and no F13 → `TapHold.DigitsFastNeverTriggerModsOrF13`
- Invariant I2, one character per tap, enforced by `tap_hold_process_record` → `TapHold.FlowTappedF13KeySendsOneCharacterWhileHeld`, `TapHold.FlowTappedShiftHeldDoesNotRepeat`
- Invariant I3/I4, Flow Tap set and windows, enforced by `is_flow_tap_key`/`get_flow_tap_term` → `TapHold.IsFlowTapKeyAcceptsF13KeysDigitsAndLetters`, `TapHold.GetFlowTapTermGivesShiftItsOwnWindow`, `TapHold.ModTapAfterMinusIsFlowTapped`
- Invariant I6, other keys pass through → `TapHold.ProcessRecordPassesOtherKeysThrough`
- The existing `TapHold` tests stay green (roll rule, Claude cases), except `ShiftAfterLetterStillShifts`, which changes on purpose: its Shift press moves past the Shift window
- Keymap builds, no parity tool or Chrysalis file → check: `qmk compile -kb keyboardio/model100 -km eirvandelden` exits 0; `ls bin lib test` shows no parity file
- Typing feel, palm + `e` gives `3`, right F13 + space gives `- `, NAVIGATION Caps Lock still toggles Caps Lock → check: Etienne's keyboard-check checklist (step 14), recorded with `delivery-evidence`

Phase 3:

- herdr-app F13 sequences, `; ;` gone → `test/herdr_app_keys_test.rb` (updated expected sequences)
- F13 then `t` opens a tab in herdr-app; `; t` typed in a terminal pane reaches the terminal; neovim `; b d` deletes the buffer; no herdr-app `; x` sequence left in the docs → check: manual and the step 18 grep, recorded with `delivery-evidence`
- Mac keyboards tap-hold, Model 100 excluded → check: Karabiner-EventViewer and typing on the Jomaa and the built-in keyboard, recorded with `delivery-evidence`

Per changed file, the unit tests expected:

- `tap_hold.c`: `TapHold.FlowTappedShiftHeldDoesNotRepeat`, `TapHold.IsFlowTapKeyAcceptsF13KeysDigitsAndLetters`, `TapHold.GetFlowTapTermGivesShiftItsOwnWindow`, `TapHold.ProcessRecordPassesOtherKeysThrough`, plus the integration tests above.
- `lib/typing_profile.rb`: `test_read_parses_down_and_up_events`, `test_read_accepts_lines_with_the_qmk_console_prefix`, `test_read_skips_lines_that_are_not_key_events`, `test_fingers_map_every_matrix_position_to_a_hand_and_finger`, `test_report_lists_gaps_overlaps_and_tap_lengths_per_finger`, `test_suggestions_derive_from_the_measured_percentiles`, `test_empty_log_is_refused_with_a_readable_message`.
- `typing_profile.c`: no host test (debug-only print); checked by the recording session.

Test setup: host tests use QMK's `TestFixture` and `KeymapKey` with the real keycodes (`LPRN_F13`, `MINS_F13`, the home-row mod-taps) on test rows 0–1 (left) and 2–3 (right); the fixture records the mods byte with each typed key; F13 tests assert that `KC_F13` and Ctrl/Alt/Cmd are absent, not that all mods are 0 (the `(` tap carries Shift). Ruby tests use small synthetic logs in `test/typing_profile/fixtures/`, never a real recording.

---
Domain skills applied: software-design, diagrams, glossary, dependencies (Karabiner, approved).

## Critique

### Round 1 (Claude, opus, fresh session)

- The Shift Flow Tap window brings back `ppp/` repeat for a flow-tapped `u`/`h` held down, and breaks `ShiftAfterLetterStillShifts` (`test/tap_hold/test_tap_hold.cpp:284-314`) while the Proof claimed all existing tests stay green → fixed (I2 and `tap_hold_process_record` now cover Shift mod-taps as one-shot taps; `TapHold.FlowTappedShiftHeldDoesNotRepeat` added; `ShiftAfterLetterStillShifts` named as changing on purpose; the `ppp/` paragraph in `docs/qmk-migration.md` is rewritten)
- The Model 100 keyboard definition turns the console on in every build (`keyboard.json:117`), so "default build has no console" cannot pass, and `#ifdef TYPING_PROFILE` needs `OPT_DEFS` → fixed (I7, step 5, the acceptance criterion and the Proof now check for no `typing_profile.o`, no `-DTYPING_PROFILE` and no `tp` lines; `rules.mk` adds `OPT_DEFS += -DTYPING_PROFILE`)
- QMK's `is_mt_or_lt` is `static` in `action_tapping.c:86` and cannot be called from `tap_hold.c` → fixed (the design names a local `is_tap_hold` with `IS_QK_MOD_TAP || IS_QK_LAYER_TAP`)
- Stowing a single `karabiner.json` conflicts with files Karabiner writes, step 19 had the wrong order, `STOW` was missing, and `device_if` does not stop Karabiner grabbing the Model 100 → fixed (the package links the whole directory with `automatic_backups/` gitignored; `karabiner` joins `STOW`; device IDs are read before the install; stow runs before the first Karabiner start; the Model 100 is ignored under `devices`)
- Several dotfiles files quote `; x` leader sequences that the plan did not name → fixed (`herdr-app-cores.md`, `agents/.agents/skills/plan/SKILL.md` and the test comments are added; step 18 runs a grep and reviews every hit)
- The log format did not name a timer (the 16-bit event time wraps every 65.5 s), had no matrix-to-finger mapping, ignored the `qmk console` prefix, and mixed LAYOUT names with matrix coordinates → fixed (`timer_read32`; `TypingProfile::FINGERS`; a console-prefix parser test; matrix coordinates next to the r/c names)
- Four acceptance criteria had no Proof line (NAVIGATION Caps Lock, `; t` in a terminal, palm + `e` gives `3`, right F13 + space) → fixed (added to the step 14 and step 20 checklists and to the Proof; `TapHold.F13KeyWithSameHandKeyTypesMinus` added)
- The NUMBERS decision gave "mods on the home row on every layer" as its reason while NAVIGATION keeps row-1 mod-taps → fixed (the reason now says BASE and NUMBERS; NAVIGATION's row-1 mod-taps are listed under Out of scope)
- Phase 1 tests could depend on `test/test_helper.rb`, which phase 2 deletes → fixed (the typing-profile tests require only `minitest/autorun` and `typing_profile`; step 8 deletes the helper without a condition)
