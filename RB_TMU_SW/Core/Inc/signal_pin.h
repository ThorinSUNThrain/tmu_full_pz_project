/*
 * signal_pin.h
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#ifndef INC_SIGNAL_PIN_H_
#define INC_SIGNAL_PIN_H_


#include "stdbool.h"
#include "main.h"

bool SignalPin_Init(void);
void SignalPin_IRQ_Proc(void);
bool SignalPin_IsActivated(void);

#endif /* INC_SIGNAL_PIN_H_ */
