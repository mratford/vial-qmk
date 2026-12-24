// ZX Spectrum stripes for the GMK MTNU ZX keycaps: red N J I 9, yellow M K O 0, lime green , L P -, cyan . ; [ =.
// Brightness follows the brightness keys and the moving effects' pace the speed keys; hue and saturation are ignored.
RGB_MATRIX_EFFECT(zx_keys)     // the stripe keys, the rest off
RGB_MATRIX_EFFECT(zx_white)    // the stripe keys, the rest white
RGB_MATRIX_EFFECT(zx_bounce)   // the four stripes cross the board and back
RGB_MATRIX_EFFECT(zx_left)     // ... moving left, wrapping round
RGB_MATRIX_EFFECT(zx_right)    // ... moving right, wrapping round

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

static const rgb_t zx_colours[4] = {
    {.r = 255, .g = 0, .b = 0}, {.r = 255, .g = 170, .b = 0}, {.r = 90, .g = 255, .b = 0}, {.r = 0, .g = 200, .b = 220}};

// The stripe keys by matrix position, one stripe per row of this table, bottom key first
static const uint8_t zx_stripe_keys[4][4][2] = {
    {{4, 7}, {3, 7}, {2, 8}, {1, 9}},      // N J I 9
    {{4, 8}, {3, 8}, {2, 9}, {1, 10}},     // M K O 0
    {{4, 9}, {3, 9}, {2, 10}, {1, 11}},    // , L P -
    {{4, 10}, {3, 10}, {2, 11}, {1, 12}},  // . ; [ =
};

static void zx_set(uint8_t i, rgb_t c, uint8_t v) {
    rgb_matrix_set_color(i, scale8(c.r, v), scale8(c.g, v), scale8(c.b, v));
}

static bool zx_static(effect_params_t *params, uint8_t background) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t v = rgb_matrix_config.hsv.v, w = scale8(background, v);
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        rgb_matrix_set_color(i, w, w, w);
    }
    for (uint8_t s = 0; s < 4; s++) {
        for (uint8_t k = 0; k < 4; k++) {
            uint8_t i = g_led_config.matrix_co[zx_stripe_keys[s][k][0]][zx_stripe_keys[s][k][1]];
            if (i >= led_min && i < led_max && HAS_ANY_FLAGS(g_led_config.flags[i], params->flags)) zx_set(i, zx_colours[s], v);
        }
    }
    return rgb_matrix_check_finished_leds(led_max);
}

bool zx_keys(effect_params_t *params) { return zx_static(params, 0); }
bool zx_white(effect_params_t *params) { return zx_static(params, 255); }

// The moving stripes: each LED's place across the board along the stripes' slant, so N, J, I and 9 (whose LEDs
// sit at x 94, 101, 111, 117 going up) land within 2 of each other.  A key is 13 units wide.
#define ZX_KEY 13
#define ZX_BAND (4 * ZX_KEY)

static int16_t zx_across(uint8_t i) {
    return g_led_config.point[i].x + g_led_config.point[i].y * 5 / 8;
}

static int16_t  zx_left_edge, zx_width;   // the board along zx_across, a half key beyond the outermost LEDs
static uint32_t zx_travel, zx_last;       // how far the band has moved, in 1/1024 units, and when

// How far the band has moved, wrapped to `period` (as a function of zx_width, which this sets up on init)
static int16_t zx_step(effect_params_t *params, int16_t (*period)(void)) {
    if (params->init) {
        int16_t lo = INT16_MAX, hi = INT16_MIN;
        for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
            lo = MIN(lo, zx_across(i));
            hi = MAX(hi, zx_across(i));
        }
        zx_left_edge = lo - ZX_KEY / 2;
        zx_width     = hi - lo + ZX_KEY;
        zx_travel    = 0;
        zx_last      = g_rgb_timer;
    } else if (params->iter == 0) {   // once per frame: 10 units/s at the slowest, 73 at the default, 137 flat out
        zx_travel += (g_rgb_timer - zx_last) * (20 + rgb_matrix_config.speed) * 64 / 125;
        zx_last = g_rgb_timer;
    }
    zx_travel %= (uint32_t)period() * 1024;
    return zx_travel / 1024;
}

// Light the band whose red edge is at `start`; with `wrap`, the board joins up end to end
static bool zx_draw(effect_params_t *params, int16_t start, bool wrap) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t v = rgb_matrix_config.hsv.v;
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        int16_t d = zx_across(i) - start;
        if (wrap) d = ((d % zx_width) + zx_width) % zx_width;
        if (d >= 0 && d < ZX_BAND) {
            zx_set(i, zx_colours[d / ZX_KEY], v);
        } else {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
    }
    return rgb_matrix_check_finished_leds(led_max);
}

static int16_t zx_there_and_back(void) { return 2 * (zx_width - ZX_BAND); }
static int16_t zx_round(void) { return zx_width; }

bool zx_bounce(effect_params_t *params) {
    int16_t t = zx_step(params, zx_there_and_back), range = zx_width - ZX_BAND;
    return zx_draw(params, zx_left_edge + (t < range ? t : 2 * range - t), false);
}
bool zx_left(effect_params_t *params) { return zx_draw(params, zx_left_edge - zx_step(params, zx_round), true); }
bool zx_right(effect_params_t *params) { return zx_draw(params, zx_left_edge + zx_step(params, zx_round), true); }

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
