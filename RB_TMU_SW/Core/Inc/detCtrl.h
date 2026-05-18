/*
 * detCtrl.h
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#ifndef INC_DETCTRL_H_
#define INC_DETCTRL_H_

#include <stdbool.h>
typedef enum
{
  DET_ENABLE,
  DET_DELAY,
  DET_DISABLE,
  DET_DONE,
}DET_EXE_RUN_STATES_t;

bool Det_Init(void);
bool Det_Enable(void);
bool Det_Disable(void);
bool Det_IsConnected(void);
DET_EXE_RUN_STATES_t Det_ExeRun(void);
bool DETeMatchShunt_Enable(void);
bool DETeMatchShunt_Disable(void);
DET_EXE_RUN_STATES_t Det_GetState(void);
void Det_ReInitState(void);

#endif /* INC_DETCTRL_H_ */
