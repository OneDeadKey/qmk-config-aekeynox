#pragma once

#include "../shared/keycodes_aekeynox.h"
#include "../shared/layouts.h"

// Symbols layer access
#define SYMBOLS            MO(_symbols)
#define SYMBOLS_T(keycode) LT(_symbols, keycode)

// Currency symbol (S_MONEY equivalent from ZMK aliases — locale-dependent)
#if defined KB_LAYOUT_ERGOL || defined KB_LAYOUT_ERGLACE
#    define AS_MONEY S(KC_1) // € on Ergol/Erglace
#elif defined KB_LAYOUT_AZERTY
#    define AS_MONEY ALGR(KC_E) // € on AZERTY
#elif defined KB_LAYOUT_BEPO
#    define AS_MONEY BP_EURO // € on Bepo
#elif defined KB_LAYOUT_BEPOLAR
#    define AS_MONEY S(KC_BSLS) // € on Bepolar
#else
#    define AS_MONEY AS(DLR) // $ on QWERTY/Lafayette
#endif

// Caps Word, per host layout: keys it shifts, and keys that continue it unshifted.
// Every other key ends the word, except numbers, Delete and Backspace.
#if defined KB_LAYOUT_QWERTY
#    define CAPS_WORD_SHIFT_CASES case KC_A ... KC_Z:
#    define CAPS_WORD_CONTINUE_CASES
#elif defined KB_LAYOUT_QWERTY_LAFAYETTE
#    define CAPS_WORD_SHIFT_CASES    case KC_A ... KC_Z:
#    define CAPS_WORD_CONTINUE_CASES case KC_SCLN: case KC_MINS:
#elif defined KB_LAYOUT_AZERTY
#    define CAPS_WORD_SHIFT_CASES \
        case KC_A ... KC_L: case KC_N ... KC_Z: case KC_SCLN:
#    ifdef MAC_MODIFIERS
#        define AZERTY_DEAD_TILDE_GRAVE case RALT(KC_N): case KC_NUHS:
#    else
#        define AZERTY_DEAD_TILDE_GRAVE case RALT(KC_2): case RALT(KC_7):
#    endif
#    define CAPS_WORD_CONTINUE_CASES \
        case KC_1: case KC_2: case KC_4: case KC_6 ... KC_0: case KC_QUOT: \
        case KC_LBRC: case S(KC_LBRC): AZERTY_DEAD_TILDE_GRAVE
#elif defined KB_LAYOUT_ERGOL
#    define CAPS_WORD_SHIFT_CASES \
        case KC_Q: case KC_W: case KC_E: case KC_R: case KC_T: \
        case KC_Y: case KC_U: case KC_I: case KC_P: \
        case KC_A: case KC_S: case KC_D: case KC_F: case KC_G: \
        case KC_H: case KC_J: case KC_K: case KC_L: case KC_SCLN: \
        case KC_Z: case KC_X: case KC_V: case KC_B: \
        case KC_M: case KC_COMM: case KC_SLSH:
#    define CAPS_WORD_CONTINUE_CASES case KC_O: case KC_C:
#elif defined KB_LAYOUT_ERGLACE
#    define CAPS_WORD_SHIFT_CASES \
        case KC_Q: case KC_E: case KC_R: case KC_T: \
        case KC_Y: case KC_U: case KC_I: case KC_O: case KC_P: \
        case KC_A: case KC_S: case KC_D: case KC_F: \
        case KC_H: case KC_J: case KC_K: case KC_L: case KC_SCLN: \
        case KC_Z: case KC_V: case KC_B: \
        case KC_N: case KC_M: case KC_COMM: case KC_DOT: case KC_SLSH:
#    define CAPS_WORD_CONTINUE_CASES case KC_C: case KC_W:
#elif defined KB_LAYOUT_BEPO
#    define CAPS_WORD_SHIFT_CASES \
        case KC_Q: case KC_W: case KC_E: case KC_R: case KC_T: \
        case KC_U: case KC_I: case KC_O: case KC_P: case KC_LBRC: case KC_RBRC: \
        case KC_A: case KC_S: case KC_D: case KC_F: \
        case KC_H: case KC_J: case KC_K: case KC_L: case KC_SCLN: case KC_QUOT: case KC_BSLS: \
        case KC_NUBS: case KC_Z: case KC_X: case KC_C: case KC_B: \
        case KC_M: case KC_COMM: case KC_DOT: case KC_SLSH:
#    define CAPS_WORD_CONTINUE_CASES case KC_Y: case KC_N:
#elif defined KB_LAYOUT_BEPOLAR
#    define CAPS_WORD_SHIFT_CASES \
        case KC_A ... KC_Z: case KC_SCLN: case KC_COMM: case KC_DOT: case KC_SLSH:
#    define CAPS_WORD_CONTINUE_CASES
#elif defined KB_LAYOUT_DVORAK
#    define CAPS_WORD_SHIFT_CASES \
        case KC_R: case KC_T: \
        case KC_Y: case KC_U: case KC_I: case KC_O: case KC_P: \
        case KC_A: case KC_S: case KC_D: case KC_F: case KC_G: \
        case KC_H: case KC_J: case KC_K: case KC_L: case KC_SCLN: \
        case KC_X: case KC_C: case KC_V: case KC_B: \
        case KC_N: case KC_M: case KC_COMM: case KC_DOT: case KC_SLSH:
#    define CAPS_WORD_CONTINUE_CASES case KC_Q:
#elif defined KB_LAYOUT_COLEMAK || defined KB_LAYOUT_COLEMAK_DH_ANSI || defined KB_LAYOUT_COLEMAK_DH_ORTHO
// Letters on every Qwerty letter key except P (;), plus the Qwerty ; key (O)
#    define CAPS_WORD_SHIFT_CASES \
        case KC_A ... KC_O: case KC_Q ... KC_Z: case KC_SCLN:
#    define CAPS_WORD_CONTINUE_CASES
#else
#    error "Caps Word has no key lists for the selected KB_LAYOUT_*"
#endif

// ╭─────────────────────────────────────────────────────────╮
// │               Hold-Tap configuration                    │
// ╰─────────────────────────────────────────────────────────╯

// THREE_THUMB_KEYS (set by boards with a central spacebar in shared/layouts.h)
// forces the Arsenik thumb keys regardless of other HT options
#ifdef THREE_THUMB_KEYS
#    undef HT_NONE
#    undef HT_THUMB_TAPS
#    undef HT_HOME_ROW_MODS
#    undef HT_TWO_THUMB_KEYS
#    undef LEFT_HAND_SPACE
#    ifndef HT_ARSENIK
#        define HT_ARSENIK
#    endif
#else
#    undef HT_ARSENIK
#endif

// FOUR_THUMB_KEYS forces HT_TWO_THUMB_KEYS regardless of other HT options
#ifdef FOUR_THUMB_KEYS
#    undef HT_NONE
#    undef HT_THUMB_TAPS
#    undef HT_HOME_ROW_MODS
#    define HT_TWO_THUMB_KEYS
#endif

// Default to HT_HOME_ROW_MODS if no hold-tap config is selected
#if !defined HT_NONE && !defined HT_THUMB_TAPS && !defined HT_HOME_ROW_MODS && !defined HT_TWO_THUMB_KEYS && !defined HT_ARSENIK
#    define HT_HOME_ROW_MODS
#endif

// Modifier aliases (swapped for Mac)
#ifdef MAC_MODIFIERS
#    define _GUI_T LALT_T
#    define _CTL_T LGUI_T
#    define _ALT_T LCTL_T
#    define _GUI   KC_LALT
#    define _CTL   KC_LGUI
#    define _ALT   KC_LCTL
#else
#    define _GUI_T LGUI_T
#    define _CTL_T LCTL_T
#    define _ALT_T LALT_T
#    define _GUI   KC_LGUI
#    define _CTL   KC_LCTL
#    define _ALT   KC_LALT
#endif

// OS-aware shortcut prefix: Cmd on Mac, Ctrl elsewhere.
// AS() further adapts the keycode to the active host keyboard layout.
#ifdef MAC_MODIFIERS
#    define _SC(kc) G(AS(kc))
#else
#    define _SC(kc) C(AS(kc))
#endif

#define SC_UNDO  _SC(Z)
#define SC_CUT   _SC(X)
#define SC_COPY  _SC(C)
#define SC_PASTE _SC(V)
#define SC_REDO  _SC(Y)
#define SC_CTL_W _SC(W)
#define SC_SAVE  _SC(S)
#define SC_ALL   _SC(A)

// Home-row mods (enabled for HT_HOME_ROW_MODS, HT_TWO_THUMB_KEYS and HT_ARSENIK)
#if defined HT_HOME_ROW_MODS || defined HT_TWO_THUMB_KEYS || defined HT_ARSENIK
#    define KC_SS _GUI_T(KC_S)
#    define KC_DD _CTL_T(KC_D)
#    define KC_FF _ALT_T(KC_F)
#    define KC_JJ _ALT_T(KC_J)
#    define KC_KK _CTL_T(KC_K)
#    define KC_LL _GUI_T(KC_L)
#else
#    define KC_SS KC_S
#    define KC_DD KC_D
#    define KC_FF KC_F
#    define KC_JJ KC_J
#    define KC_KK KC_K
#    define KC_LL KC_L
#endif

// Pinky home keys (A / ;) carry Shift with HRM_SHIFT
#if defined HRM_SHIFT
#    define KC_AA   LSFT_T(KC_A)
#    define KC_SCSC RSFT_T(KC_SCLN)
#else
#    define KC_AA   KC_A
#    define KC_SCSC KC_SCLN
#endif

// Layer and keycode aliases based on VIM_NAVIGATION
#ifdef VIM_NAVIGATION
#    define _SE_NAV   _vim_nav
#    define _SE_EXTRA _num_row
#    define _SE_S34   _num_row
#    define _SE_REACH KC_ESC
#else
#    define _SE_NAV   _nav_num
#    define _SE_EXTRA _fn_media
#    define _SE_S34   _nav_num
#    define _SE_REACH KC_TAB
#endif

// Symbols layer thumb for accessing numbers
// ZMK uses NUM_LAYER which is NUM_ROW_LAYER with VIM_NAVIGATION, NAV_NUM_LAYER otherwise
#ifdef VIM_NAVIGATION
#    define _SE_NUM _num_row
#else
#    define _SE_NUM _nav_num
#endif

// MO() instead of OSL() to avoid QMK's OSL nesting bug with OSL(_symbols).
#if defined HT_TWO_THUMB_KEYS && !defined VIM_NAVIGATION
#    define SYM_NUM_LAYER LT(_SE_NUM, KC_CAPS)
#else
#    define SYM_NUM_LAYER MO(_SE_NUM)
#endif

// Thumb key definitions
// MOD_HOLD_KEYS: the non-sticky layer keys that pin held mods under ENABLE_MOD_HOLDS
// SYM_SHIFT_ALTGR: RTHUMB_TUCK becomes Shift+AltGr when Shift is active
#if defined HT_NONE
#    define LTHUMB_TUCK   _ALT
#    define LTHUMB_HOME   _CTL
#    define LTHUMB_REACH  _GUI
#    define RTHUMB_REACH  MO(_SE_NAV)
#    define RTHUMB_HOME   KC_SPC
#    define RTHUMB_TUCK   MO(_symbols)
#    define MOD_HOLD_KEYS RTHUMB_REACH

#elif defined HT_THUMB_TAPS
#    define LTHUMB_TUCK   SHIFT_CAPS
#    define LTHUMB_REACH  _GUI_T(_SE_REACH)
#    define RTHUMB_REACH  _ALT_T(KC_ENT)
#    define RTHUMB_TUCK   OSL(_symbols)
#    define SYM_SHIFT_ALTGR
#    define MOD_HOLD_KEYS RTHUMB_HOME
#    ifdef LEFT_HAND_SPACE
#        define LTHUMB_HOME _CTL_T(KC_SPC)
#        define RTHUMB_HOME LT(_SE_NAV, KC_BSPC)
#    else
#        define LTHUMB_HOME _CTL_T(KC_BSPC)
#        define RTHUMB_HOME LT(_SE_NAV, KC_SPC)
#    endif

#elif defined HT_HOME_ROW_MODS
#    define LTHUMB_TUCK   SHIFT_CAPS
#    define LTHUMB_REACH  LT(_fn_media, _SE_REACH)
#    define RTHUMB_REACH  LT(_SE_EXTRA, KC_ENT)
#    define RTHUMB_TUCK   OSL(_symbols)
#    define SYM_SHIFT_ALTGR
#    define MOD_HOLD_KEYS LTHUMB_HOME, RTHUMB_HOME, LTHUMB_REACH, RTHUMB_REACH
#    ifdef LEFT_HAND_SPACE
#        define LTHUMB_HOME LT(_SE_NAV, KC_SPC)
#        define RTHUMB_HOME LT(_SE_NAV, KC_BSPC)
#    else
#        define LTHUMB_HOME LT(_SE_NAV, KC_BSPC)
#        define RTHUMB_HOME LT(_SE_NAV, KC_SPC)
#    endif

#elif defined HT_TWO_THUMB_KEYS
#    define LTHUMB_TUCK   LSFT_T(_SE_REACH)
#    define LTHUMB_REACH  LTHUMB_TUCK
#    define RTHUMB_REACH  LT(_symbols, KC_ENT)
#    define RTHUMB_TUCK   RTHUMB_REACH
#    define MOD_HOLD_KEYS LTHUMB_HOME, RTHUMB_HOME, RTHUMB_REACH
#    ifdef LEFT_HAND_SPACE
#        define LTHUMB_HOME LT(_SE_NAV, KC_SPC)
#        define RTHUMB_HOME LT(_SE_EXTRA, KC_BSPC)
#    else
#        define LTHUMB_HOME LT(_SE_NAV, KC_BSPC)
#        define RTHUMB_HOME LT(_SE_S34, KC_SPC)
#    endif

#elif defined HT_ARSENIK
#    define LTHUMB_TUCK   LSFT_T(KC_BSPC)
#    define LTHUMB_HOME   XX
#    define LTHUMB_REACH  XX
#    define RTHUMB_REACH  XX
#    define RTHUMB_HOME   LT(_SE_NAV, KC_SPC)
#    define RTHUMB_TUCK   LT(_symbols, KC_ENT)
#    define MOD_HOLD_KEYS RTHUMB_HOME

#endif

// Nav layers' thumb keys
#if defined HT_ARSENIK
#    define NAV_LTHUMB_TUCK LSFT_T(KC_DEL)
#    define VIM_LTHUMB_TUCK NAV_LTHUMB_TUCK
#    define NAV_RTHUMB_TUCK MO(_fn_media)
#elif defined HT_TWO_THUMB_KEYS
#    define NAV_LTHUMB_TUCK S(KC_TAB)
#    define VIM_LTHUMB_TUCK LSFT_T(KC_CAPS)
#    define NAV_RTHUMB_TUCK LSK_RALT
#else
#    define NAV_LTHUMB_TUCK LSFT_T(KC_CAPS)
#    define VIM_LTHUMB_TUCK NAV_LTHUMB_TUCK
#    define NAV_RTHUMB_TUCK LSK_RALT
#endif

// ╭─────────────────────────────────────────────────────────╮
// │       Outer column keys (42-key boards only)            │
// ╰─────────────────────────────────────────────────────────╯
// Defaults match the Selenium specification. Override in options.h.

#ifndef OC_TL
#    define OC_TL KC_TAB
#endif
#ifndef OC_TR
#    define OC_TR KC_BSPC
#endif
#ifndef OC_ML
#    define OC_ML KC_ESC
#endif
#ifndef OC_MR
#    define OC_MR KC_ENT
#endif
#ifndef OC_BL
#    define OC_BL KC_LSFT
#endif
#ifndef OC_BR
#    define OC_BR KC_RSFT
#endif

// ╭─────────────────────────────────────────────────────────╮
// │    Extra upper row (boards with a 5th physical row)     │
// ╰─────────────────────────────────────────────────────────╯
// Defaults to a number row. Override in options.h.

#ifndef UR_OL
#    define UR_OL KC_EQL
#endif
#ifndef UR_1
#    define UR_1 KC_1
#endif
#ifndef UR_2
#    define UR_2 KC_2
#endif
#ifndef UR_3
#    define UR_3 KC_3
#endif
#ifndef UR_4
#    define UR_4 KC_4
#endif
#ifndef UR_5
#    define UR_5 KC_5
#endif
#ifndef UR_6
#    define UR_6 KC_6
#endif
#ifndef UR_7
#    define UR_7 KC_7
#endif
#ifndef UR_8
#    define UR_8 KC_8
#endif
#ifndef UR_9
#    define UR_9 KC_9
#endif
#ifndef UR_0
#    define UR_0 KC_0
#endif
#ifndef UR_OR
#    define UR_OR KC_MINS
#endif
