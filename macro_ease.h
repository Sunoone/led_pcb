#include <stdint.h>

// --- QUADRATIC ---
#define EASE_IN_QUAD(t)    	(((t) * (t)) / 255)
#define EASE_OUT_QUAD(t)   	(((t) * (510 - (t))) / 255)
#define EASE_IN_OUT_QUAD(t)	((t) < 128 ? (2 * (t) * (t)) / 255 : 255 - (2 * (255 - (t)) * (255 - (t))) / 255)

// --- CUBIC ---
#define EASE_IN_CUBIC(t)   	(((t) * (t) * (t)) / 65025)
#define EASE_OUT_CUBIC(t)  	(255 - ((255 - (t)) * (255 - (t)) * (255 - (t))) / 65025)
#define EASE_IN_OUT_CUBIC(t)    ((t) < 128 ? (4 * (t) * (t) * (t)) / 65025 : 255 - (4 * (255 - (t)) * (255 - (t)) * (255 - (t))) / 65025)

// --- SINE (Fixed-Point Bhaskara I Approximation) ---
#define EASE_IN_SINE(t)    	(255 - (260100 * (255 - (t))) / (325125 - (t) * (t)))
#define EASE_OUT_SINE(t)   	((260100 * (t)) / (325125 - (255 - (t)) * (255 - (t))))
#define EASE_IN_OUT_SINE(t)	((t) < 128 ? EASE_OUT_SINE(2 * (t)) / 2 : 127 + EASE_IN_SINE(2 * ((t) - 128)) / 2)

// --- EXPONENTIAL (Pseudo-Exponential Bit-Shift Power Curves) ---
#define EASE_IN_EXP(t)     	((t) == 0 ? 0 : (1 << ((t) / 32)) * ((t) % 32) / 32 + (1 << ((t) / 32)) - 1)
#define EASE_OUT_EXP(t)    	((t) == 255 ? 255 : 255 - EASE_IN_EXP(255 - (t)))
#define EASE_IN_OUT_EXP(t) 	((t) < 128 ? EASE_IN_EXP(2 * (t)) / 2 : 128 + EASE_OUT_EXP(2 * ((t) - 128)) / 2)

#define PI 3.14159265358979323846

// Helper to normalize time progress (t/n) safely as a double
#define NORM_T(t, n) ((double)(t) / (double)(n))

// Helper to add 0.5 and cast to uint8_t for correct mathematical rounding
#define TO_U8(val) ((uint8_t)((val) + 0.5))

#define EASE_LINEAR_U8(t, n) TO_U8( \
	NORM_T(t, n) * 255.0 \
)

// ==========================================
// SMOOTHSTEP CURVES (Gentler transitions)
// ==========================================

// Gentler Ease-In (Starts soft, smoothly accelerates)
#define EASE_IN_SMOOTHSTEP_U8(t, n) TO_U8( \
	(0.5 * NORM_T(t, n) + 0.5 * NORM_T(t, n) * NORM_T(t, n)) * 255.0 \
)

// Gentler Ease-Out (Starts faster, smoothly decelerates)
#define EASE_OUT_SMOOTHSTEP_U8(t, n) TO_U8( \
	(1.5 * NORM_T(t, n) - 0.5 * NORM_T(t, n) * NORM_T(t, n)) * 255.0 \
)

// Gentler Ease-In-Out (Classic smooth cubic smoothstep)
#define EASE_IN_OUT_SMOOTHSTEP_U8(t, n) TO_U8( \
	(NORM_T(t, n) * NORM_T(t, n) * (3.0 - 2.0 * NORM_T(t, n))) * 255.0 \
)
// ==========================================
// QUADRATIC CURVES (Power of 2)
// ==========================================
#define EASE_IN_QUAD_U8(t, n) TO_U8( \
	NORM_T(t, n) * NORM_T(t, n) * 255.0 \
)

#define EASE_OUT_QUAD_U8(t, n) TO_U8( \
	NORM_T(t, n) * (2.0 - NORM_T(t, n)) * 255.0 \
)

#define EASE_IN_OUT_QUAD_U8(t, n) TO_U8( \
	(NORM_T(t, n) < 0.5) ? \
	(2.0 * NORM_T(t, n) * NORM_T(t, n)) * 255.0 : \
	((-1.0 + (4.0 - 2.0 * NORM_T(t, n)) * NORM_T(t, n))) * 255.0 \
)

// ==========================================
// CUBIC CURVES (Power of 3)
// ==========================================
#define EASE_IN_CUBIC_U8(t, n) TO_U8( \
	NORM_T(t, n) * NORM_T(t, n) * NORM_T(t, n) * 255.0 \
)

#define EASE_OUT_CUBIC_U8(t, n) TO_U8( \
	(1.0 - ((1.0 - NORM_T(t, n)) * (1.0 - NORM_T(t, n)) * (1.0 - NORM_T(t, n)))) * 255.0 \
)

#define EASE_IN_OUT_CUBIC_U8(t, n) TO_U8( \
	(NORM_T(t, n) < 0.5) ? \
	((4.0 * NORM_T(t, n) * NORM_T(t, n) * NORM_T(t, n)) /255.0) * 255.0 : \
	(((1.0 - ((-2.0 * NORM_T(t, n) + 2.0) * (-2.0 * NORM_T(t, n) + 2.0) * (-2.0 * NORM_T(t, n) + 2.0)) / 2.0)) /255.0) * 255.0 \
)

// ==========================================
// QUARTIC CURVES (Power of 4)
// ==========================================
#define EASE_IN_QUARTIC_U8(t, n) TO_U8( \
	NORM_T(t, n) * NORM_T(t, n) * NORM_T(t, n) * NORM_T(t, n) * 255.0 \
)

#define EASE_OUT_QUARTIC_U8(t, n) TO_U8( \
	(1.0 - ((1.0 - NORM_T(t, n)) * (1.0 - NORM_T(t, n)) * (1.0 - NORM_T(t, n)) * (1.0 - NORM_T(t, n)))) * 255.0 \
)

#define EASE_IN_OUT_QUARTIC_U8(t, n) TO_U8( \
	(NORM_T(t, n) < 0.5) ? \
	(8.0 * NORM_T(t, n) * NORM_T(t, n) * NORM_T(t, n) * NORM_T(t, n)) * 255.0 : \
	((1.0 - (( -2.0 * NORM_T(t, n) + 2.0) * (-2.0 * NORM_T(t, n) + 2.0) * (-2.0 * NORM_T(t, n) + 2.0) * (-2.0 * NORM_T(t, n) + 2.0)) / 2.0)) * 255.0 \
)

// ==========================================
// SINE CURVES (Trigonometric)
// ==========================================
#define EASE_IN_SINE_U8(t, n) TO_U8( \
	(1.0 - cos(NORM_T(t, n) * (PI / 2.0))) * 255.0 \
)

#define EASE_OUT_SINE_U8(t, n) TO_U8( \
	sin(NORM_T(t, n) * (PI / 2.0)) * 255.0 \
)

#define EASE_IN_OUT_SINE_U8(t, n) TO_U8( \
	(-(cos(PI * NORM_T(t, n)) - 1.0) / 2.0) * 255.0 \
)

// Progress helper with rounding protection
static inline uint16_t get_progress_8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    if (t == 0) return 0;
    return (uint16_t)(((uint16_t)t * 255 + (n >> 1)) / n);
}

static inline uint8_t ease_linear_u8(uint8_t t, uint8_t n) {
    return (uint8_t)get_progress_8(t, n);
}

static inline uint8_t ease_in_smoothstep_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint16_t p = get_progress_8(t, n);
    uint32_t sq = ((uint32_t)p * p) >> 8;
    return (uint8_t)((p + sq + 1) >> 1);
}

static inline uint8_t ease_out_smoothstep_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint16_t p = get_progress_8(t, n);
    uint32_t sq = ((uint32_t)p * p) >> 8;
    return (uint8_t)(((3 * p) - sq + 1) >> 1);
}

static inline uint8_t ease_in_out_smoothstep_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    uint32_t sq = p * p;
    uint32_t three_minus_2p = 765 - (p << 1); 
    return (uint8_t)((sq * three_minus_2p) >> 18);
}

static inline uint8_t ease_in_quad_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    return (uint8_t)((p * p + 128) >> 8);
}

static inline uint8_t ease_out_quad_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    return (uint8_t)((p * (510 - p) + 128) >> 8);
}

static inline uint8_t ease_in_out_quad_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    if (p < 128) {
        return (uint8_t)((2 * p * p + 128) >> 8);
    } else {
        uint32_t inv = 255 - p;
        return (uint8_t)(255 - ((2 * inv * inv + 128) >> 8));
    }
}

static inline uint8_t ease_in_cubic_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    return (uint8_t)((p * p * p + 32639) >> 16);
}

static inline uint8_t ease_out_cubic_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    uint32_t inv = 255 - p;
    return (uint8_t)(255 - ((inv * inv * inv + 32639) >> 16));
}

static inline uint8_t ease_in_out_cubic_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    if (p < 128) {
        return (uint8_t)((p * p * p + 16319) >> 14);
    } else {
        uint32_t inv = 255 - p;
        return (uint8_t)(255 - ((inv * inv * inv + 16319) >> 14));
    }
}

static inline uint8_t ease_in_quartic_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    uint32_t sq = (p * p) >> 8;
    return (uint8_t)((sq * sq + 127) >> 8);
}

static inline uint8_t ease_out_quartic_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    uint32_t inv = 255 - p;
    uint32_t sq = (inv * inv) >> 8;
    return (uint8_t)(255 - ((sq * sq + 127) >> 8));
}

static inline uint8_t ease_in_out_quartic_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    if (p < 128) {
        uint32_t p2 = p * p;
        return (uint8_t)(((p2 * p2) + 4194303) >> 23);
    } else {
        uint32_t inv = 255 - p;
        uint32_t inv2 = inv * inv;
        return (uint8_t)(255 - (((inv2 * inv2) + 4194303) >> 23));
    }
}

// Fixed-point sine approximations mapping cleanly to 0-255 bounds
static inline uint8_t ease_in_sine_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    return (uint8_t)((p * p * (376 - p)) >> 16);
}


static inline uint8_t ease_out_sine_u8(uint8_t t, uint8_t n) {
    if (t >= n) return 255;
    uint32_t p = get_progress_8(t, n);
    
    // Formula approximation: 1.57079*p - 0.57079*(p^3 / 255^2)
    uint32_t term1 = (p * 402) >> 8;
    uint32_t term2 = (p * p * p) / 113921;
    
    return (uint8_t)(term1 - term2);
}
static inline uint8_t ease_in_out_sine_u8(uint8_t t, uint8_t n) {
    return ease_in_out_smoothstep_u8(t, n);
}

