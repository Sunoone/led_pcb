// Defines some compile and runtime bitshift macros which circular shift sections
// The circle is relative to the section shifted
#define SAFE_WINDOW(start, end) ((((end - 1) - (start)) % 8) + 1)
#define WINDOW_MASK(start, end) ((uint8_t)(((1U << SAFE_WINDOW(start, end)) - 1) << (start)))
#define CIRCLE_SHIFT_LEFT(value, shift, start, end) \
    ((uint8_t)( \
        ((uint8_t)(value) & ~WINDOW_MASK(start, end)) | \
        ((uint8_t)( \
            (((uint8_t)((value) >> (start)) & ((1U << SAFE_WINDOW(start, end)) - 1)) << ((shift) % SAFE_WINDOW(start, end))) | \
            (((uint8_t)((value) >> (start)) & ((1U << SAFE_WINDOW(start, end)) - 1)) >> (SAFE_WINDOW(start, end) - ((shift) % SAFE_WINDOW(start, end)))) \
        ) & ((1U << SAFE_WINDOW(start, end)) - 1)) << (start) \
    ))

#define CIRCLE_SHIFT_RIGHT(value, shift, start, end) \
    ((uint8_t)( \
        ((uint8_t)(value) & ~WINDOW_MASK(start, end)) | \
        ((uint8_t)( \
            (((uint8_t)((value) >> (start)) & ((1U << SAFE_WINDOW(start, end)) - 1)) >> ((shift) % SAFE_WINDOW(start, end))) | \
            (((uint8_t)((value) >> (start)) & ((1U << SAFE_WINDOW(start, end)) - 1)) << (SAFE_WINDOW(start, end) - ((shift) % SAFE_WINDOW(start, end)))) \
        ) & ((1U << SAFE_WINDOW(start, end)) - 1)) << (start) \
    ))

