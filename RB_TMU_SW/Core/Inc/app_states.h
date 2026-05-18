/*
 * app_states.h
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#ifndef INC_APP_STATES_H_
#define INC_APP_STATES_H_


typedef enum APP_STATE_EXITS
{
  APP_STATE_ENTRY,
  APP_STATE_DO,
  APP_STATE_DONE,
  APP_STATE_ERROR
}APP_STATE_EXITS_t;


typedef enum PWR_CHARGER
{
  PWR_CHARGER_INIT,
  PWR_CHARGER_BOOST,
  PWR_CHARGER_STOP,
  PWR_CHARGER_CHECK
}PWR_CHARGER_t;

typedef enum AppState
{
  APP_STATE_INIT = 0,
  APP_STATE_WAIT_PIN_ACTIVATION,
  APP_STATE_DROPPING,
  APP_STATE_DELAYED_COCKING_DET,
  APP_STATE_WAITING_ACTIVATION,
  APP_STATE_DET_ACTIVATION
}AppState_t;

AppState_t AppState_GetState(void);
void AppState_SetState(AppState_t state);

APP_STATE_EXITS_t AppState_Init(void);
APP_STATE_EXITS_t AppState_WaitPinActivation(void);
APP_STATE_EXITS_t AppState_Dropping(void);
APP_STATE_EXITS_t AppState_DelayedCockingDet(void);
APP_STATE_EXITS_t AppState_WaitingActivation(void);
APP_STATE_EXITS_t AppState_DetActivation(void);

#endif /* INC_APP_STATES_H_ */
