/*
 * 7_segment.c
 *
 *  Created on: Oct 28, 2025
 *      Author: DoDo
 */

#include "7_segment.h"
#include "global.h"

const uint8_t segmentCode[10] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F  // 9
};

static void display7SEG(int num) {
    uint8_t code = segmentCode[num % 10];

    HAL_GPIO_WritePin(a_GPIO_Port, a_Pin, !(code >> 0) & 0x01);
    HAL_GPIO_WritePin(b_GPIO_Port, b_Pin, !(code >> 1) & 0x01);
    HAL_GPIO_WritePin(c_GPIO_Port, c_Pin, !(code >> 2) & 0x01);
    HAL_GPIO_WritePin(d_GPIO_Port, d_Pin, !(code >> 3) & 0x01);
    HAL_GPIO_WritePin(e_GPIO_Port, e_Pin, !(code >> 4) & 0x01);
    HAL_GPIO_WritePin(f_GPIO_Port, f_Pin, !(code >> 5) & 0x01);
    HAL_GPIO_WritePin(g_GPIO_Port, g_Pin, !(code >> 6) & 0x01);
}

// Mảng các chân EN
static GPIO_TypeDef* EN_PORT[4] = {en0_GPIO_Port, en1_GPIO_Port, en2_GPIO_Port, en3_GPIO_Port};
static uint16_t EN_PIN[4] = {en0_Pin, en1_Pin, en2_Pin, en3_Pin};

static int scan_index = 0;

void scan7SEG() {
	for(int i = 0; i < 4; i++) {
		HAL_GPIO_WritePin(EN_PORT[i], EN_PIN[i], GPIO_PIN_SET);
	}

	display7SEG(seven_seg_buffer[scan_index]);
	HAL_GPIO_WritePin(EN_PORT[scan_index], EN_PIN[scan_index], GPIO_PIN_RESET);
	scan_index = (scan_index + 1) % 4;
}



















