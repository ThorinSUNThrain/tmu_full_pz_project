/*
 * app_states.c
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#include "app_states.h"
#include "mmc_5983ma_platform.h"
#include "mmc_5983ma_reg.h"
#include "lis2dw12_platform.h"
#include "lis2dw12_reg.h"
#include "switch_mode.h"
#include "indication.h"
#include "pwr_gen.h"
#include "detCtrl.h"
#include "adc.h"
#include "signal_pin.h"
#include "CFG_FILE.h"
#include "pwr_gen.h"

extern mag_helper_t mag_hlp;
MMC5983_CALIBRATION_t mmc5983_calibration = {0};
PWR_CHARGER_t pwrChargerState = PWR_CHARGER_INIT;

static AppState_t appState = APP_STATE_INIT;

AppState_t AppState_GetState(void)
{
  return appState;
}

void AppState_SetState(AppState_t state)
{
  appState = state;
}


APP_STATE_EXITS_t AppState_CapacitorVoltage(void)
{
  APP_STATE_EXITS_t ret_status = APP_STATE_DONE;
  uint16_t cap_v = 0;
  switch(pwrChargerState)
  {
    case PWR_CHARGER_INIT:
      DETeMatchShunt_Disable();
      PwrGen_Enable();
      pwrChargerState = PWR_CHARGER_BOOST;
      break;
    case PWR_CHARGER_BOOST:
      cap_v = ADC_GetCapacitorVoltage();
      if(cap_v > CAP_VOLTAGE_H_LIMIT_eMATCH)
      {
        pwrChargerState =  PWR_CHARGER_STOP;
        PwrGen_Disable();
      }
      break;
    case PWR_CHARGER_STOP:
      cap_v = ADC_GetCapacitorVoltage();
      if(cap_v < CAP_VOLTAGE_L_LIMIT_eMATCH)
      {
        pwrChargerState = PWR_CHARGER_BOOST;
        PwrGen_Enable();
      }
      break;
    case PWR_CHARGER_CHECK:
      break;
  }
  return ret_status;
}

APP_STATE_EXITS_t AppState_Init(void)
{
  APP_STATE_EXITS_t state_ret = APP_STATE_DO;
  if(lis2dw12_platform_init() != true)
  {
      state_ret = APP_STATE_ERROR;
      Error_Handler();
  }
  if(mmc5983_hal_init() != true)
  {
      state_ret = APP_STATE_ERROR;
      Error_Handler();
  }
  //0. Init SHUNT
  DETeMatchShunt_Enable();

  //2. Init
  if(Det_Init() == false)
  {
    state_ret = APP_STATE_ERROR;
    Error_Handler();
  }
  //3. Init indication
  if(Indication_Init() == false)
  {
    state_ret = APP_STATE_ERROR;
    Error_Handler();
  }
  //4. Init ADC
  if(ADC_Init() == false)
  {
    state_ret = APP_STATE_ERROR;
    Error_Handler();
  }
  //6. Init PWR gen
  if(PwrGen_Init() == false)
  {
    state_ret = APP_STATE_ERROR;
    Error_Handler();
  }
  RTC_Init();
  state_ret = APP_STATE_DONE;
  return state_ret;

}

APP_STATE_EXITS_t AppState_WaitPinActivation(void)
{
  APP_STATE_EXITS_t ret_status = APP_STATE_DO;
  if(SignalPin_IsActivated())
  {
    lis2dw12_platform_activity_init(1, 1, 1);
    ret_status = APP_STATE_DONE;  
  }
  return ret_status;
}

APP_STATE_EXITS_t AppState_DelayedCockingDet(void)
{
  APP_STATE_EXITS_t ret_status = APP_STATE_DO;
  if(lis2dw12_platform_is_activity())
  {
      InternalEvents_ResetDelayCounter();
  }

  if(InternalEvents_GetDelayCounter() > 60U)
  {
    ret_status = APP_STATE_DONE;
    if(SwitchMode_GetWorkMode() == MAG)
    {
      mmc_5983_ma_calibration(&mmc5983_calibration);
    }
    else  if(SwitchMode_GetWorkMode() == ACC)
    {
          lis2dw12_platform_activity_init(1, 1, 2);
    }
  }

  return ret_status;

}
APP_STATE_EXITS_t AppState_WaitingActivation(void)
{
  APP_STATE_EXITS_t ret_status = APP_STATE_DO;
  if(SwitchMode_GetWorkMode() == MAG)
  {
    mmc_5983_ma_procesing();
    uint64_t th_mag = 5*(mmc5983_calibration.d3data_max + mmc5983_calibration.d3data_ss);
    if(mag_hlp.abs.m3d > th_mag)
    {
       HAL_Delay(50);
       mmc_5983_ma_procesing();
       th_mag = 5*(mmc5983_calibration.d3data_max + mmc5983_calibration.d3data_ss);
       if(mag_hlp.abs.m3d > th_mag)
       {
	   ret_status = APP_STATE_DONE;
       }
    }
  }
  else  if(SwitchMode_GetWorkMode() == ACC)
  {
      if(lis2dw12_platform_is_activity())
      {
	  ret_status = APP_STATE_DONE;
      }
  }
  return ret_status;
}
APP_STATE_EXITS_t AppState_DetActivation(void)
{
  APP_STATE_EXITS_t ret_status = APP_STATE_DO;
  if(Det_ExeRun() == DET_DONE)
  {
    ADC_UpdateData();
    uint16_t cap_v = ADC_GetCapacitorVoltage();
    if(cap_v > (PwrGen_GetMaxLimit() - 150U))
    {
      Det_ReInitState();
    }
  }
}
