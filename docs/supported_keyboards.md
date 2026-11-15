# Supported keyboards

The `LAYOUT_*` names below are QMK layout macros — pass one to `generator.sh -layout <LAYOUT>` to skip auto-detection when the board exposes multiple matching layouts.

The following physical layouts are supported:

- `LAYOUT_split_3x5_2`
- `LAYOUT_split_3x5_3`
- `LAYOUT_split_3x5_3_ex2` (4 extra inner-column keys — see [Inner-column extensions](#inner-column-extensions-_ex2-layouts))
- `LAYOUT_split_3x6_3`
- `LAYOUT_split_3x6_3_ex2` (4 extra inner-column keys — see [Inner-column extensions](#inner-column-extensions-_ex2-layouts))
- `LAYOUT_ortho_4x10`
- `LAYOUT_ortho_4x12`
- `LAYOUT_ortho_5x10`
- `LAYOUT_ortho_5x12`
- `LAYOUT_planck_mit` (Arsenik thumb keys, 8 extra bottom-row keys — see [Planck MIT / Preonic 1x2uC](#planck-mit--preonic-1x2uc))
- `LAYOUT_preonic_1x2uC` (Arsenik thumb keys, 8 extra bottom-row keys — see [Planck MIT / Preonic 1x2uC](#planck-mit--preonic-1x2uc))
- `LAYOUT_preonic_2x2u` (2×3 or 2×2 thumb keys — see [Preonic 2x2u](#preonic-2x2u))
- `LAYOUT_planck_grid`
- `LAYOUT_keebio_iris`
- `LAYOUT_keyboardio_atreus` (8 keys beyond the spec — see [Atreus](#atreus))
- `LAYOUT` on Lily58 (all variants: `rev1`, `light`, `lite_rev3`, `glow_enc`, `r2g` — see [Lily58](#lily58))
- `LAYOUT` on Sofle (all variants: `sofle/rev1`, `sofle/keyhive`, `sofle_choc`, `sofle_pico`, `splitkb/aurora/sofle_v2`, `mechboards/sofle/pro`, `keebart/sofle_choc_pro` — see [Sofle](#sofle))
- `LAYOUT` on Silakka54 (top row is an [upper row](#upper-row))
- `LAYOUT_ergodox_pretty` (22 keys beyond the spec — see [Ergodox](#ergodox))

If your keyboard is not listed, you can add its layout to `shared/layouts.h` or [open an issue](https://github.com/OneDeadKey/qmk-config-aekeynox/issues) for help.

## Upper row

Selenium is a 42-key spec, no 5th row. Still, for boards with a 5th upper row, the keymap does carry an extra `UR_*` upper row.

Defaults to `=` `1`…`0` `-`.

Override in your keymap's `options.h`:

```c
#define UR_OL  KC_EQL   // left  outer key
#define UR_1   KC_1     // … UR_2 … UR_9, UR_0
#define UR_OR  KC_MINS  // right outer key
```

## Outer column

Selenium is a 42-key spec, no 6th column. Still, for boards with a 6th outer column, the keymap does carry an extra `OC_*` outer column.

Defaults to :

| Left | Right|
|-------------|--------------|
| `tab`| `backspace` |
| `escape` | `enter` |
| `left shift` | `right shift` |

Override in your keymap's `options.h`:

```c
#define OC_TL  KC_TAB   // top left
#define OC_TR  KC_BSPC  // top right
#define OC_ML  KC_ESC   // middle left
#define OC_MR  KC_ENT   // middle right
#define OC_BL  KC_LSFT  // bottom left
#define OC_BR  KC_RSFT  // bottom right
```

`XX` makes a key inert.

## Lily58

58 keys: 4 rows of 6, 1 inner-corner key and 4 thumbs per side.

Lily58 has **4 keys beyond** the 42-key Selenium spec: 1 inner-corner key per side (below the home row) and 1 extra outermost thumb per side.
They default to `KC_NO` (inert). Override in your keymap's `options.h`:

```c
#define ODK_EXT_INNER_L     KC_LBRC  // left  inner corner
#define ODK_EXT_INNER_R     KC_RBRC  // right inner corner
#define ODK_EXT_THUMB_OUT_L KC_LCTL  // left  outermost thumb
#define ODK_EXT_THUMB_OUT_R KC_RCTL  // right outermost thumb
```

Lily58's top row is an [upper row](#upper-row).

## Sofle

60 keys, Lily58 + 1 extra outermost thumb per side.

Sofle adds **2 more keys** to the Lily58 layout — an extra outermost thumb per side (matrix `[4,0]` left, `[9,0]` right).
On most Sofle builds, that position is a rotary encoder press.

Everything from the [Lily58](#lily58) section applies, plus two more override slots:

```c
#define ODK_EXT_THUMB_FAR_L KC_MUTE  // left  outermost thumb (encoder press)
#define ODK_EXT_THUMB_FAR_R KC_MPLY  // right outermost thumb (encoder press)
```

**`keebart/sofle_choc_pro` needs a manual override.** Unlike other Sofle variants, this board reports its layout to QMK as `LAYOUT_split_4x6_5` — a generic community-shared name that means a different physical layout on non-Sofle boards. The generator refuses to auto-bind it to avoid producing wrong keymaps elsewhere. Pass `-layout LAYOUT_sofle` to force the Sofle layout:

```bash
./generator.sh -src ./selenium -kb keebart/sofle_choc_pro -layout LAYOUT_sofle --copy
```

## Inner-column extensions (`_ex2` layouts)

Boards that expose an `_ex2` variant have **4 extra physical keys** — 2 per side, stacked as a short inner column on the top and middle rows.
These keys are outside the Selenium spec, so they default to `KC_NO` (inert).

Known boards:

- [Corne v4](https://github.com/foostan/crkbd) — `LAYOUT_split_3x6_3_ex2`
- [cornifi](https://github.com/v3lmx/cornifi) — `LAYOUT_split_3x5_3_ex2`

To bind the extra keys, add to your keymap's `options.h` before generating:

```c
#define ODK_EXT_LT KC_TAB   // left  inner-top
#define ODK_EXT_LB KC_LCTL  // left  inner-middle
#define ODK_EXT_RT KC_BSPC  // right inner-top
#define ODK_EXT_RB KC_RSFT  // right inner-middle
```

The bound keycode is the same across all layers.

## Atreus

44 keys (Keyboard.io Atreus), exposed by QMK as `LAYOUT_keyboardio_atreus`.

Atreus has **8 keys beyond** the 42-key Selenium spec: 1 inner-corner key per side (between the home block and the thumb cluster) and 3 extra thumb keys per side.
They default to `KC_NO` (inert). Override in your keymap's `options.h`:

```c
#define ODK_EXT_INNER_L         KC_LBRC  // left  inner corner
#define ODK_EXT_INNER_R         KC_RBRC  // right inner corner
#define ODK_EXT_THUMB_OUT_L     KC_LCTL  // left  outer thumb
#define ODK_EXT_THUMB_OUT_R     KC_RCTL  // right outer thumb
#define ODK_EXT_THUMB_FAR_L     KC_LALT  // left  far thumb
#define ODK_EXT_THUMB_FAR_R     KC_RALT  // right far thumb
#define ODK_EXT_THUMB_FAR_EXT_L KC_LGUI  // left  outermost thumb
#define ODK_EXT_THUMB_FAR_EXT_R KC_RGUI  // right outermost thumb
```

`ODK_EXT_INNER_*`, `ODK_EXT_THUMB_OUT_*` and `ODK_EXT_THUMB_FAR_*` are shared with [Lily58](#lily58) / [Sofle](#sofle).
`ODK_EXT_THUMB_FAR_EXT_L` and `ODK_EXT_THUMB_FAR_EXT_R` are Atreus-only.

## Planck MIT / Preonic 1x2uC

47 keys, exposed by QMK as `LAYOUT_planck_mit`.
Preonic with a centered 2u spacebar (59 keys, `LAYOUT_preonic_1x2uC`) shares the same bottom row, and its top row is an [upper row](#upper-row).

The 2u spacebar sits between two thumb keys, so the keymap uses the [Arsenik](https://github.com/OneDeadKey/arsenik) thumb keys instead of Selenium's: Shift/Backspace, Nav/Space, Symbols/Enter, with home-row mods. The `HT_*` hold-tap configs and `LEFT_HAND_SPACE` don't apply.

Both have **8 keys beyond** the spec: the 4 bottom-row keys on each side of the thumb keys.
Numbered from the outer edge, they default to:

| Macro               | Default   | Position                    |
| ------------------- | --------- | --------------------------- |
| `ODK_EXT_BOTTOM_L1` | `KC_NO`   | left outermost              |
| `ODK_EXT_BOTTOM_L2` | `KC_LCTL` |                             |
| `ODK_EXT_BOTTOM_L3` | `KC_LALT` |                             |
| `ODK_EXT_BOTTOM_L4` | `KC_LGUI` | next to the left thumb key  |
| `ODK_EXT_BOTTOM_R4` | `KC_LEFT` | next to the right thumb key |
| `ODK_EXT_BOTTOM_R3` | `KC_DOWN` |                             |
| `ODK_EXT_BOTTOM_R2` | `KC_UP`   |                             |
| `ODK_EXT_BOTTOM_R1` | `KC_RGHT` | right outermost             |

Override any of them in your keymap's `options.h`:

```c
#define ODK_EXT_BOTTOM_L1 KC_ESC  // left outermost
```

The bound keycode is the same across all layers.

## Preonic 2x2u

58 keys, exposed by QMK as `LAYOUT_preonic_2x2u` (`preonic/rev3`). The top row is an [upper row](#upper-row).

The bottom row has one 2u key per side, and the keymap uses Selenium thumb keys. Pick one of the two thumb setups:

| Setup         | `options.h`               | Left thumbs | Right thumbs | Hold-tap configs    |
| ------------- | ------------------------- | ----------- | ------------ | ------------------- |
| 2×3           | —                         | x2, x3, 2u  | 2u, x8, x9   | all `HT_*`          |
| 2×2           | `#define FOUR_THUMB_KEYS` | x3, 2u      | 2u, x8       | `HT_TWO_THUMB_KEYS` |

The remaining bottom-row keys use the [Planck MIT / Preonic 1x2uC](#planck-mit--preonic-1x2uc) `ODK_EXT_BOTTOM_*` macros, numbered from the outer edge: `L1`–`L2` / `R2`–`R1` in 2×3, `L1`–`L3` / `R3`–`R1` in 2×2.

## Ergodox

78 keys, exposed  by  QMK as `LAYOUT_ergodox_pretty`: a 4x6 clusters with an additional 3 inner index keys, 5 bottom keys and 6 thumb keys per side. These keys are outside the Selenium spec, so they default to `KC_NO` (inert).

- The [upper row](#upper-row) enabled by defining the `UR_xx` keys
- The [outer column](#outer-column) enabled by defining the `OC_xx` keys
- The 3 selenium thumb keys are mapped on the innermost bottom keys and the two 2u thumb keys : see the rationale[^ergodox-thumb]
- The extra 3 inner index keys per side labelled `ODK_EXT_INNER_{L,R}{T,M,B}` 
```c
#define ODK_EXT_INNER_LT KC_NO
#define ODK_EXT_INNER_LM KC_NO
#define ODK_EXT_INNER_LB KC_NO

#define ODK_EXT_INNER_RT KC_NO
#define ODK_EXT_INNER_RM KC_NO
#define ODK_EXT_INNER_RB KC_NO
```
- The extra 4 outer bottom keys per side labelled `ODK_EXT_BOTTOM_{L,R}{1..4}`
```c
#define ODK_EXT_BOTTOM_L1 KC_NO
#define ODK_EXT_BOTTOM_L2 KC_NO
#define ODK_EXT_BOTTOM_L3 KC_NO
#define ODK_EXT_BOTTOM_L4 KC_NO

#define ODK_EXT_BOTTOM_R1 KC_NO
#define ODK_EXT_BOTTOM_R2 KC_NO
#define ODK_EXT_BOTTOM_R3 KC_NO
#define ODK_EXT_BOTTOM_R4 KC_NO
```
- The two upper thumb keys are labelled `ODK_EXT_THUMB_TOP_{L,R}{1,2}`
- The two inner thumb keys are labellnd `ODK_EXT_THUMB_{MID,BOT}_{L,R}`

```c
#define ODK_EXT_THUMB_TOP_L1 KC_NO
#define ODK_EXT_THUMB_TOP_L2 KC_NO
#define ODK_EXT_THUMB_MID_L KC_NO
#define ODK_EXT_THUMB_BOT_L KC_NO

#define ODK_EXT_THUMB_TOP_R1 KC_NO
#define ODK_EXT_THUMB_TOP_R2 KC_NO
#define ODK_EXT_THUMB_MID_R KC_NO
#define ODK_EXT_THUMB_BOT_R KC_NO
```

Left side visualisation :

```c
// ,------------------------------------------------------.
// | UR_OL  | UR_1 | UR_2 | UR_3 | UR_4 | UR_5 | INNER_LT |
// |--------+------+------+------+------+-----------------|
// | LOUT1  | L21  | L22  | L23  | L24  | L25  | INNER_LM |
// |--------+------+------+------+------+------|          |
// | LOUT2  | L31  | L32  | L33  | L34  | L35  |----------|
// |--------+------+------+------+------+------| INNER_LB |
// | LOUT3  | L41  | L42  | L43  | L44  | L45  |          |
// `--------+------+------+------+------+-----------------'
//   |        BOTTOM_L{1..4}     | LT1  |
//   `----------------------------------'
//                                      ,-----------------.
//                                      |TH_TOP_1|TH_TOP_2|
//                               ,------|--------|--------|
//                               |      |        | TH_MID |
//                               | LT2  | LT3    |--------|
//                               |      |        | TH_BOT |
//                               `------------------------'
```


[^ergodox-thumb]: « The thumb keys placement may seem a bit strange at first glance, but based on my years with an ergodox, the innermost bottom keys are in reality way more accessible as thumb keys than index ones, akin to `Alt{Gr}` on a standard keyboard. The outermost bottom thumb key, while relatively accessible, puts the thumb on an almost right angle compared to the other fingers, and you can feel the extension through your wrist : I would not put a key used more than a couple times per hour on it. As much as I understand the oddity of this, I think using the 3 "official" thumbs instead of shifting them to the outside as proposed would hurt the ergonomics of the layout. » https://github.com/OneDeadKey/qmk-config-aekeynox/pull/44#discussion_r4592503862
