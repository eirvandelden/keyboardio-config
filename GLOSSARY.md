# Glossary

- **F13 key** — a base-layer `LT(0, kc)` key that types its symbol on a tap and holds F13 on a hold: `LPRN_F13` (left home-row outer key, `(`) and `MINS_F13` (right home-row outer key, `-`).
- **Home-row mod** — a mod-tap on row 2 of the base layer (`a` Ctrl, `o` Alt, `e` Cmd, `u` Shift / `h` Shift, `t` Cmd, `n` Alt, `s` Ctrl), or on row 2 of NUMBERS with digits.
- **Leader** — the key that starts every herdr-app shortcut sequence: F13. Zed keeps `;` as its own leader, and neovim's leader moves from Space to `;`.
- **Shift Flow Tap window** — the Flow Tap time for Shift mod-taps, `SHIFT_FLOW_TAP_TERM`, separate from `FLOW_TAP_TERM`.
- **Tap-hold key** — a mod-tap or a layer-tap; the same-hand roll rule in `tap_hold.c` counts these.
- **Typing profile** — the timing statistics of Etienne's typing, from a console log of the `TYPING_PROFILE` debug build.
- **Cleared key** — a key that lost its symbol: on an upper layer it is `_______` and shows the key of the layer below; on the base layer it is `XXXXXXX` and sends nothing.
- **Outer key** — the first or last key of rows 1–3 on either half of the Model 100.
- **Symbol layer** — the layer held by the left palm key, or locked by the top-right key, with the digits and their mod-taps and the programming symbols; `SYMBOLS` in code. Avoid: numbers layer.
