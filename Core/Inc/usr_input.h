/*
 * usr_input.h
 *
 *  Created on: 2026年6月20日
 *      Author: yybcy
 */

#ifndef INC_USR_INPUT_H_
#define INC_USR_INPUT_H_

#include "main.h"

void switchUsrInputMode()
{
	switch(usrInputMode)
	{
	case 0:
		usrInputMode +=1;
		displayTypeSelect = 1;
		break;
	case 1:
		usrInputMode +=1;
		break;
	case 2:
		usrInputMode +=1;
		displayTypeSelect = 4;
		break;
	case 3:
		usrInputMode +=1;
		RV3028Mode = 1;
		displayTypeSelect = 5;
		break;
	case 4:
		usrInputMode +=1;
		displayTypeSelect = 6;
		break;
	case 5:
		usrInputMode = 0;
		displayTypeSelect = 1;
		RV3028Mode = 2;
		break;
	}
}

void usrSwitchDisplayType()
{
	if(displayTypeSelect == 3)
	{
		displayTypeSelect = 1;
		return;
	}
	displayTypeSelect +=1;
}

uint8_t qiutAlarm()
{
	if(alarmMode)
	{
		alarmMode = 0;
		displayTypeSelect = 1;
		RV3028Mode = 3;
		return 1;
	}
	return 0;
}

void setTimePlus()
{
	if(m_min == 59 && m_hour == 11)
	{
		m_min = 0;
		m_hour = 0;
	}
	else if(m_min == 59)
	{
		m_min = 0;
		m_hour +=1;
	}
	else m_min +=1;
}

void setTimeMinus()
{
	if(m_min ==0 && m_hour == 0)
	{
		m_min = 59;
		m_hour = 11;
	}
	else if(m_min == 0)
	{
		m_min = 59;
		m_hour -=1;
	}
	else m_min -=1;
}

void setWday()
{
	if(m_wday == 6)m_wday = 0;
	else m_wday +=1;
}

void setAlarmHourMin()
{
	if(alarm_min == 59 && alarm_hour == 11)
	{
		alarm_min = 0;
		alarm_hour = 0;
	}
	else if(m_min == 59)
	{
		alarm_min = 0;
		alarm_hour +=1;
	}
	else alarm_min +=1;
}

void setAlarmWday()
{
	if(alarm_wday == 7)alarm_wday = 0;
	else alarm_wday +=1;
}

#endif /* INC_USR_INPUT_H_ */
