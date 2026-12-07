// Copyright 2022 Soundmonster (@soundmonster)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

extern keymap_config_t keymap_config;

#ifdef RGBLIGHT_ENABLE
//Following line allows macro to read current RGB settings
extern rgblight_config_t rgblight_config;
#endif

// Each layer gets a name for readability, which is then used in the keymap matrix below.
// The underscores don't mean anything - you can have a layer called STUFF or any other name.
// Layer names don't all need to be of the same length, obviously, and you can also skip them
// entirely and just use numbers.
enum layers {
  _QWERTY,
  _LOWER,
  _RAISE,
  _ADJUST
};

//Tap Dance Declarations
enum {
  TD_LGUI_ALTSPC = 0,
  TD_LSFT_TAB = 1,
  TD_2_F2 = 2,
  TD_4_F4 = 3,
  TD_5_F5 = 4,
  TD_0_F10 = 5,
  TD_LSFTTAB_CAPS = 6
};

// Ctrl y Cmd según el sistema, para copiar/pegar siempre con la tecla de abajo
// a la izquierda:
//   Mac:           abajo-izq = Cmd,  pulgar = Ctrl
//   Windows/Linux: abajo-izq = Ctrl, pulgar = Win/Super
// Se decide en el momento de pulsar con detected_host_os() (lo mismo que muestra
// el OLED). macOS a veces se detecta como iOS, y mientras no se sabe el sistema
// (OS_UNSURE) también se trata como Mac.
static bool host_is_mac(void) {
#ifdef OS_DETECTION_ENABLE
  os_variant_t os = detected_host_os();
  return os != OS_WINDOWS && os != OS_LINUX;
#else
  return true;
#endif
}

// Tecla de abajo a la izquierda: Cmd en Mac, Ctrl en Windows/Linux
static uint16_t os_ctl_kc(void) { return host_is_mac() ? KC_LGUI : KC_LCTL; }
// Tecla del pulgar: Ctrl en Mac, Win/Super en Windows/Linux
static uint16_t os_gui_kc(void) { return host_is_mac() ? KC_LCTL : KC_LGUI; }

// Tap dance del pulgar: 1 toque/mantener = os_gui_kc();
// 2 toques = Cmd+Espacio en Mac (Spotlight), Alt+Espacio en Windows/Linux.
static uint16_t td_gui_altspc_kc = KC_NO;

void td_gui_altspc_finished(tap_dance_state_t *state, void *user_data) {
  if (state->count == 1) {
    td_gui_altspc_kc = os_gui_kc();
  } else {
    td_gui_altspc_kc = host_is_mac() ? LGUI(KC_SPC) : LALT(KC_SPC);
  }
  register_code16(td_gui_altspc_kc);
}

void td_gui_altspc_reset(tap_dance_state_t *state, void *user_data) {
  unregister_code16(td_gui_altspc_kc);
  td_gui_altspc_kc = KC_NO;
}

//Tap Dance Definitions
tap_dance_action_t tap_dance_actions[] = {
  [TD_LGUI_ALTSPC]  = ACTION_TAP_DANCE_FN_ADVANCED(NULL, td_gui_altspc_finished, td_gui_altspc_reset),
  [TD_LSFT_TAB] = ACTION_TAP_DANCE_DOUBLE(KC_LSFT,KC_TAB), 
  [TD_2_F2] = ACTION_TAP_DANCE_DOUBLE(KC_2,KC_F2),
  [TD_4_F4] = ACTION_TAP_DANCE_DOUBLE(KC_4,KC_F4),
  [TD_5_F5] = ACTION_TAP_DANCE_DOUBLE(KC_5,KC_F5),
  [TD_0_F10] = ACTION_TAP_DANCE_DOUBLE(KC_0,KC_F10),
  [TD_LSFTTAB_CAPS] = ACTION_TAP_DANCE_DOUBLE(KC_CAPS,LSFT(KC_TAB))
};
 

// Custom keycodes for layer keys
// Dual function escape with left command
#define KC_LGALT LALT_T(KC_LGUI)

enum custom_keycodes {
  QWERTY = SAFE_RANGE,
  LOWER,
  RAISE,
  ADJUST,
  RGBRST,
  BSPC_DEL,

  //Excel
  EXC_F,
  EXC_V,

  // Ctrl/Cmd según el sistema (ver os_ctl_kc / os_gui_kc)
  OS_CTL,
  OS_GUI
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_QWERTY] = LAYOUT_split_3x6_3(
  //,-----------------------------------------.                ,---------------------------------------------.
    KC_ESC,  KC_Q,  KC_W,  KC_E,  KC_R,  KC_T,                   KC_Y,  KC_U,  KC_I,  KC_O,  KC_P,  BSPC_DEL,
  //|------+------+------+------+------+------|                |------+------+-------+------+-------+--------|
    TD(TD_LSFT_TAB),  KC_A,  KC_S,  KC_D,  KC_F,  KC_G,          KC_H,  KC_J,  KC_K,  KC_L, KC_SCLN,KC_QUOT,
  //|------+------+------+------+------+------|                |------+------+-------+------+-------+--------|
    OS_CTL,  KC_Z,  KC_X,  KC_C,  KC_V,  KC_B,                  KC_N,  KC_M,KC_COMM,KC_DOT,KC_SLSH,KC_RALT,
  //|------+------+------+------+------+------+------|  |------+------+------+-------+------+-------+--------|
                    TD(TD_LGUI_ALTSPC), LOWER, KC_SPC,   KC_ENT, RAISE, KC_LALT
                                  //`--------------------'  `--------------------'
  ),

  [_LOWER] = LAYOUT_split_3x6_3(
  //,---------------------------------------------.                ,-----------------------------------------.
     KC_ESC, KC_NO, KC_NO,  KC_NO,  KC_NO,  KC_NO,                   KC_HOME, KC_PGUP, KC_UP, KC_PGDN, KC_NO, BSPC_DEL,
  //|------+------+-------+-------+-------+-------|                |------+------+------+------+------+------|
    TD(TD_LSFT_TAB), KC_1,   TD(TD_2_F2),   KC_3,  TD(TD_4_F4), TD(TD_5_F5), KC_END, KC_LEFT, KC_DOWN, KC_RIGHT, KC_NO, KC_NO,
  //|------+------+-------+-------+-------+-------|                |------+------+------+------+------+------|
    OS_CTL,  KC_6,   KC_7,   KC_8,  KC_9, TD(TD_0_F10),              KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
  //|------+------+-------+-------+-------+-------+------|  |------+------+------+------+------+------+------|
                                    OS_GUI,  LOWER, KC_SPC,  KC_ENT, RAISE, KC_LALT
                                  //`--------------------'  `--------------------'
  ),

  [_RAISE] = LAYOUT_split_3x6_3(
  //,-----------------------------------------.                ,-----------------------------------------.
     KC_ESC,KC_EXLM,KC_AT,KC_HASH,KC_DLR,KC_PERC,              KC_CIRC,KC_AMPR,KC_ASTR,KC_LPRN,KC_RPRN,BSPC_DEL,
  //|------+------+------+------+------+------|                |------+------+------+------+------+------|
    TD(TD_LSFTTAB_CAPS), KC_NO, KC_NO, KC_NO, EXC_F, KC_NO,                KC_MINS,KC_PLUS,KC_LCBR,KC_RCBR,KC_PIPE,KC_GRV,
  //|------+------+------+------+------+------|                |------+------+------+------+------+------|
    OS_CTL,  KC_NO, KC_NO, KC_NO, EXC_V,KC_NO,                KC_UNDS,KC_EQL,KC_LBRC,KC_RBRC,KC_BSLS,KC_TILD,
  //|------+------+------+------+------+------+------|  |------+------+------+------+------+------+------|
                                OS_GUI,  LOWER, KC_SPC,  KC_ENT, RAISE, KC_LALT
                              //`--------------------'  `--------------------'
  ),

  [_ADJUST] = LAYOUT_split_3x6_3(
  //,-----------------------------------------.                ,-----------------------------------------.
    QK_BOOT,RGBRST, KC_NO, KC_NO, KC_NO, KC_NO,                KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
  //|------+------+------+------+------+------|                |------+------+------+------+------+------|
    RM_TOGG,RM_HUEU,RM_SATU,RM_VALU,RM_SPDU,KC_NO,               KC_BRIU, KC_MPRV,KC_MPLY, KC_MNXT, KC_NO, KC_NO,
  //|------+------+------+------+------+------|                |------+------+------+------+------+------|
    RM_NEXT,RM_HUED,RM_SATD,RM_VALD,RM_SPDD,KC_NO,               KC_BRID, KC_VOLD, KC_MUTE, KC_VOLU, KC_NO, RM_PREV,
  //|------+------+------+------+------+------+------|  |------+------+------+------+------+------+------|
                                OS_GUI,  LOWER, KC_SPC,  KC_ENT, RAISE, KC_LALT
                              //`--------------------'  `--------------------'
  )
};

int RGB_current_mode;

// Setting ADJUST layer RGB back to default
void update_tri_layer_RGB(uint8_t layer1, uint8_t layer2, uint8_t layer3) {
  if (IS_LAYER_ON(layer1) && IS_LAYER_ON(layer2)) {
    layer_on(layer3);
  } else {
    layer_off(layer3);
  }
}

// Al arrancar, ignora cualquier intercambio Ctrl<->GUI que haya quedado guardado
// en la EEPROM (de firmwares anteriores o de teclas "magic"). El cambio según el
// sistema lo hacen OS_CTL, OS_GUI y el tap dance del pulgar.
void keyboard_post_init_user(void) {
    keymap_config.swap_lctl_lgui = false;
    keymap_config.swap_rctl_rgui = false;
}

void matrix_init_user(void) {
    #ifdef RGBLIGHT_ENABLE
      RGB_current_mode = rgblight_config.mode;
    #endif
}

#ifdef OLED_ENABLE
oled_rotation_t oled_init_user(oled_rotation_t rotation) { return OLED_ROTATION_270; }

void render_space(void) {
    oled_write_P(PSTR("     "), false);
}

void render_mod_status_gui_alt(uint8_t modifiers) {
    static const char PROGMEM gui_off_1[] = {0x85, 0x86, 0};
    static const char PROGMEM gui_off_2[] = {0xa5, 0xa6, 0};
    static const char PROGMEM gui_on_1[] = {0x8d, 0x8e, 0};
    static const char PROGMEM gui_on_2[] = {0xad, 0xae, 0};

    static const char PROGMEM alt_off_1[] = {0x87, 0x88, 0};
    static const char PROGMEM alt_off_2[] = {0xa7, 0xa8, 0};
    static const char PROGMEM alt_on_1[] = {0x8f, 0x90, 0};
    static const char PROGMEM alt_on_2[] = {0xaf, 0xb0, 0};

    // fillers between the modifier icons bleed into the icon frames
    static const char PROGMEM off_off_1[] = {0xc5, 0};
    static const char PROGMEM off_off_2[] = {0xc6, 0};
    static const char PROGMEM on_off_1[] = {0xc7, 0};
    static const char PROGMEM on_off_2[] = {0xc8, 0};
    static const char PROGMEM off_on_1[] = {0xc9, 0};
    static const char PROGMEM off_on_2[] = {0xca, 0};
    static const char PROGMEM on_on_1[] = {0xcb, 0};
    static const char PROGMEM on_on_2[] = {0xcc, 0};

    if(modifiers & MOD_MASK_GUI) {
        oled_write_P(gui_on_1, false);
    } else {
        oled_write_P(gui_off_1, false);
    }

    if ((modifiers & MOD_MASK_GUI) && (modifiers & MOD_MASK_ALT)) {
        oled_write_P(on_on_1, false);
    } else if(modifiers & MOD_MASK_GUI) {
        oled_write_P(on_off_1, false);
    } else if(modifiers & MOD_MASK_ALT) {
        oled_write_P(off_on_1, false);
    } else {
        oled_write_P(off_off_1, false);
    }

    if(modifiers & MOD_MASK_ALT) {
        oled_write_P(alt_on_1, false);
    } else {
        oled_write_P(alt_off_1, false);
    }

    if(modifiers & MOD_MASK_GUI) {
        oled_write_P(gui_on_2, false);
    } else {
        oled_write_P(gui_off_2, false);
    }

    if ((modifiers & MOD_MASK_GUI) && (modifiers & MOD_MASK_ALT)) {
        oled_write_P(on_on_2, false);
    } else if(modifiers & MOD_MASK_GUI) {
        oled_write_P(on_off_2, false);
    } else if(modifiers & MOD_MASK_ALT) {
        oled_write_P(off_on_2, false);
    } else {
        oled_write_P(off_off_2, false);
    }

    if(modifiers & MOD_MASK_ALT) {
        oled_write_P(alt_on_2, false);
    } else {
        oled_write_P(alt_off_2, false);
    }
}

void render_mod_status_ctrl_shift(uint8_t modifiers) {
    static const char PROGMEM ctrl_off_1[] = {0x89, 0x8a, 0};
    static const char PROGMEM ctrl_off_2[] = {0xa9, 0xaa, 0};
    static const char PROGMEM ctrl_on_1[] = {0x91, 0x92, 0};
    static const char PROGMEM ctrl_on_2[] = {0xb1, 0xb2, 0};

    static const char PROGMEM shift_off_1[] = {0x8b, 0x8c, 0};
    static const char PROGMEM shift_off_2[] = {0xab, 0xac, 0};
    static const char PROGMEM shift_on_1[] = {0xcd, 0xce, 0};
    static const char PROGMEM shift_on_2[] = {0xcf, 0xd0, 0};

    // fillers between the modifier icons bleed into the icon frames
    static const char PROGMEM off_off_1[] = {0xc5, 0};
    static const char PROGMEM off_off_2[] = {0xc6, 0};
    static const char PROGMEM on_off_1[] = {0xc7, 0};
    static const char PROGMEM on_off_2[] = {0xc8, 0};
    static const char PROGMEM off_on_1[] = {0xc9, 0};
    static const char PROGMEM off_on_2[] = {0xca, 0};
    static const char PROGMEM on_on_1[] = {0xcb, 0};
    static const char PROGMEM on_on_2[] = {0xcc, 0};

    if(modifiers & MOD_MASK_CTRL) {
        oled_write_P(ctrl_on_1, false);
    } else {
        oled_write_P(ctrl_off_1, false);
    }

    if ((modifiers & MOD_MASK_CTRL) && (modifiers & MOD_MASK_SHIFT)) {
        oled_write_P(on_on_1, false);
    } else if(modifiers & MOD_MASK_CTRL) {
        oled_write_P(on_off_1, false);
    } else if(modifiers & MOD_MASK_SHIFT) {
        oled_write_P(off_on_1, false);
    } else {
        oled_write_P(off_off_1, false);
    }

    if(modifiers & MOD_MASK_SHIFT) {
        oled_write_P(shift_on_1, false);
    } else {
        oled_write_P(shift_off_1, false);
    }

    if(modifiers & MOD_MASK_CTRL) {
        oled_write_P(ctrl_on_2, false);
    } else {
        oled_write_P(ctrl_off_2, false);
    }

    if ((modifiers & MOD_MASK_CTRL) && (modifiers & MOD_MASK_SHIFT)) {
        oled_write_P(on_on_2, false);
    } else if(modifiers & MOD_MASK_CTRL) {
        oled_write_P(on_off_2, false);
    } else if(modifiers & MOD_MASK_SHIFT) {
        oled_write_P(off_on_2, false);
    } else {
        oled_write_P(off_off_2, false);
    }

    if(modifiers & MOD_MASK_SHIFT) {
        oled_write_P(shift_on_2, false);
    } else {
        oled_write_P(shift_off_2, false);
    }
}

void render_logo(void) {
    static const char PROGMEM corne_logo[] = {
        0x80, 0x81, 0x82, 0x83, 0x84,
        0xa0, 0xa1, 0xa2, 0xa3, 0xa4,
        0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0};
    oled_write_P(corne_logo, false);
    oled_write_P(PSTR("corne"), false);
}

void render_layer_state(void) {
    static const char PROGMEM default_layer[] = {
        0x20, 0x94, 0x95, 0x96, 0x20,
        0x20, 0xb4, 0xb5, 0xb6, 0x20,
        0x20, 0xd4, 0xd5, 0xd6, 0x20, 0};
    static const char PROGMEM raise_layer[] = {
        0x20, 0x97, 0x98, 0x99, 0x20,
        0x20, 0xb7, 0xb8, 0xb9, 0x20,
        0x20, 0xd7, 0xd8, 0xd9, 0x20, 0};
    static const char PROGMEM lower_layer[] = {
        0x20, 0x9a, 0x9b, 0x9c, 0x20,
        0x20, 0xba, 0xbb, 0xbc, 0x20,
        0x20, 0xda, 0xdb, 0xdc, 0x20, 0};
    static const char PROGMEM adjust_layer[] = {
        0x20, 0x9d, 0x9e, 0x9f, 0x20,
        0x20, 0xbd, 0xbe, 0xbf, 0x20,
        0x20, 0xdd, 0xde, 0xdf, 0x20, 0};
    if(layer_state_is(_ADJUST)) {
        oled_write_P(adjust_layer, false);
    } else if(layer_state_is(_LOWER)) {
        oled_write_P(lower_layer, false);
    } else if(layer_state_is(_RAISE)) {
        oled_write_P(raise_layer, false);
    } else {
        oled_write_P(default_layer, false);
    }
}

bool oled_task_user(void) {
    // Renders the current keyboard state (layers and mods)
    render_logo();
    render_space();
    render_layer_state();
    render_space();
    render_mod_status_gui_alt(get_mods()|get_oneshot_mods());
    render_mod_status_ctrl_shift(get_mods()|get_oneshot_mods());
#ifdef OS_DETECTION_ENABLE
    // Sistema detectado (solo en la mitad conectada por USB, que es quien detecta)
    if (is_keyboard_master()) {
        render_space();
        switch (detected_host_os()) {
            case OS_MACOS:   oled_write_P(PSTR(" MAC "), false); break;
            case OS_IOS:     oled_write_P(PSTR(" iOS "), false); break;
            case OS_WINDOWS: oled_write_P(PSTR(" WIN "), false); break;
            case OS_LINUX:   oled_write_P(PSTR(" LNX "), false); break;
            default:         oled_write_P(PSTR(" ??? "), false); break;
        }
        // Lo que manda la tecla de abajo a la izquierda con el sistema detectado
        oled_write_P(host_is_mac() ? PSTR(" CMD ") : PSTR(" CTL "), false);
    }
#endif
    return false;
}

#endif
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  static uint8_t saved_mods   = 0;
  // Lo registrado al pulsar, para soltar lo mismo aunque cambie el sistema detectado
  static uint16_t os_ctl_held = KC_NO;
  static uint16_t os_gui_held = KC_NO;
  // Atajos de Windows en Mac (ver más abajo)
  static bool     os_ctl_down     = false;  // tecla de abajo-izq pulsada en Mac (manda Cmd)
  static uint8_t  word_mode_keys  = 0;      // flechas/backspace mandadas con Option en vez de Cmd
  static uint16_t nav_sent        = KC_NO;  // lo que mandó Inicio/Fin en Mac
  static bool     nav_added_gui   = false;

  // Tildes en Mac como AltGr en Windows (US International): RALT + tecla.
  //   RALT + a/e/i/o/u = á é í ó ú   RALT + n = ñ   RALT + y = ü
  //   RALT + / = ¿                   RALT + 1 = ¡ (nativo de Mac)
  // El teclado hace por ti la secuencia de Mac: Option+E (o N, U), y luego la
  // letra sin Option. Shift se respeta (Á, Ñ...). Requiere la distribución
  // "ABC" o "U.S." en Mac. En Windows no se toca: AltGr ya hace esto.
  if (record->event.pressed && host_is_mac() && (get_mods() & MOD_BIT(KC_RALT))) {
    uint16_t dead = KC_NO, letter = keycode;
    switch (keycode) {
      case KC_A: case KC_E: case KC_I: case KC_O: case KC_U: dead = KC_E; break;
      case KC_N: dead = KC_N; break;
      case KC_Y: dead = KC_U; letter = KC_U; break;
    }
    if (dead != KC_NO) {
      uint8_t mods  = get_mods();
      uint8_t shift = mods & MOD_MASK_SHIFT;
      // 1) Option + tecla muerta, sin Shift
      del_mods(shift);
      tap_code(dead);
      // 2) la letra sin Option, con Shift si estaba pulsado
      del_mods(MOD_BIT(KC_RALT));
      add_mods(shift);
      tap_code(letter);
      // 3) deja los modificadores como estaban
      set_mods(mods);
      send_keyboard_report();
      return false;
    }
    if (keycode == KC_SLSH) {  // ¿ = Option + Shift + /
      add_weak_mods(MOD_BIT(KC_LSFT));
      tap_code(KC_SLSH);
      del_weak_mods(MOD_BIT(KC_LSFT));
      send_keyboard_report();
      return false;
    }
  }

  // Atajos de edición de Windows en Mac. "Ctrl" es la tecla de abajo a la
  // izquierda (OS_CTL), que en Mac manda Cmd:
  //   Ctrl + ←/→/↑/↓   -> Option + flecha  (palabra / párrafo; con Shift selecciona)
  //   Ctrl + Backspace -> Option + Backspace (borra la palabra anterior)
  //   Inicio / Fin     -> Cmd + ←/→  (inicio/fin de línea; con Shift selecciona)
  //   Ctrl + Inicio/Fin -> Cmd + ↑/↓ (inicio/fin del documento)
  switch (keycode) {
    case KC_RIGHT: case KC_LEFT: case KC_DOWN: case KC_UP: {
      uint8_t bit = 1 << (keycode - KC_RIGHT);
      if (record->event.pressed) {
        if (os_ctl_down && host_is_mac()) {
          if (!word_mode_keys) {
            del_mods(MOD_BIT(KC_LGUI));
            add_mods(MOD_BIT(KC_LALT));
          }
          word_mode_keys |= bit;
          register_code(keycode);
          return false;
        }
      } else if (word_mode_keys & bit) {
        unregister_code(keycode);
        word_mode_keys &= ~bit;
        if (!word_mode_keys) {
          del_mods(MOD_BIT(KC_LALT));
          if (os_ctl_down) add_mods(MOD_BIT(KC_LGUI));
          send_keyboard_report();
        }
        return false;
      }
      break;
    }
    case BSPC_DEL:
      if (record->event.pressed) {
        if (os_ctl_down && host_is_mac()) {
          if (!word_mode_keys) {
            del_mods(MOD_BIT(KC_LGUI));
            add_mods(MOD_BIT(KC_LALT));
          }
          word_mode_keys |= 0x10;
          register_code(KC_BSPC);
          return false;
        }
      } else if (word_mode_keys & 0x10) {
        unregister_code(KC_BSPC);
        word_mode_keys &= ~0x10;
        if (!word_mode_keys) {
          del_mods(MOD_BIT(KC_LALT));
          if (os_ctl_down) add_mods(MOD_BIT(KC_LGUI));
          send_keyboard_report();
        }
        return false;
      }
      break;
    case KC_HOME: case KC_END:
      if (record->event.pressed) {
        if (host_is_mac()) {
          bool home = (keycode == KC_HOME);
          if (os_ctl_down) {   // Cmd ya está pulsado
            nav_sent      = home ? KC_UP : KC_DOWN;
            nav_added_gui = false;
          } else {
            nav_sent      = home ? KC_LEFT : KC_RIGHT;
            nav_added_gui = true;
            add_mods(MOD_BIT(KC_LGUI));
          }
          register_code(nav_sent);
          return false;
        }
      } else if (nav_sent != KC_NO) {
        unregister_code(nav_sent);
        nav_sent = KC_NO;
        if (nav_added_gui) {
          del_mods(MOD_BIT(KC_LGUI));
          nav_added_gui = false;
          send_keyboard_report();
        }
        return false;
      }
      break;
  }

  switch (keycode) {
    case OS_CTL:
      if (record->event.pressed) {
        os_ctl_held = os_ctl_kc();
        os_ctl_down = (os_ctl_held == KC_LGUI);
        register_code(os_ctl_held);
      } else {
        os_ctl_down = false;
        if (word_mode_keys) {  // se soltó Ctrl con una flecha aún pulsada
          del_mods(MOD_BIT(KC_LALT));
        }
        unregister_code(os_ctl_held);
      }
      return false;
    case OS_GUI:
      if (record->event.pressed) {
        os_gui_held = os_gui_kc();
        register_code(os_gui_held);
      } else {
        unregister_code(os_gui_held);
      }
      return false;
    case LOWER:
      if (record->event.pressed) {
        layer_on(_LOWER);
        update_tri_layer_RGB(_LOWER, _RAISE, _ADJUST);
      } else {
        layer_off(_LOWER);
        update_tri_layer_RGB(_LOWER, _RAISE, _ADJUST);
      }
      return false;
    case RAISE:
      if (record->event.pressed) {
        layer_on(_RAISE);
        update_tri_layer_RGB(_LOWER, _RAISE, _ADJUST);
      } else {
        layer_off(_RAISE);
        update_tri_layer_RGB(_LOWER, _RAISE, _ADJUST);
      }
      return false;
    case ADJUST:
        if (record->event.pressed) {
          layer_on(_ADJUST);
        } else {
          layer_off(_ADJUST);
        }
        return false;
    case EXC_F:
        if (record->event.pressed) {
          SEND_STRING(SS_DOWN(X_LCTL) SS_TAP(X_UP));
          clear_keyboard();
          SEND_STRING(SS_DOWN(X_LALT) SS_TAP(X_DOWN));
          clear_keyboard();
          SEND_STRING(SS_TAP(X_B));

        } else {
          clear_keyboard();
        }
        return false;
    case EXC_V:
        if (record->event.pressed) {
          SEND_STRING(SS_TAP(X_APP) SS_TAP(X_R) SS_TAP(X_ENT) SS_TAP(X_V));
        } else {
          clear_keyboard();
        }
        return false;
    case BSPC_DEL:
        if (record->event.pressed) {
          saved_mods = get_mods() & MOD_MASK_SHIFT;

          if (saved_mods == MOD_MASK_SHIFT) { // Both shifts pressed
            register_code(KC_DEL);
          } else if (saved_mods) {  // One shift pressed
            del_mods(saved_mods); // Remove any Shifts present
            register_code(KC_DEL);
            add_mods(saved_mods); // Add shifts again
          } else {
            register_code(KC_BSPC);
          }
        } else {
          unregister_code(KC_DEL);
          unregister_code(KC_BSPC);
        }
        return false;
    case RGBRST:
      #ifdef RGBLIGHT_ENABLE
        if (record->event.pressed) {
          eeconfig_update_rgblight_default();
          rgblight_enable();
          RGB_current_mode = rgblight_config.mode;
        }
      #endif
      #ifdef RGB_MATRIX_ENABLE
        if (record->event.pressed) {
          eeconfig_update_rgb_matrix_default();
          rgb_matrix_enable();
        }
      #endif
      break;
  }
  return true;
}

#ifdef RGB_MATRIX_ENABLE
// Pinta todo el teclado de azul mientras LOWER está activo.
// Se hace aquí (y no en process_record_user) porque este hook corre
// después de cada frame de la animación y no se sobrescribe.
bool rgb_matrix_indicators_user(void) {
    if (layer_state_is(_LOWER) && !layer_state_is(_ADJUST)) {
        rgb_matrix_set_color_all(0, 0, 255);
    }
    return false;
}
#endif

