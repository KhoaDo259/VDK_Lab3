/*
 * fsm_manual.c
 *
 *  Created on: Oct 28, 2025
 *      Author: DoDo
 */

#include "fsm_manual.h"

void fsm_manual_run(int mode, int* temp_value) {
	// Xử lý Nút 2
	if (isButton2Pressed()) {
		(*temp_value)++;
		if (*temp_value > 99) {
			*temp_value = 1;
		}
	}

	// Xử lý nháy LED
	if (timer2_flag == 1) {
		if (mode == MODE_MODIFY_RED) {
			toggleAllRedLEDs();
		} else if (mode == MODE_MODIFY_YELLOW) {
			toggleAllYellowLEDs();
		} else if (mode == MODE_MODIFY_GREEN) {
			toggleAllGreenLEDs();
		}
		setTimer2(250);
	}

	// Hiển thị 7-seg
	if (mode == MODE_MODIFY_RED) {
		seven_seg_buffer[0] = 0;
		seven_seg_buffer[1] = 2; // "02"
		seven_seg_buffer[2] = (*temp_value) / 10;
		seven_seg_buffer[3] = (*temp_value) % 10;
	} else if (mode == MODE_MODIFY_YELLOW) {
		seven_seg_buffer[0] = 0;
		seven_seg_buffer[1] = 3; // "03"
		seven_seg_buffer[2] = (*temp_value) / 10;
		seven_seg_buffer[3] = (*temp_value) % 10;
	} else if (mode == MODE_MODIFY_GREEN) {
		seven_seg_buffer[0] = 0;
		seven_seg_buffer[1] = 4; // "04"
		seven_seg_buffer[2] = (*temp_value) / 10;
		seven_seg_buffer[3] = (*temp_value) % 10;
	}
}
