/*
 * app.c
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */
#include "main.h"
#include "app.h"
#include "app_states.h"
#include <stdbool.h>

static bool pwr_charger_enabled = false;

APP_STATE_EXITS_t App_RunFSM(void)
{
  APP_STATE_EXITS_t ret_status = APP_STATE_DO;
  if(pwr_charger_enabled)
  {
    ADC_UpdateData();
    AppState_CapacitorVoltage();
  }
  AppState_t appState = AppState_GetState();
  switch(appState)
  {
    case APP_STATE_INIT:
      if(AppState_Init() == APP_STATE_DONE)
      {
        AppState_SetState(APP_STATE_WAIT_PIN_ACTIVATION);
        Indication_SoundStartUp();
      }
      break;
    case APP_STATE_WAIT_PIN_ACTIVATION:
      if(AppState_WaitPinActivation() == APP_STATE_DONE)
      {
        AppState_SetState(APP_STATE_DELAYED_COCKING_DET);
        pwr_charger_enabled = true;
      }
      break;
    case APP_STATE_DELAYED_COCKING_DET:
      if(AppState_DelayedCockingDet() == APP_STATE_DONE)
      {
	AppState_SetState(APP_STATE_WAITING_ACTIVATION);
	Indication_SoundDownFall();
      }
      break;
    case APP_STATE_WAITING_ACTIVATION:
      if(AppState_WaitingActivation() == APP_STATE_DONE)
      {
	AppState_SetState(APP_STATE_DET_ACTIVATION);
      }
      break;
    case APP_STATE_DET_ACTIVATION:
      AppState_DetActivation();
      break;
  }

  return ret_status;
}
