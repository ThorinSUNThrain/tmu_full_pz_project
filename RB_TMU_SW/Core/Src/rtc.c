/*
 * rtc.c
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#include "rtc.h"
#include "CFG_FILE.H"

extern RTC_HandleTypeDef hrtc;
#define RTC_TIME_START_HOUR 0U
#define RTC_TIME_START_MIN  0U
#define RTC_TIME_START_SEC  0U

#define RTC_DATE_START_YEAR   25U
#define RTC_DATE_START_MONTH  RTC_MONTH_JANUARY
#define RTC_DATE_START_DATE   1U
#define RTC_DATE_START_DAY    RTC_WEEKDAY_MONDAY
static uint8_t alarm_time_out = TIME_OUT_RTC_ALARM;

void InternalEvents_RTC_SetTimerAlarm(uint8_t sec_time)
{
  alarm_time_out = sec_time;
}

uint8_t InternalEvents_RTC_GetTimerStepAlarm(void)
{
  return alarm_time_out;
}

bool RTC_Init(void)
{
  RTC_SetDate(RTC_DATE_START_YEAR, RTC_DATE_START_MONTH, RTC_DATE_START_DATE, RTC_DATE_START_DAY);
  RTC_SetTime(RTC_TIME_START_HOUR, RTC_TIME_START_MIN, RTC_TIME_START_SEC);
  return true;
}

bool RTC_SetTime(uint8_t hr, uint8_t min, uint8_t sec)
{
  RTC_TimeTypeDef sTime = {0};
  sTime.Hours = hr;
  sTime.Minutes = min;
  sTime.Seconds = sec;
  sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  sTime.StoreOperation = RTC_STOREOPERATION_RESET;
  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  return true;
}

bool RTC_SetDate(uint8_t year, uint8_t month, uint8_t date, uint8_t day)
{
  RTC_DateTypeDef sDate = {0};
  sDate.WeekDay = day;
  sDate.Month = month;
  sDate.Date = date;
  sDate.Year = year;
  if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  return true;
}

bool RTC_GetTimeDate(RTC_DateTypeDef* gDate, RTC_TimeTypeDef* gTime)
{
  /* Get the RTC current Time */
  HAL_RTC_GetTime(&hrtc, gTime, RTC_FORMAT_BIN);
  /* Get the RTC current Date */
  HAL_RTC_GetDate(&hrtc, gDate, RTC_FORMAT_BIN);
  return true;
}

bool RTC_SetAlarm(void)
{
  RTC_AlarmTypeDef sAlarm = {0};
  sAlarm.AlarmTime.SubSeconds = 0;
  sAlarm.AlarmTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  sAlarm.AlarmTime.StoreOperation = RTC_STOREOPERATION_RESET;
  sAlarm.AlarmMask = RTC_ALARMMASK_ALL;
  sAlarm.AlarmSubSecondMask = RTC_ALARMSUBSECONDMASK_ALL;
  sAlarm.AlarmDateWeekDaySel = RTC_ALARMDATEWEEKDAYSEL_DATE;
  sAlarm.Alarm = RTC_ALARM_A;
  if (HAL_RTC_SetAlarm_IT(&hrtc, &sAlarm, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  return true;
}
