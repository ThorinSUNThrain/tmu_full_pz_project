/*
 * internal_events.h
 *
 *  Created on: Nov 11, 2025
 *      Author: Yaroslav
 */

#ifndef INC_INTERNAL_EVENTS_H_
#define INC_INTERNAL_EVENTS_H_

#include <stdint.h>
uint32_t InternalEvents_GetDelayCounter(void);
void InternalEvents_ResetDelayCounter(void);
void InternalEvents_UpdatetDelayCounter(void);



#endif /* INC_INTERNAL_EVENTS_H_ */
