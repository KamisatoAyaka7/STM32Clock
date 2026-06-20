/*
 * display.h
 *
 *  Created on: 2026年6月20日
 *      Author: yybcy
 */

#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_

#include "main.h"

const GPIO_TypeDef *MIN_LOW_GPIOx[3] = {MIN_LOW_1_GPIO_Port,MIN_LOW_2_GPIO_Port,MIN_LOW_3_GPIO_Port};
const uint16_t MIN_LOW_GPIO_Pin[3] = {MIN_LOW_1_Pin,MIN_LOW_2_Pin,MIN_LOW_3_Pin};
uint8_t minLowIndex = 0;

const GPIO_TypeDef *HOUR_LOW_GPIOx[3] = {HOUR_LOW_1_GPIO_Port,HOUR_LOW_2_GPIO_Port,HOUR_LOW_3_GPIO_Port};
const uint16_t HOUR_LOW_GPIO_Pin[3] = {HOUR_LOW_1_Pin,HOUR_LOW_2_Pin,HOUR_LOW_3_Pin};
uint8_t hourLowIndex = 0;

const GPIO_TypeDef *HIGH_GPIOx[4] = {HIGH_1_GPIO_Port,HIGH_2_GPIO_Port,HIGH_3_GPIO_Port,HIGH_4_GPIO_Port};
const uint16_t HIGH_GPIO_Pin[4] = {HIGH_1_Pin,HIGH_2_Pin,HIGH_3_Pin,HIGH_4_Pin};
uint8_t highIndex = 0;

const GPIO_TypeDef *MIN_LED_GPIOx[4] = {MIN_LED_1_GPIO_Port,MIN_LED_2_GPIO_Port,MIN_LED_3_GPIO_Port,MIN_LED_4_GPIO_Port};
const uint16_t MIN_LED_GPIO_Pin[4] = {MIN_LED_1_Pin,MIN_LED_2_Pin,MIN_LED_3_Pin,MIN_LED_4_Pin};
uint8_t minLedIndex = 0;

void display_closeAll()
{
	for(uint8_t i=0;i<3;++i)
	{
		HAL_GPIO_WritePin(MIN_LOW_GPIOx[i], MIN_LOW_GPIO_Pin[i], GPIO_PIN_RESET);
		HAL_GPIO_WritePin(HOUR_LOW_GPIOx[i], HOUR_LOW_GPIO_Pin[i], GPIO_PIN_RESET);
	}
	minLowIndex = 0;
	hourLowIndex = 0;
	for(uint8_t i=0;i<4;++i)
	{
		HAL_GPIO_WritePin(HIGH_GPIOx[i], HIGH_GPIO_Pin[i], GPIO_PIN_SET);
		HAL_GPIO_WritePin(MIN_LED_GPIOx[i], MIN_LED_GPIO_Pin[i], GPIO_PIN_SET);
	}
	highIndex = 0b00001111;
	minLedIndex = 0b00001111;
}

void display_getSleepy()
{
	for(uint8_t i=0;i<3;++i)
	{
		HAL_GPIO_WritePin(MIN_LOW_GPIOx[i], MIN_LOW_GPIO_Pin[i], GPIO_PIN_RESET);
		HAL_GPIO_WritePin(HOUR_LOW_GPIOx[i], HOUR_LOW_GPIO_Pin[i], GPIO_PIN_RESET);
	}
	minLowIndex = 0;
	hourLowIndex = 0;
	for(uint8_t i=0;i<4;++i)
	{
		HAL_GPIO_WritePin(HIGH_GPIOx[i], HIGH_GPIO_Pin[i], GPIO_PIN_RESET);
		HAL_GPIO_WritePin(MIN_LED_GPIOx[i], MIN_LED_GPIO_Pin[i], GPIO_PIN_SET);
	}
	highIndex = 0;
	minLedIndex = 0b00001111;
}

void display_turnOnAllMinLed()
{
	for(uint8_t i=0;i<4;++i)
	{
		HAL_GPIO_WritePin(MIN_LED_GPIOx[i], MIN_LED_GPIO_Pin[i], GPIO_PIN_RESET);
	}
	minLedIndex = 0;
}

void display_turnOffAllMinLed()
{
	for(uint8_t i=0;i<4;++i)
	{
		HAL_GPIO_WritePin(MIN_LED_GPIOx[i], MIN_LED_GPIO_Pin[i], GPIO_PIN_SET);
	}
	minLedIndex = 0b00001111;
}

void display_closeAllHourSingle()
{
	for(uint8_t i=0;i<3;++i)
	{
		if(hourLowIndex == 1<<i)
		{
			HAL_GPIO_WritePin(HOUR_LOW_GPIOx[i], HOUR_LOW_GPIO_Pin[i], GPIO_PIN_RESET);
			//break;
		}
	}
	hourLowIndex = 0;
}

void display_closeAllMinSingle()
{
	for(uint8_t i=0;i<3;++i)
	{
		if(minLowIndex == 1<<i)
		{
			HAL_GPIO_WritePin(MIN_LOW_GPIOx[i], MIN_LOW_GPIO_Pin[i], GPIO_PIN_RESET);
			//break;
		}
	}
	minLowIndex = 0;
}

void display_closeAllHighSingle()
{
	for(uint8_t i=0;i<4;++i)
	{
		if(highIndex + (1<<i) == 0b00001111)
		{
			HAL_GPIO_WritePin(HIGH_GPIOx[i], HIGH_GPIO_Pin[i], GPIO_PIN_SET);
			//break;
		}
	}
	highIndex = 0b00001111;
}

void display_closeAllMinLedSingle()
{
	for(uint8_t i=0;i<4;++i)
	{
		if(minLedIndex + (1<<i) == 0b00001111)
		{
			HAL_GPIO_WritePin(MIN_LED_GPIOx[i], MIN_LED_GPIO_Pin[i], GPIO_PIN_SET);
			//break;
		}
	}
	minLedIndex = 0b00001111;
}

void display_showHour(uint8_t hour)
{
	if(hour>11)hour-=12;
	uint8_t low = hour%3, high = hour/3;

	display_closeAllHourSingle();
	display_closeAllHighSingle();

	HAL_GPIO_WritePin(HOUR_LOW_GPIOx[low], HOUR_LOW_GPIO_Pin[low], GPIO_PIN_SET);
	hourLowIndex = 1<<low;
	HAL_GPIO_WritePin(HIGH_GPIOx[high], HIGH_GPIO_Pin[high], GPIO_PIN_RESET);
	highIndex = 0b00001111 - (1<<high);
}

void display_showMin(uint8_t min)
{
	uint8_t extraLed = min%5;
	min/=5;
	uint8_t low = min%3, high = min/3;

	display_closeAllMinLedSingle();
	display_closeAllMinSingle();
	display_closeAllHighSingle();

	HAL_GPIO_WritePin(MIN_LOW_GPIOx[low], MIN_LOW_GPIO_Pin[low], GPIO_PIN_SET);
	minLowIndex = 1<<low;
	HAL_GPIO_WritePin(HIGH_GPIOx[high], HIGH_GPIO_Pin[high], GPIO_PIN_RESET);
	highIndex = 0b00001111 - (1<<high);
	if(extraLed)
	{
		extraLed -=1;
		HAL_GPIO_WritePin(MIN_LED_GPIOx[extraLed], MIN_LED_GPIO_Pin[extraLed], GPIO_PIN_RESET);
		minLedIndex = 0b00001111 - (1<<extraLed);
	}

}

#endif /* INC_DISPLAY_H_ */
