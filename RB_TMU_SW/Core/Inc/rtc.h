/*
 * rtc.h
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#ifndef INC_RTC_H_
#define INC_RTC_H_

#include <stdbool.h>
#include "main.h"
#define INTERNAL_EVENTS_TIMEOUT_STEP 1U

#define INTERNAL_EVENTS_TIMEOUT_STEP_LONG 10U

extern RTC_HandleTypeDef hrtc;
bool RTC_Init(void);
bool RTC_SetTime(uint8_t hr, uint8_t min, uint8_t sec);
bool RTC_SetDate(uint8_t year, uint8_t month, uint8_t date, uint8_t day);
bool RTC_GetTimeDate(RTC_DateTypeDef* gDate, RTC_TimeTypeDef* gTime);
bool RTC_SetAlarm(void);

void RTC_SetTimerAlarm(uint8_t sec_time);
uint8_t RTC_GetTimerStepAlarm(void);
#endif /* INC_RTC_H_ */
