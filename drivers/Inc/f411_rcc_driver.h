/*
 * f411_rcc_driver.h
 *
 *  Created on: Dec 21, 2025
 *      Author: Rishikesh
 */

#ifndef INC_F411_RCC_DRIVER_H_
#define INC_F411_RCC_DRIVER_H_

#include"stm32f411.h"

uint32_t RCC_GetPLLOutputclock(void);
uint32_t RCC_GetPCLK1Value(void);
uint32_t RCC_GetPCLK2Value(void);



#endif /* INC_F411_RCC_DRIVER_H_ */
