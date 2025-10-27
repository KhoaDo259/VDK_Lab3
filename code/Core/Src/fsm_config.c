/*
 * fsm_config.c
 *
 *  Created on: Oct 28, 2025
 *      Author: DoDo
 */

#include "fsm_config.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"

static int system_mode = MODE_NORMAL;

static int temp_duration = 0;

void fsm_system_run() {
	// Kiểm tra nút 1
	if (isButton1Pressed()) {
		system_mode++;
		if (system_mode > 4) {
			system_mode = MODE_NORMAL;
		}

		turnOffAllLEDs();

		if (system_mode == MODE_MODIFY_RED) {
			temp_duration = time_duration_red;
			setTimer2(250);
		}
		else if (system_mode == MODE_MODIFY_YELLOW) {
			temp_duration = time_duration_yellow;
			setTimer2(250);
		}
		else if (system_mode == MODE_MODIFY_GREEN) {
			temp_duration = time_duration_green;
			setTimer2(250);
		}
	}

	switch (system_mode) {
		case MODE_NORMAL:
			fsm_automatic_run();
			break;

		case MODE_MODIFY_RED:
			fsm_manual_run(MODE_MODIFY_RED, &temp_duration);
			// Xử lý Nút 3 (SET)
			if (isButton3Pressed()) {
				time_duration_red = temp_duration;
			}
			break;

		case MODE_MODIFY_YELLOW:
			fsm_manual_run(MODE_MODIFY_YELLOW, &temp_duration);
			if (isButton3Pressed()) {
				time_duration_yellow = temp_duration;
			}
			break;

		case MODE_MODIFY_GREEN:
			fsm_manual_run(MODE_MODIFY_GREEN, &temp_duration);
			if (isButton3Pressed()) {
				time_duration_green = temp_duration;
			}
			break;
	}
}

