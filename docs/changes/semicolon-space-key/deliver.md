# Delivery account: semicolon-space-key (keyboardio-config, PR 1)

Plan: `docs/changes/semicolon-space-key/plan.md`, accepted 2026-12-10, `Delivery: autonomous`, `Codex review: no`. This account covers phases 0–2 (this repository). Phase 3 (dotfiles: herdr-app `keys.json`, the neovim leader, Karabiner) is a separate pull request.

## Behaviour delivered

- The outer home-row keys of the Model 100 tap `(` and `-` and send F13 when held (`LPRN_F13`, `MINS_F13`). A same-hand key pressed within `TAPPING_TERM` keeps the tap.
- The home-row mods sit on the home row: `a o e u` and `h t n s` (Ctrl, Alt, Cmd, Shift, mirrored). Row 1 is plain.
- NUMBERS has its digits with the same mods on the home row, and `! @ # $ %` / `^ & * ( )` above them.
- Timing comes from a recording of Etienne's typing: `TAPPING_TERM` 250 ms, `FLOW_TAP_TERM` 200 ms, `SHIFT_FLOW_TAP_TERM` 150 ms. Digits and the F13 keys join Flow Tap. A flow-tapped Shift or F13 key never auto-repeats.
- A `TYPING_PROFILE` debug build (off by default) logs key timing to the console. `bin/typing-profile` turns a log into per-finger statistics and suggested timing values.
- The keymap parity tool and the Chrysalis files are removed.

## Evidence and check results

- Host tap-hold tests (`bin/tap-hold-test`): 35/35 pass.
- Typing-profile Ruby tests: 8/8 pass.
- rubocop, `clang-format --dry-run --Werror` and markdownlint: clean.
- `qmk compile -kb keyboardio/model100 -km eirvandelden`: builds.
- Keyboard check (plan step 14), by Etienne on 2026-12-11 with the `bf050b5` build (byte-identical to the build at HEAD; no firmware file changed after it), logged in a browser key tester: `claude`, `the` after a pause, `he`, `un`, `well-known` and `a - b` gave plain characters with no mods and no F13. `word?` and `Hello` with home-row Shift were correct. Holding `u` or `h` alone gave Shift only, with no repeat. Tapping the outer keys gave `(` and `-`. Left F13 + Space and right F13 + `a` held F13 through the chord. Hold `a` + `d` gave Ctrl+D. Palm + `e` gave `3`. `10-5` fast gave `10-5`. NAVIGATION Caps Lock toggled. No tuning round was needed.

## Review outcome

Six Claude reviewer rounds (`review.md`).

- Round 1: 2 Important, 5 Nit. Fixed:
  - The test fixture was hidden by the global `*.log` ignore.
  - The typing profile mislabelled the palm keys and the inner index column.
  - `send` was used for dispatch.
  - Overlaps were O(n²); now one pass, with the same report on the real log.
  - `TypingProfile`'s constructor and events were public.
  - Two stale doc sentences.
- Rounds 2–5: 1 Important, 4 Nit, all documentation. All were stale mentions of the removed Chrysalis files, or of the leader after the plan update of 2026-12-11.
- Round 6: no findings.

## Deviations and limitations

- Plan update, 2026-12-11, on Etienne's instruction: F13 is only the herdr-app leader. Zed keeps `;`, and neovim's leader moves from Space to `;` in phase 3.
- Plan criterion reworded: holding the right F13 key and tapping Space gives `- ` only when Space comes within 250 ms. A longer hold gives F13 + Space, so the right pinky can start F13 + Space.
- Etienne keeps the raw typing log on his Mac, outside any repository, for issue #16. The plan said to delete it. Only summary statistics are committed.
- Key events reach the firmware in about 30 ms batches (#17), so the profile's times carry about 30 ms of error.
- F13 + Space does not open Space finder until the dotfiles pull request binds F13 in herdr-app.
- `(` and `-` no longer auto-repeat. NUMBERS `(` `)` moved up one row.
- Issues: #16 started as the phase 0 parentheses issue and was widened to hard-to-reach symbols, with the per-symbol reach times. #17 (30 ms batches) is new.
