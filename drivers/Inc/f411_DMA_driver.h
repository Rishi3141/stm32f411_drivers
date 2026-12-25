/*
 * f411_DMA_driver.h
 *
 *  Created on: Dec 15, 2026
 *      Author: Rishikesh
 */

#ifndef INC_F411_DMA_DRIVER_H_
#define INC_F411_DMA_DRIVER_H_

#include "stm32f411.h"

enum DMA_CONF_STATUS
{
    DMA_SUCCESS,
    DMA_CONFIG_FAILURE

};

enum DMA_STREAM_STATUS
{
    STREAM_ENABLED,
    STREAM_DISABLED
};

enum DMA_STREAM
{
    STREAM0,
    STREAM1,
    STREAM2,
    STREAM3,
    STREAM4,
    STREAM5,
    STREAM6,
    STREAM7

};




// ##### DMA_SxCR register related macros (configuration Macros) ######

// Rishikesh NOTE : while writting some fields in DMA_SxCR make sure the EN bit is 0, 
// these fields are write protected when EN = 1


// @Data_transfer_direction
#define P_TO_M 0
#define M_TO_P 1
#define M_TO_M 2 

// @Peripheral_Data_size 
#define BYTE      0
#define HALF_WORD 1
#define WORD      2

// @Priority_level
#define LOW       0
#define MEDIUM    1 
#define HIGH      2
#define VERY_HIGH 3


// @burst_transfer_configuration
#define SINGLE 0    // single transfer
#define INCR4  1    // incremental burst of 4 beats
#define INCR8  2    // .. 8 beats
#define INCR16 3    // .. 16 beats
// NOTE : beats does not mean bytes, 1 beat could be 1 byte, half-word or word depending upon the fields MSIZE and PSIZE


// @channel_select 
#define CH0 0
#define CH1 1
#define CH2 2
#define CH3 3
#define CH4 4
#define CH5 5
#define CH6 6
#define CH7 7


// @stream_number 
#define STREAM0 0
#define STREAM1 1
#define STREAM2 2
#define STREAM3 3
#define STREAM4 4
#define STREAM5 5
#define STREAM6 6
#define STREAM7 7




typedef struct 
{

    DMA_RegDef_t* peripheral_addr ;  // receives the address of the DMA peripheral (DMA1 or DMA2)
    uint8_t stream_number    ;  // possible values : 0 to 7  
   
    uint8_t transfer_dir     ;  // possible values : P_TO_M, M_TO_P and M_TO_M
    uint8_t circ_mode_enable ;  // 1 to enable circular mode, memory region 0 is default in circular mode 
    uint8_t peri_incr_mode    ;  // 1 to increment peripheral address, 0 otherwise
    uint8_t mem_incr_mode    ;  // 1 to increment memory address, 0 otherwise
    uint8_t peri_data_size   ;  // possible values : BYTE,HALF_WORD or WORD from @Peripheral_Data_size
    uint8_t mem_data_size    ;  // possible values : BYTE,HALF_WORD or WORD from @Peripheral_Data_siz
    uint8_t peri_incr_offset_size ; // 0 : offset calculated based on PSIZE, 1 : fixed to 4 (32-bit alignment).
    uint8_t priority_level   ;  // possible values : LOW,MEDIUM,HIGH,VERY_HIGH
    uint8_t double_buf_mode  ;   // 0 : no buffer switching after transfer finishes   , 1  : switch buffer at the end of transfer
    uint8_t current_target   ;   // while EN bit in DMA_SxCR is set,this is field is read only :  0 : memory region 0 active , 1 : memory region 1 active  
                                // with EN = 0 , write to it decides the first memory region where the transaction begins
    uint8_t peri_burst_config   ; // decides how many beats per burst,  possible values from : @burst_transfer_configuration   
    uint8_t memory_burst_config ; // possible values from : @burst_transfer_configuration
    uint8_t channel_select      ; // possible values from : @channel_select


}f411_DMA_t;







#endif /* INC_F411_DMA_DRIVER_H_ */
