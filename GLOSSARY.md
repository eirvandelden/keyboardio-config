# Glossary

- **F13 key** — a base-layer `LT(0, kc)` key that types its symbol on a tap and holds F13 on a hold: `LPRN_F13` (left home-row outer key, `(`) and `MINS_F13` (right home-row outer key, `-`).
- **Home-row mod** — a mod-tap on row 2 of the base layer (`a` Ctrl, `o` Alt, `e` Cmd, `u` Shift / `h` Shift, `t` Cmd, `n` Alt, `s` Ctrl), or a symbol key on the home row of the symbol layer.
- **Leader** — the key that starts every herdr-app shortcut sequence: F13. Zed keeps `;` as its own leader, and neovim's leader moves from Space to `;`.
- **F13+Space key** — the left inner bottom key (QMK matrix `[2,1]`, Kaleidoscope r2c6), keycode `F13_SPC` (`QK_MACRO_0`): one press sends F13 down, Space down, Space up, F13 up; release sends nothing; every layer. Not an **F13 key**, not a **Tap-hold key**.
- **Shift Flow Tap window** — the Flow Tap time for Shift mod-taps, `SHIFT_FLOW_TAP_TERM`, separate from `FLOW_TAP_TERM`.
- **Tap-hold key** — a mod-tap or a layer-tap; the same-hand roll rule in `tap_hold.c` counts these.
- **Typing profile** — the timing statistics of Etienne's typing, from a console log of the `TYPING_PROFILE` debug build.
- **Cleared key** — a key that lost its symbol: on an upper layer it is `_______` and shows the key of the layer below; on the base layer it is `XXXXXXX` and sends nothing.
- **Outer key** — the first or last key of rows 1–3 on either half of the Model 100.
- **Symbol key** — a tap-hold key named in `tap_hold.h` after the symbol it types on a tap: the two F13 keys and the eight home-row keys of the symbol layer (`TILD_CTL` … `ASTR_CTL`). A tap-hold keycode cannot store a shifted symbol, so `tap_character()` sends the tap of those that need Shift; QMK taps `EQL_CMD` and `SLSH_ALT` itself.
- **Symbol layer** — the layer held by the left palm key, or locked by the top-right key: plain digits on the top letter row, symbol keys with home-row mods on the home row, and the other programming symbols on the bottom row and outer keys; `SYMBOLS` in code. Avoid: numbers layer.
