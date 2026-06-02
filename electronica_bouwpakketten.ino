#define BUTTERFLY

// Options:
//  BAT
//  BUTTERFLY
//  CAT_UFO
//  CAT_ROCKET
//  CAT_SPACESUIT
//  CAT_MOON
//  CAT_SATURN
//  Always requires one define! Will error otherwise!

#include <stdint.h>
#include <assert.h>
#include "macro_ease.h"
#include "macro_random.h"

// Some simple defines to avoid long types
#define u8 uint8_t 
#define u16 uint16_t 
#define i16 int16_t 
#define u32 unsigned long

// Pin definities
#define PB0 0
#define PB1 1
#define PB2 2
#define PB3 3
#define PB4 4

#define DEFAULT_FRAME_DURATION 10 

#define FRAME_BACKWARD 0b00100000
#define DURATION_BACKWARD 0b01000000
#define REVERSE FRAME_BACKWARD | DURATION_BACKWARD
#define BOUNCE 0b10000000

// Pack it into 8 bits
typedef enum __attribute__((packed)) {
// typedef enum {
  EASE_LINEAR = 0,
  EASE_SMOOTH_IN,
  EASE_SMOOTH_OUT,
  EASE_SMOOTH_IN_OUT,
  EASE_QUAD_IN,
  EASE_QUAD_OUT,
  EASE_QUAD_IN_OUT,
  EASE_CUBIC_IN,
  EASE_CUBIC_OUT,
  EASE_CUBIC_IN_OUT,
  EASE_QUARTIC_IN,
  EASE_QUARTIC_OUT,
  EASE_QUARTIC_IN_OUT,
  EASE_SINE_IN,
  EASE_SINE_OUT,
  EASE_SINE_IN_OUT,
  EASE_RANDOM_MARGIN,
  EASE_COUNT,
} EaseType;
#define RANDOM_MARGIN_RANGE 15 // Maximum pixel/brightness value drift up or down

// Charlie helper - Makes it easier to map LEDs
#define CHARLIE_PINS(in, out) set_all_pins_as_input(); pinMode(in, OUTPUT); pinMode(out, OUTPUT); digitalWrite(in, HIGH) // Kijk op het schema naar de LED anode en cathode. De pin in gaat naar de anode
 
// Led group which LED's will light up
// Supports only up to 20 LEDS (technically 24)
typedef struct {
    u8 size;
    u8 arr[20]; 
} LedGroup;

// Every LED device is separated into 3 led sections of max 8 LEDS
// Each section's LED state is stored in a single byte
// The mapping (function implementation of charlie_write) dictates which bit relates to which LED
#define LED_SECTION_STATE u8



union LedFrameData {
  const LED_SECTION_STATE data[3];
  struct {
    const LED_SECTION_STATE section_a;
    const LED_SECTION_STATE section_b;
    const LED_SECTION_STATE section_c;
  };
};

typedef struct {
  const u8 size;
  const LedFrameData *data;
} LedFrameDataArr;

// Normalized with a range from 0-255
typedef struct {
  const u8 size;
  const u8 *data;
} NormalizedDurationArr;

// Create LED clips per section
typedef struct {
  const u16 duration; // Clip duration in deci-milliseconds
  const u8 settings; // Bit 1-5 are loop counts - 0 loops means it will be skipped!
                     // Bit 6 is animating frames forward
                     // Bit 7 is animating durations forward
                     // Bit 8 is whether or not to bounce. NOTE that bounce consumes a loop! 
  const EaseType ease;
  const LedFrameDataArr frame_data_arr; 
} LedClip;


// Retrieve the actual clip frame duration
inline u32 get_clip_frame_duration(u16 duration, u8 normalized_frame_duration) {
    u32 duration_ms = duration * normalized_frame_duration;
    return duration_ms >> 8;
}


// Pin functions forward declarations
void set_all_pins_as_input(); 
void charlie_write(u8 x); // In deze functie wordt de mapping voor elke pcb opgelost

void set_ease_array(EaseType ease, u8 size, u8 arr[8]) {
    u8 prev_val = 0;
    u8 current_val = 0;

    for (u8 i = 0; i < size; ++i) {
        u8 step = i + 1;
        
        switch(ease) {
            case EASE_LINEAR:         current_val = ease_linear_u8(step, size); break;
            case EASE_SMOOTH_IN:      current_val = ease_in_smoothstep_u8(step, size); break;
            case EASE_SMOOTH_OUT:     current_val = ease_out_smoothstep_u8(step, size); break;
            case EASE_SMOOTH_IN_OUT:  current_val = ease_in_out_smoothstep_u8(step, size); break;
            case EASE_QUAD_IN:        current_val = ease_in_quad_u8(step, size); break;
            case EASE_QUAD_OUT:       current_val = ease_out_quad_u8(step, size); break;
            case EASE_QUAD_IN_OUT:    current_val = ease_in_out_quad_u8(step, size); break;
            case EASE_CUBIC_IN:       current_val = ease_in_cubic_u8(step, size); break;
            case EASE_CUBIC_OUT:      current_val = ease_out_cubic_u8(step, size); break;
            case EASE_CUBIC_IN_OUT:   current_val = ease_in_out_cubic_u8(step, size); break;
            case EASE_QUARTIC_IN:     current_val = ease_in_quartic_u8(step, size); break;
            case EASE_QUARTIC_OUT:    current_val = ease_out_quartic_u8(step, size); break;
            case EASE_QUARTIC_IN_OUT: current_val = ease_in_out_quartic_u8(step, size); break;
            case EASE_SINE_IN:        current_val = ease_in_sine_u8(step, size); break;
            case EASE_SINE_OUT:       current_val = ease_out_sine_u8(step, size); break;
            case EASE_SINE_IN_OUT:    current_val = ease_in_out_sine_u8(step, size); break;
            case EASE_RANDOM_MARGIN: 
            {
                if (step >= size) {
                    current_val = 255; 
                } else {
                    u8 baseline = ease_linear_u8(step, size);
                    i16 offset = random(-RANDOM_MARGIN_RANGE, RANDOM_MARGIN_RANGE + 1);
                    i16 randomized = (i16)baseline + offset;
                    if (randomized < prev_val) randomized = prev_val; 
                    if (randomized > 255) randomized = 255;
                    current_val = (u8)randomized;
                }
                break;
            }
            default: return;
        }
        arr[i] = current_val - prev_val;
        prev_val = current_val;
    }  
}

const LedFrameData default_blink_1_data[4] = {
  { 0b10101010, 0b01010101, 0b10101010 },
  { 0b00000000, 0b00000000, 0b00000000 },
  { 0b01010101, 0b10101010, 0b01010101 },
  { 0b00000000, 0b00000000, 0b00000000 },
};
const LedFrameData default_blink_2_data[3] = {
  { 0b11111111, 0b00000000, 0b00000000 },
  { 0b00000000, 0b11111111, 0b00000000 },
  { 0b00000000, 0b00000000, 0b11111111 },
 };
const LedFrameData default_shift_left_data[8] = {
  { 0b00000001, 0b00000001, 0b00111100 },
  { 0b00000010, 0b00000010, 0b00111100 },
  { 0b00000100, 0b00000100, 0b11000011 },
  { 0b00001000, 0b00001000, 0b11000011 },
  { 0b00010000, 0b00010000, 0b00111100 },
  { 0b00100000, 0b00100000, 0b00111100 },
  { 0b01000000, 0b01000000, 0b11000011 },
  { 0b10000000, 0b10000000, 0b11000011 },
};
const LedFrameData default_random_data[8] = {
  { (u8)random(255), (u8)random(255), (u8)random(255) },
  { (u8)random(255), (u8)random(255), (u8)random(255) },
  { (u8)random(255), (u8)random(255), (u8)random(255) },
  { (u8)random(255), (u8)random(255), (u8)random(255) },
  { (u8)random(255), (u8)random(255), (u8)random(255) },
  { (u8)random(255), (u8)random(255), (u8)random(255) },
  { (u8)random(255), (u8)random(255), (u8)random(255) },
  { (u8)random(255), (u8)random(255), (u8)random(255) },
};

const LedFrameDataArr default_blink_1_animation { 4, default_blink_1_data};
const LedFrameDataArr default_blink_2_animation { 3, default_blink_2_data };
const LedFrameDataArr default_shift_left_animation { 8, default_shift_left_data };
const LedFrameDataArr default_random_animation { 8, default_random_data };

const LedClip clip_default_blink_1 = { DEFAULT_FRAME_DURATION * 4 * 4, 2, EASE_SMOOTH_OUT, default_blink_1_animation };
const LedClip clip_default_blink_2 = { DEFAULT_FRAME_DURATION * 3 * 8, 2, EASE_LINEAR, default_blink_2_animation };
const LedClip clip_default_shift_left = { DEFAULT_FRAME_DURATION * 8, 4 | BOUNCE, EASE_SMOOTH_OUT, default_shift_left_animation };
const LedClip clip_default_random = { DEFAULT_FRAME_DURATION * 8 * 8, 2, EASE_RANDOM_MARGIN, default_random_animation };

// ==================================================================================
//                                  MAPPING
// ==================================================================================

// BAT MAPPING
#ifdef BAT 

void charlie_write(u8 x) {
  switch (x) {
    case 0: set_all_pins_as_input(); break; // All LEDs off

    // Section A - Left upper wing
    case 1: CHARLIE_PINS(PB0, PB1); break;  // D2
    case 2: CHARLIE_PINS(PB2, PB1); break;  // D3
    case 3: CHARLIE_PINS(PB1, PB2); break;  // D4
    case 4: CHARLIE_PINS(PB2, PB0); break;  // D5
    case 5: CHARLIE_PINS(PB0, PB2); break;  // D6
    case 6: CHARLIE_PINS(PB1, PB4); break;  // D7
    case 7: CHARLIE_PINS(PB4, PB1); break;  // D8
    case 8: CHARLIE_PINS(PB3, PB1); break;  // D9
                                            
    // Section B - Right upper wing
    case 9: CHARLIE_PINS(PB0, PB3); break; // D12
    case 10: CHARLIE_PINS(PB2, PB4); break; // D13
    case 11: CHARLIE_PINS(PB4, PB2); break; // D14
    case 12: CHARLIE_PINS(PB4, PB0); break; // D15
    case 13: CHARLIE_PINS(PB0, PB4); break; // D16
    case 14: CHARLIE_PINS(PB2, PB3); break; // D17
    case 15: CHARLIE_PINS(PB3, PB2); break; // D18
    case 16: CHARLIE_PINS(PB3, PB4); break; // D19

    // Section C - Body and head
    case 17: CHARLIE_PINS(PB1, PB3); break; // D10
    case 18: CHARLIE_PINS(PB4, PB3); break; // D20
    case 19: CHARLIE_PINS(PB1, PB0); break; // D1
    case 20: CHARLIE_PINS(PB3, PB0); break; // D11
    default: break;
  }
}


const LedFrameData outer_to_inner_data[6] = {
  { 0b00010000, 0b00010000, 0b00000000 },
  { 0b00101000, 0b00101000, 0b00000000 },
  { 0b01000100, 0b01000100, 0b00000000 },
  { 0b10000010, 0b10000010, 0b00000000 },
  { 0b00000001, 0b00000001, 0b11000011 },
  { 0b00000000, 0b00000000, 0b00111100 },
};
const LedFrameData section_c_flash_data[2] = {
  { 0b00000000, 0b00000000, 0b00000000 },
  { 0b00000000, 0b00000000, 0b00111100 },
 };
const LedFrameData skeleton_flash_data[2] = {
  { 0b00000000, 0b00000000, 0b00000000 },
  { 0b01111111, 0b01111111, 0b01111110 },
 };
const LedFrameData face_data[1] = {
  { 0b00000000, 0b00000000, 0b00111100 },
 };
const LedFrameData inner_to_outer_data[6] = {
  { 0b00000001, 0b00000001, 0b00111100 },
  { 0b00000011, 0b00000011, 0b01111110 },
  { 0b00000111, 0b00000111, 0b01111110 },
  { 0b00100111, 0b00100111, 0b01111110 },
  { 0b01110111, 0b01110111, 0b01111110 },
  { 0b01111111, 0b01111111, 0b01111110 },
};
const LedFrameData top_down_data[6] = {
  { 0b00001000, 0b00001000, 0b00000000 },
  { 0b00010100, 0b00010100, 0b00000000 },
  { 0b00000010, 0b00000010, 0b00111100 },
  { 0b00100001, 0b00100001, 0b01000010 },
  { 0b01000000, 0b01000000, 0b00000000 },
  { 0b10000000, 0b10000000, 0b10000001 },
};
const LedFrameData shift_left_data[8] = {
  { 0b00000001, 0b00000001, 0b11111111 },
  { 0b00000010, 0b00000010, 0b11111111 },
  { 0b00000100, 0b00000100, 0b11111111 },
  { 0b00001000, 0b00001000, 0b00000000 },
  { 0b00010000, 0b00010000, 0b00000000 },
  { 0b00100000, 0b00100000, 0b00000000 },
  { 0b01000000, 0b01000000, 0b00000000 },
  { 0b10000000, 0b10000000, 0b00000000 },
};

const LedFrameDataArr outer_to_inner{ 6, outer_to_inner_data };
const LedFrameDataArr section_c_flash { 2, section_c_flash_data };
const LedFrameDataArr skeleton_flash { 2, skeleton_flash_data };
const LedFrameDataArr face { 1, face_data };
const LedFrameDataArr inner_to_outer{ 6, inner_to_outer_data };
const LedFrameDataArr top_down { 6, top_down_data };
const LedFrameDataArr shift_left_8 { 8, shift_left_data };

const LedClip clip_outer_to_inner = { DEFAULT_FRAME_DURATION * 6, 3, EASE_SMOOTH_OUT, outer_to_inner };
const LedClip clip_flash = { DEFAULT_FRAME_DURATION * 8, 3, EASE_LINEAR, section_c_flash };
const LedClip clip_skeleton_flash = { DEFAULT_FRAME_DURATION * 8, 3, EASE_LINEAR, skeleton_flash };
const LedClip clip_face = { DEFAULT_FRAME_DURATION * 4 * 8, 3, EASE_LINEAR, face };
const LedClip clip_inner_to_outer = { DEFAULT_FRAME_DURATION * 12, 2, EASE_SMOOTH_IN, inner_to_outer };
const LedClip clip_top_down = { DEFAULT_FRAME_DURATION * 12, 4 | BOUNCE, EASE_SMOOTH_IN, top_down };
const LedClip clip_shift_left = { DEFAULT_FRAME_DURATION * 8, 3 | BOUNCE, EASE_SINE_IN, shift_left_8 };

#define CLIP_COUNT 7
LedClip clips[CLIP_COUNT] = {
  clip_outer_to_inner,
  clip_face,
  clip_flash,
  clip_inner_to_outer,
  clip_shift_left,
  clip_flash,
  clip_top_down,
};

#endif

// BUTTERFLY MAPPING
#ifdef BUTTERFLY

void charlie_write(u8 x) {
  switch (x) {
    case 0: set_all_pins_as_input(); break; // All LEDs off

    // Section A -Left wing
    case 1: CHARLIE_PINS(PB1, PB0); break;  // D4
    case 2: CHARLIE_PINS(PB0, PB1); break;  // D3
    case 3: CHARLIE_PINS(PB0, PB4); break;  // D2
    case 4: CHARLIE_PINS(PB4, PB0); break;  // D1
    case 5: CHARLIE_PINS(PB4, PB1); break;  // D5
    case 6: CHARLIE_PINS(PB1, PB4); break;  // D6
    case 7: CHARLIE_PINS(PB2, PB0); break;  // D9

    // Section B - Right wing
    case 9: CHARLIE_PINS(PB2, PB1); break;  // D18
    case 10: CHARLIE_PINS(PB1, PB2); break; // D17
    case 11: CHARLIE_PINS(PB3, PB2); break; // D20
    case 12: CHARLIE_PINS(PB2, PB3); break; // D19
    case 13: CHARLIE_PINS(PB1, PB3); break; // D16
    case 14: CHARLIE_PINS(PB3, PB1); break; // D15
    case 15: CHARLIE_PINS(PB0, PB2); break; // D10

    // Section C - Lower wing sections - First 3 bits are the left side, last 3 bits are the right side, mirroring the left side
    case 17: CHARLIE_PINS(PB0, PB3); break; // D8
    case 18: CHARLIE_PINS(PB3, PB0); break; // D7
    case 19: CHARLIE_PINS(PB3, PB4); break; // D11
    case 22: CHARLIE_PINS(PB4, PB3); break; // D12
    case 23: CHARLIE_PINS(PB2, PB4); break; // D13
    case 24: CHARLIE_PINS(PB4, PB2); break; // D14

    default: break;
  }
}

#define CLIP_COUNT 4
LedClip clips[CLIP_COUNT] = {
  clip_default_blink_1,
  clip_default_blink_2,
  clip_default_shift_left,
  clip_default_random,
};
#endif

// CAT_UFO MAPPING
#ifdef CAT_UFO 

// Bits are set from range 1-7 in the slight hope it might be more compatible with other animations
void charlie_write(u8 x) {
  switch (x) {
    case 0: set_all_pins_as_input(); break; // All LEDs off

    // Section A - Lower ufo part
    case 2: CHARLIE_PINS(PB0, PB4); break;  // D1-2 
    case 3: CHARLIE_PINS(PB1, PB0); break;  // D3
    case 4: CHARLIE_PINS(PB1, PB4); break;  // D5
    case 5: CHARLIE_PINS(PB4, PB1); break; // D6
    case 6: CHARLIE_PINS(PB3, PB0); break; // D7
    case 7: CHARLIE_PINS(PB0, PB3); break;  // D8
                                            //
   // Section B - Ufo ring
    case 10: CHARLIE_PINS(PB0, PB2); break;  // D9
    case 11: CHARLIE_PINS(PB4, PB3); break; // D10
    case 12: CHARLIE_PINS(PB4, PB2); break; // D11
    case 13: CHARLIE_PINS(PB3, PB1); break; // D12
    case 14: CHARLIE_PINS(PB1, PB2); break;  // D13
    case 15: CHARLIE_PINS(PB3, PB2); break; // D14

    // Section C - Ufo top
    case 17: CHARLIE_PINS(PB0, PB1); break;  // D4
                                           //
    default: break;
  }
}

#define CLIP_COUNT 4
LedClip clips[CLIP_COUNT] = {
  clip_default_blink_1,
  clip_default_blink_2,
  clip_default_shift_left,
  clip_default_random,
};

#endif

// CAT_ROCKET MAPPING
#ifdef CAT_ROCKET  

void charlie_write(u8 x) {
  switch (x) {
    case 0: set_all_pins_as_input(); break; // All LEDs off

    // Section A - Lower flame
    case 1: CHARLIE_PINS(PB0, PB3); break;  // D8
    case 2: CHARLIE_PINS(PB1, PB0); break;  // D3
    case 3: CHARLIE_PINS(PB3, PB4); break; // D11
    case 4: CHARLIE_PINS(PB0, PB1); break;  // D4
    case 5: CHARLIE_PINS(PB4, PB1); break; // D6
    case 6: CHARLIE_PINS(PB1, PB4); break;  // D5
    case 7: CHARLIE_PINS(PB4, PB2); break; // D14

    // Section B - Direction lights and upper flame
    case 9: CHARLIE_PINS(PB3, PB1); break; // D15
    case 10: CHARLIE_PINS(PB4, PB0); break; // D1
    case 11: CHARLIE_PINS(PB0, PB4); break;  // D2
    case 12: CHARLIE_PINS(PB3, PB0); break; // D7
    case 13: CHARLIE_PINS(PB3, PB2); break; // D20

    // Section C - Ring and nose
    case 17: CHARLIE_PINS(PB2, PB0); break;  // D9
    case 18: CHARLIE_PINS(PB0, PB2); break;  // D10
    case 19: CHARLIE_PINS(PB4, PB3); break; // D12
    case 20: CHARLIE_PINS(PB2, PB4); break; // D13
    case 21: CHARLIE_PINS(PB1, PB3); break;  // D16
    case 22: CHARLIE_PINS(PB2, PB1); break; // D17
    case 23: CHARLIE_PINS(PB1, PB2); break;  // D18
    case 24: CHARLIE_PINS(PB2, PB3); break; // D19

    default: break;
  }
}
#define CLIP_COUNT 4
LedClip clips[CLIP_COUNT] = {
  clip_default_blink_1,
  clip_default_blink_2,
  clip_default_shift_left,
  clip_default_random,
};
#endif

// CAT_SPACESUIT MAPPING
#ifdef CAT_SPACESUIT 

void charlie_write(u8 x) {
  switch (x) {
    case 0: set_all_pins_as_input(); break; // All LEDs off

    // Section A - Kraag van links naar rechts in rood
    case 1: CHARLIE_PINS(PB4, PB3); break; // D10_red
    case 2: CHARLIE_PINS(PB4, PB2); break; // D11_red
    case 3: CHARLIE_PINS(PB3, PB1); break; // D12_red
    case 4: CHARLIE_PINS(PB1, PB2); break; // D13_red
    case 5: CHARLIE_PINS(PB3, PB2); break; // D14_red
    case 6: CHARLIE_PINS(PB0, PB2); break; // D9

    // Section B - Kraag van links naar rechts in groen
    case 9: CHARLIE_PINS(PB3, PB4); break;  // D10_green
    case 10: CHARLIE_PINS(PB2, PB4); break; // D11_green
    case 11: CHARLIE_PINS(PB1, PB3); break; // D12_green
    case 12: CHARLIE_PINS(PB2, PB1); break; // D13_green
    case 13: CHARLIE_PINS(PB2, PB3); break; // D14_green
    // case 14: CHARLIE_PINS(PB2, PB0); break; // D9

    // Section C - Knopjes van boven naar beneden, eerst in rood, dan groen
    case 17: CHARLIE_PINS(PB3, PB0); break; // D18_red
    case 18: CHARLIE_PINS(PB4, PB1); break; // D17_red
    case 19: CHARLIE_PINS(PB0, PB1); break; // D16_green_or_red
    case 20: CHARLIE_PINS(PB0, PB4); break; // D15_red
    case 21: CHARLIE_PINS(PB0, PB3); break; // D18_green
    case 22: CHARLIE_PINS(PB1, PB4); break; // D17_green
    case 23: CHARLIE_PINS(PB1, PB0); break; // D16_green_or_red
    case 24: CHARLIE_PINS(PB4, PB0); break; // D15_green
    default: break;
  }
}

// Flash red, then green
const LedFrameData flash_1_frame_data[2] = {
  { 0b00000000, 0b00000000, 0b00000000 },
  { 0b11110101, 0b00000000, 0b00000101 },
 };
// Flash all
const LedFrameData flash_2_frame_data[2] = {
  { 0b00000000, 0b00000000, 0b00000000 },
  { 0b00000000, 0b11101010, 0b01010000 },
 };
// Alternate between red and green
const LedFrameData all_on_1_frame_data[2] = {
  { 0b11101010, 0b00000000, 0b00001010 },
  { 0b00000000, 0b11110101, 0b01010000 },
 };
// Alternate between red and green mixes
const LedFrameData all_on_2_frame_data[2] = {
  { 0b01010101, 0b10101010, 0b01010101 },
  { 0b10101010, 0b01010101, 0b10101010 },
 };
const LedFrameData all_off_frame_data[1] = {
  { 0b00000000, 0b00000000, 0b00000000 },
 };
// Runs through all the buttons while animating the ring from the middle
const LedFrameData unique_1_frame_data[8] = {
  { 0b00000100, 0b00000000, 0b00000001 },
  { 0b00000100, 0b00000000, 0b00000010 },
  { 0b00000000, 0b00001010, 0b00000100 },
  { 0b00000000, 0b00001010, 0b00001000 },
  { 0b00010001, 0b00000000, 0b00010000 },
  { 0b00010001, 0b00000000, 0b00100000 },
  { 0b00000000, 0b00010001, 0b01000000 },
  { 0b00000000, 0b00010001, 0b10000000 },
};
// Ring from left to right with some button flourish
const LedFrameData unique_2_frame_data[8] = {
  { 0b00100000, 0b00000000, 0b00000000 },
  { 0b00100001, 0b00000000, 0b00000000 },
  { 0b00100010, 0b00000001, 0b00000000 },
  { 0b00100100, 0b00000010, 0b00000000 },
  { 0b00001000, 0b00000100, 0b00000000 },
  { 0b00010000, 0b00001000, 0b00000000 },
  { 0b00000000, 0b00010000, 0b00000000 },
  { 0b00000000, 0b00000000, 0b00000000 },
};

const LedFrameDataArr flash_1_animation { 2, flash_1_frame_data };
const LedFrameDataArr flash_2_animation { 2, flash_2_frame_data };
const LedFrameDataArr all_on_1_animation { 2, all_on_1_frame_data };
const LedFrameDataArr all_on_2_animation { 2, all_on_2_frame_data };
const LedFrameDataArr all_off_animation { 1, all_off_frame_data };
const LedFrameDataArr unique_1_animation { 8, unique_1_frame_data };
const LedFrameDataArr unique_2_animation { 8, unique_2_frame_data };

#define SLOWDOWN_MULTIPLIER 2

LedClip clip_flash_1 = { DEFAULT_FRAME_DURATION * 4 * SLOWDOWN_MULTIPLIER, 3, EASE_LINEAR, flash_1_animation };
LedClip clip_flash_2 = { DEFAULT_FRAME_DURATION * 2 * SLOWDOWN_MULTIPLIER, 3, EASE_LINEAR, flash_2_animation };
LedClip clip_all_on_1 = { DEFAULT_FRAME_DURATION * 2 * SLOWDOWN_MULTIPLIER, 1, EASE_LINEAR, all_on_1_animation };
LedClip clip_all_on_2 = { DEFAULT_FRAME_DURATION * 2 * 8 * SLOWDOWN_MULTIPLIER, 1, EASE_LINEAR, all_on_2_animation };
LedClip clip_all_off = { DEFAULT_FRAME_DURATION * 8 * SLOWDOWN_MULTIPLIER, 1, EASE_SMOOTH_OUT, all_off_animation };
LedClip clip_unique_1 = { DEFAULT_FRAME_DURATION * 8 * SLOWDOWN_MULTIPLIER, 1, EASE_SMOOTH_IN, unique_1_animation };
LedClip clip_unique_1_reverse = { DEFAULT_FRAME_DURATION * 8 * SLOWDOWN_MULTIPLIER, 1 | REVERSE, EASE_SMOOTH_IN, unique_1_animation };
LedClip clip_unique_2 = { DEFAULT_FRAME_DURATION * 8 , 1 , EASE_SMOOTH_IN_OUT, unique_2_animation };
LedClip clip_unique_2_bounce = { DEFAULT_FRAME_DURATION * 8 , 8 | BOUNCE, EASE_SMOOTH_IN_OUT, unique_2_animation };

#define CLIP_COUNT 21
LedClip clips[CLIP_COUNT] = {
  clip_unique_2,
  clip_all_off,
  clip_unique_2,
  clip_all_off,
  clip_unique_2,
  clip_all_off,
  clip_unique_2,
  clip_all_off,
  clip_unique_1,
  clip_flash_1,
  clip_all_on_1,
  clip_unique_2_bounce,
  clip_flash_2,
  clip_all_on_2,
};
#endif

// CAT_MOON MAPPING 
#ifdef CAT_MOON

void charlie_write(u8 x) {
  switch (x) {
    case 0: set_all_pins_as_input(); break; // All LEDs off

    // Section A Moon - tiny leds
    case 1: CHARLIE_PINS(PB4, PB0); break;  // D1
    case 2: CHARLIE_PINS(PB1, PB0); break;  // D3
    case 3: CHARLIE_PINS(PB1, PB4); break;  // D5
    case 4: CHARLIE_PINS(PB3, PB0); break;  // D7
    case 5: CHARLIE_PINS(PB0, PB3); break;  // D8
    case 6: CHARLIE_PINS(PB4, PB1); break;  // D6
    case 7: CHARLIE_PINS(PB0, PB1); break;  // D4
    case 8: CHARLIE_PINS(PB0, PB4); break;  // D2
                                            
    // Section B - Green leds
    case 9: CHARLIE_PINS(PB4, PB3); break; // D10_green
    case 10: CHARLIE_PINS(PB4, PB2); break; // D11_green
    case 11: CHARLIE_PINS(PB0, PB2); break; // D9_green
    case 12: CHARLIE_PINS(PB3, PB1); break; // D12_green
    case 13: CHARLIE_PINS(PB1, PB2); break; // D13_green
    case 14: CHARLIE_PINS(PB3, PB2); break; // D14_green

    // Section C - Purple leds
    case 17: CHARLIE_PINS(PB3, PB4); break;  // D10_purple
    case 18: CHARLIE_PINS(PB2, PB4); break; // D11_purple
    case 19: CHARLIE_PINS(PB2, PB0); break; // D9_purple
    case 20: CHARLIE_PINS(PB1, PB3); break; // D12_purple
    case 21: CHARLIE_PINS(PB2, PB1); break; // D13_purple
    case 22: CHARLIE_PINS(PB2, PB3); break; // D14_purple
                                            
    default: break;
  }
}

#define CLIP_COUNT 4
LedClip clips[CLIP_COUNT] = {
  clip_default_blink_1,
  clip_default_blink_2,
  clip_default_shift_left,
  clip_default_random,
};

#endif

// CAT_SATURN MAPPING
#ifdef CAT_SATURN

void charlie_write(u8 x) {
  switch (x) {
    case 0: set_all_pins_as_input(); break; // All LEDs off

    // Section A Saturnus ring van links naar rechts
    case 1: CHARLIE_PINS(PB4, PB0); break;  // D1
    case 2: CHARLIE_PINS(PB0, PB4); break;  // D2
    case 3: CHARLIE_PINS(PB1, PB0); break;  // D3
    case 4: CHARLIE_PINS(PB0, PB1); break;  // D4
    case 5: CHARLIE_PINS(PB1, PB4); break;  // D5
    case 6: CHARLIE_PINS(PB4, PB1); break;  // D6
    case 7: CHARLIE_PINS(PB3, PB0); break;  // D7
    case 8: CHARLIE_PINS(PB0, PB3); break;  // D8
                                            
    // Section B - Lichtjes op saturnus
    case 14: CHARLIE_PINS(PB4, PB2); break; // D11_purple
    case 10: CHARLIE_PINS(PB3, PB2); break; // D14_purple
    case 9: CHARLIE_PINS(PB1, PB2); break;  // D13_purple
    case 11: CHARLIE_PINS(PB4, PB3); break; // D10_purple
    case 12: CHARLIE_PINS(PB0, PB2); break; // D9_purple
    case 13: CHARLIE_PINS(PB3, PB1); break; // D12_purple
                                            
    // Section C - 
    case 17: CHARLIE_PINS(PB1, PB2); break; // D13_green 5
    case 18: CHARLIE_PINS(PB3, PB2); break; // D14_green 6
    case 19: CHARLIE_PINS(PB4, PB3); break; // D10_green 1
    case 20: CHARLIE_PINS(PB0, PB2); break; // D9_green 3
    case 21: CHARLIE_PINS(PB3, PB1); break; // D12_green 4 
    case 22: CHARLIE_PINS(PB4, PB2); break; // D11_green  2
    default: break;
  }
}

#define CLIP_COUNT 4
LedClip clips[CLIP_COUNT] = {
  clip_default_blink_1,
  clip_default_blink_2,
  clip_default_shift_left,
  clip_default_random,
};

#endif




//////////////////////////////////////////////////
// Variaties
//////////////////////////////////////////////////

// LedState consist of 3 bytes which are mapped to LEDs
// LedGroup consists of 20 u8 with indices for each led within the group. It keeps track of its size as well
void led_section_states_to_led_group(const u8 section_a, const u8 section_b, const u8 section_c, LedGroup *arr){
  u8 size = 0;
  for(u8 i = 0; i < 8; ++i) {
      if ((section_a >> i) & 1U){
        arr->arr[size] = i + 1;
        size++;
      }
      if ((section_b >> i) & 1U){
        arr->arr[size] = i + 1 + 8;
        size++;
      }
      if ((section_c >> i) & 1U){
        arr->arr[size] = i + 1 + 16;
        size++;
      }
  }
  arr->size = size;
}
void set_all_pins_as_input() {
  pinMode(PB0, INPUT);
  pinMode(PB1, INPUT);
  pinMode(PB2, INPUT);
  pinMode(PB3, INPUT);
  pinMode(PB4, INPUT);
}

void run_test_routine() {
    for (u8 i = 0; i < 5; ++i){
      led_on(1);
      delay(200);
      all_leds_off();
      delay(200);
    }
    for(u8 i = 1; i < 21; ++i){
      led_on(i);
      delay(1000);
    }
}

inline void led_on(u8 x) {
  charlie_write(x);
}

inline void all_leds_off() {
  charlie_write(0);
}

void show_led_group(const LedGroup *ledGroup, u32 durationMs) {
    u32 start = millis();
    // Calculate relative delay depending on how many LEDS are on
    u32 delayDurationMs = 2 - ((ledGroup->size - 15) / 5);
    if (ledGroup->size) {
      while((millis() - start) < durationMs) {
        for (u8 i = 0; i < ledGroup->size; ++i) {
          led_on(ledGroup->arr[i]);
          // delay(delayDurationMs);
          delay(1);
          
        }
      }
    }
    else {
      all_leds_off();
      delay(durationMs);
    }
    all_leds_off();
}

//////////////////////////////////////////////////
// Setup en loop
//////////////////////////////////////////////////

u8 clip_index = 0;
u8 bounce = 0;

LedGroup group = { 0 };
LedClip *current_clip_ptr = NULL;

u8 ease_arr[8] = { 0 };

void setup() {
  all_leds_off();
  
  // Every upload the seed will be unique
  randomSeed(ARDUINO_COMPILE_SEED);
  clip_index = (u8)random(CLIP_COUNT);

  current_clip_ptr = &clips[clip_index];
}

void loop() {
    u8 loop_count = (current_clip_ptr->settings & 0x0F);
    if (loop_count == 0) loop_count = 1;
    
    u8 reverse_frames    = (current_clip_ptr->settings >> 5) & 1U;
    u8 reverse_ease = (current_clip_ptr->settings >> 6) & 1U;
    u8 bounce_enabled   = (current_clip_ptr->settings >> 7) & 1U;
    u8 bounce = 0;

    u8 frame_arr_size = current_clip_ptr->frame_data_arr.size;
    set_ease_array(current_clip_ptr->ease, frame_arr_size, ease_arr);

    // Loop for loop count
    for(u8 l = 0; l < loop_count; ++l) {
      // Loop for frame count in clip
      for(u8 i = 0; i < frame_arr_size; ++i) {
        // Flip direction on reverse or bounce
        u8 frame_direction = (reverse_frames ^ bounce);
        u8 frame_idx = (frame_direction * (frame_arr_size - 1 - i)) + (!frame_direction * i);

        // Convert section states for current frame to led group
        LedFrameData frame_data_arr = current_clip_ptr->frame_data_arr.data[frame_idx];
        led_section_states_to_led_group(frame_data_arr.section_a, frame_data_arr.section_b, frame_data_arr.section_c, &group);
        
        // Flip direction on reverse or bounce
        u8 ease_direction = (reverse_ease ^ bounce);
        u8 duration_idx = ((ease_direction * (frame_arr_size - 1 - i)) + (!ease_direction * i));
        u32 frame_duration = get_clip_frame_duration(current_clip_ptr->duration, ease_arr[duration_idx]) * 10; 

        // Show led group for frame duration
        show_led_group(&group, frame_duration);
      }
      if (bounce_enabled && ((l + 1) < loop_count)) {
        bounce ^= 1U; 
      } else {
        bounce = 0;
      }
    }

    clip_index = (clip_index + 1) % CLIP_COUNT;
    current_clip_ptr = &clips[clip_index];
}



