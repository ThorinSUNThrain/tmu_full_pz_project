/*
 * lis2dw12_platform.h
 *
 *  Created on: Nov 10, 2025
 *      Author: Yaroslav
 */

#ifndef INC_LIS2DW12_PLATFORM_H_
#define INC_LIS2DW12_PLATFORM_H_
#include <stdbool.h>
bool lis2dw12_platform_init(void);
bool lis2dw12_platform_activity_init(uint8_t _wkup_dur_, uint8_t _sleep_dur_, uint8_t _wkup_threshold_);
bool lis2dw12_platform_is_activity(void);
#endif /* INC_LIS2DW12_PLATFORM_H_ */
