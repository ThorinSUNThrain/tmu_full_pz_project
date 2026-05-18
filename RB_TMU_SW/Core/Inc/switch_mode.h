/*
 * switch_mode.h
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#ifndef INC_SWITCH_MODE_H_
#define INC_SWITCH_MODE_H_

#include <stdbool.h>
typedef enum TYPE_WORK_MODE
{
  ACC,
  MAG
}TYPE_WORK_MODE_t;

void  SwitchMode_SetWorkModeACC(void);
void  SwitchMode_SetWorkModeMAG(void);
TYPE_WORK_MODE_t  SwitchMode_GetWorkMode(void);
bool  SwitchMode_GET(void);


#endif /* INC_SWITCH_MODE_H_ */
