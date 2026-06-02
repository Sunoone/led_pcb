#include <stdio.h>
#include <stdint.h>
#include "../macro_ease.h"

#define u8 uint8_t 
#define u16 uint16_t 
#define u32 unsigned long

typedef enum __attribute__((packed)) {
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
  EASE_COUNT,
} EaseType;

const char* const EASE_NAMES[] = {
  "EASE_LINEAR",
  "EASE_SMOOTH_IN",
  "EASE_SMOOTH_OUT",
  "EASE_SMOOTH_IN_OUT",
  "EASE_QUAD_IN",
  "EASE_QUAD_OUT",
  "EASE_QUAD_IN_OUT",
  "EASE_CUBIC_IN",
  "EASE_CUBIC_OUT",
  "EASE_CUBIC_IN_OUT",
  "EASE_QUARTIC_IN",
  "EASE_QUARTIC_OUT",
  "EASE_QUARTIC_IN_OUT",
  "EASE_SINE_IN",
  "EASE_SINE_OUT",
  "EASE_SINE_IN_OUT",
};

void ease_array(EaseType ease, u8 size, u8 arr[8]) {
    uint8_t prev_val = 0;
    uint8_t current_val = 0;

    for (uint8_t i = 0; i < size; ++i) {
        uint8_t step = i + 1;
        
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
            default: return;
        }
        
        arr[i] = current_val - prev_val;
        prev_val = current_val;
    }  
}


u8 in_out_quad[8] = {
	EASE_IN_OUT_QUAD_U8(1, 8) - EASE_IN_OUT_QUAD_U8(0, 8) ,
	EASE_IN_OUT_QUAD_U8(2, 8) - EASE_IN_OUT_QUAD_U8(1, 8) ,
	EASE_IN_OUT_QUAD_U8(3, 8) - EASE_IN_OUT_QUAD_U8(2, 8) ,
	EASE_IN_OUT_QUAD_U8(4, 8) - EASE_IN_OUT_QUAD_U8(3, 8) ,
	EASE_IN_OUT_QUAD_U8(5, 8) - EASE_IN_OUT_QUAD_U8(4, 8) ,
	EASE_IN_OUT_QUAD_U8(6, 8) - EASE_IN_OUT_QUAD_U8(5, 8) ,
	EASE_IN_OUT_QUAD_U8(7, 8) - EASE_IN_OUT_QUAD_U8(6, 8) ,
	EASE_IN_OUT_QUAD_U8(8, 8) - EASE_IN_OUT_QUAD_U8(7, 8) ,
};

u8 in_quad[8] = {
	EASE_IN_QUAD_U8(1, 8) - EASE_IN_QUAD_U8(0, 8) ,
	EASE_IN_QUAD_U8(2, 8) - EASE_IN_QUAD_U8(1, 8) ,
	EASE_IN_QUAD_U8(3, 8) - EASE_IN_QUAD_U8(2, 8) ,
	EASE_IN_QUAD_U8(4, 8) - EASE_IN_QUAD_U8(3, 8) ,
	EASE_IN_QUAD_U8(5, 8) - EASE_IN_QUAD_U8(4, 8) ,
	EASE_IN_QUAD_U8(6, 8) - EASE_IN_QUAD_U8(5, 8) ,
	EASE_IN_QUAD_U8(7, 8) - EASE_IN_QUAD_U8(6, 8) ,
	EASE_IN_QUAD_U8(8, 8) - EASE_IN_QUAD_U8(7, 8) ,
};

u8 out_quad[8] = {
	EASE_OUT_QUAD_U8(1, 8) - EASE_OUT_QUAD_U8(0, 8) ,
	EASE_OUT_QUAD_U8(2, 8) - EASE_OUT_QUAD_U8(1, 8) ,
	EASE_OUT_QUAD_U8(3, 8) - EASE_OUT_QUAD_U8(2, 8) ,
	EASE_OUT_QUAD_U8(4, 8) - EASE_OUT_QUAD_U8(3, 8) ,
	EASE_OUT_QUAD_U8(5, 8) - EASE_OUT_QUAD_U8(4, 8) ,
	EASE_OUT_QUAD_U8(6, 8) - EASE_OUT_QUAD_U8(5, 8) ,
	EASE_OUT_QUAD_U8(7, 8) - EASE_OUT_QUAD_U8(6, 8) ,
	EASE_OUT_QUAD_U8(8, 8) - EASE_OUT_QUAD_U8(7, 8) ,
};

u8 in_out_smooth[8] = {
	EASE_IN_OUT_SMOOTHSTEP_U8(1, 8) - EASE_IN_OUT_SMOOTHSTEP_U8(0, 8) ,
	EASE_IN_OUT_SMOOTHSTEP_U8(2, 8) - EASE_IN_OUT_SMOOTHSTEP_U8(1, 8) ,
	EASE_IN_OUT_SMOOTHSTEP_U8(3, 8) - EASE_IN_OUT_SMOOTHSTEP_U8(2, 8) ,
	EASE_IN_OUT_SMOOTHSTEP_U8(4, 8) - EASE_IN_OUT_SMOOTHSTEP_U8(3, 8) ,
	EASE_IN_OUT_SMOOTHSTEP_U8(5, 8) - EASE_IN_OUT_SMOOTHSTEP_U8(4, 8) ,
	EASE_IN_OUT_SMOOTHSTEP_U8(6, 8) - EASE_IN_OUT_SMOOTHSTEP_U8(5, 8) ,
	EASE_IN_OUT_SMOOTHSTEP_U8(7, 8) - EASE_IN_OUT_SMOOTHSTEP_U8(6, 8) ,
	EASE_IN_OUT_SMOOTHSTEP_U8(8, 8) - EASE_IN_OUT_SMOOTHSTEP_U8(7, 8) ,
};

u8 in_smooth[8] = {
	EASE_IN_SMOOTHSTEP_U8(1, 8) - EASE_IN_SMOOTHSTEP_U8(0, 8) ,
	EASE_IN_SMOOTHSTEP_U8(2, 8) - EASE_IN_SMOOTHSTEP_U8(1, 8) ,
	EASE_IN_SMOOTHSTEP_U8(3, 8) - EASE_IN_SMOOTHSTEP_U8(2, 8) ,
	EASE_IN_SMOOTHSTEP_U8(4, 8) - EASE_IN_SMOOTHSTEP_U8(3, 8) ,
	EASE_IN_SMOOTHSTEP_U8(5, 8) - EASE_IN_SMOOTHSTEP_U8(4, 8) ,
	EASE_IN_SMOOTHSTEP_U8(6, 8) - EASE_IN_SMOOTHSTEP_U8(5, 8) ,
	EASE_IN_SMOOTHSTEP_U8(7, 8) - EASE_IN_SMOOTHSTEP_U8(5, 8) ,
	EASE_IN_SMOOTHSTEP_U8(8, 8) - EASE_IN_SMOOTHSTEP_U8(7, 8) ,
};
u8 out_smooth[8] = {
	EASE_OUT_SMOOTHSTEP_U8(1, 8) - EASE_OUT_SMOOTHSTEP_U8(0, 8) ,
	EASE_OUT_SMOOTHSTEP_U8(2, 8) - EASE_OUT_SMOOTHSTEP_U8(1, 8) ,
	EASE_OUT_SMOOTHSTEP_U8(3, 8) - EASE_OUT_SMOOTHSTEP_U8(2, 8) ,
	EASE_OUT_SMOOTHSTEP_U8(4, 8) - EASE_OUT_SMOOTHSTEP_U8(3, 8) ,
	EASE_OUT_SMOOTHSTEP_U8(5, 8) - EASE_OUT_SMOOTHSTEP_U8(4, 8) ,
	EASE_OUT_SMOOTHSTEP_U8(6, 8) - EASE_OUT_SMOOTHSTEP_U8(5, 8) ,
	EASE_OUT_SMOOTHSTEP_U8(7, 8) - EASE_OUT_SMOOTHSTEP_U8(5, 8) ,
	EASE_OUT_SMOOTHSTEP_U8(8, 8) - EASE_OUT_SMOOTHSTEP_U8(7, 8) ,
};

void print_macro_arr(u8 *arr, u8 print_values) {
	uint16_t tot_value = 0;
	for (int i = 0; i < 8; ++i){
		tot_value += arr[i];
		if (print_values)
			printf("%d, ", arr[i]);

	}
	printf(" - Tot Value: %d\n", tot_value);
}

void print_runtime_arr(u8 *arr, u8 print_values) {
	u16 tot_value = 0;
	for (u8 i = 0; i < 8; ++i){
		tot_value += arr[i];
		if (print_values)
			printf("%d, ", arr[i]);

	}
	printf(" - Tot Value: %d\n", tot_value);
}

int main(int argc, char **argv) {
	u8 print_values = 1;
	print_macro_arr(in_out_quad, print_values);	
	print_macro_arr(in_quad, print_values);	
	print_macro_arr(out_quad, print_values);	
	print_macro_arr(in_out_smooth, print_values);	
	print_macro_arr(in_smooth, print_values);	
	print_macro_arr(out_smooth, print_values);	

	printf("\n");

	u8 arr[8] = { 0 };
	for(u8 i = 0; i < EASE_COUNT; ++i) {
		ease_array((EaseType)i, 8, arr);
		printf("%s: ", EASE_NAMES[i]);
		print_runtime_arr(arr, print_values);
	}

	return 0;
}
