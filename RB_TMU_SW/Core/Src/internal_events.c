/*
 * internal_events.c
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */
#include "internal_events.h"
#include "indication.h"
#include <stdbool.h>
#include "main.h"
#include "app.h"
#include "app_states.h"


uint32_t timer_counter_delay = 0;

uint32_t InternalEvents_GetDelayCounter(void)
{
  return timer_counter_delay;
}

void InternalEvents_ResetDelayCounter(void)
{
  timer_counter_delay = 0;
}


void InternalEvents_UpdatetDelayCounter(void)
{
  timer_counter_delay++;
}

//// Periodic interruption that allows you to check the battery voltage level
void HAL_RTC_AlarmAEventCallback(RTC_HandleTypeDef *hrtc)
{

  AppState_t appState = AppState_GetState();
  if(appState ==  APP_STATE_DELAYED_COCKING_DET)
  {
    Indication_Led1Toggle();
    Indication_Led2Disable();
    InternalEvents_UpdatetDelayCounter();
  }

  if(appState ==  APP_STATE_WAITING_ACTIVATION)
  {
    Indication_Led1Disable();
    Indication_Led2Toggle();
  }

  if(appState ==  APP_STATE_DET_ACTIVATION)
  {
    Indication_Led2Toggle();
    Indication_Led1Toggle();
  }

}
