/*
 * f411_DMA_driver.h
 *
 *  Created on: Dec 15, 2026
 *      Author: Rishikesh
 */

#ifndef INC_F411_DMA_DRIVER_H_
#define INC_F411_DMA_DRIVER_H_

#include "stm32f411.h"

// ##### DMA_SxCR register related macros (configuration Macros) ######

// Rishikesh NOTE : while writting some fields in DMA_SxCR make sure the EN bit is 0, 
// these fields are write protected when EN = 1


// Data transfer direction
#define P_to_M 0
#define M_to_P 1
#define M_to_M 2 

// Peripheral Data size 
#define byte      0
#define half_word 1
#define word      2




typedef struct 
{

    DMA_RegDef_t* peripheral ;  // receives the address of the DMA peripheral (DMA1 or DMA2)
    uint8_t transfer_dir     ;  // 
    uint8_t circ_mode_enable ;  // 1 to enable circular mode 
    uint8_t per_incr_mode    ;  // 1 to increment peripheral address, 0 otherwise
    uint8_t mem_incr_mode    ;  // 1 to increment memory address, 0 otherwise
    uint8_t peri_data_size   ;



}f411_DMA_t;







#endif /* INC_F411_DMA_DRIVER_H_ */
