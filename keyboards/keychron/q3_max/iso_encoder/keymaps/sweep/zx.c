// The ZX keys switch straight to their effect (and save it, like the lighting key does).
#include QMK_KEYBOARD_H
#include "zx.h"

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static const uint8_t modes[] = {RGB_MATRIX_CUSTOM_zx_keys, RGB_MATRIX_CUSTOM_zx_white, RGB_MATRIX_CUSTOM_zx_bounce,
                                    RGB_MATRIX_CUSTOM_zx_left, RGB_MATRIX_CUSTOM_zx_right};
    if (keycode < ZX_KEYS || keycode > ZX_RIGHT) return true;
    if (record->event.pressed) {
        rgb_matrix_enable();
        rgb_matrix_mode(modes[keycode - ZX_KEYS]);
    }
    return false;
}
