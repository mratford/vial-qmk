// ZX Spectrum lighting for the GMK MTNU ZX keycaps: five RGB matrix effects (rgb_matrix_user.inc) and a key for each
// (Fn + Y U I O P, set in sweep-layouts/boards.py).
#pragma once
#include "keychron_common.h"

enum zx_keycodes { ZX_KEYS = NEW_SAFE_RANGE, ZX_WHITE, ZX_BOUNCE, ZX_LEFT, ZX_RIGHT };

// vial.json's customKeycodes and boards.py's user_codes list these as USER16-USER20
_Static_assert((int)ZX_KEYS == (int)QK_KB_16, "ZX keycodes moved: renumber them in vial.json and boards.py");
