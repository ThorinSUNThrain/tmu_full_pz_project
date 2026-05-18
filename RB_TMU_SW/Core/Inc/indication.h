/*
 * indication.h
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#ifndef INC_INDICATION_H_
#define INC_INDICATION_H_
#include "main.h"
#include <stdbool.h>

extern TIM_HandleTypeDef htim3;

typedef struct MelodyInfoType
{
  uint32_t freq;
  uint16_t duration;
}MelodyInfoType_t;



bool Indication_Init(void);
void Indication_Led1Enable(void);
void Indication_Led1Disable(void);
void Indication_Led1Toggle(void);
void Indication_Led2Enable(void);
void Indication_Led2Disable(void);
void Indication_Led2Toggle(void);


bool Indication_Init(void);
void Indication_SoundStartUp(void);
void Indication_SoundAlarm(void);
void Indication_SoundDownFall(void);
void Indication_SoundSuperMario(void);
void Indication_SoundSuperMarioVictory(void);
void Indication_Poll(void);
void Indication_LedEnable(void);
void Indication_LedDisable(void);
void Indication_LedToggle(void);
void Indication_Ping(void);
void Indication_SoundDisable(void);
void PollLogic_FSM(void);

#endif /* INC_INDICATION_H_ */
