/*
 * f411_DMA_driver.c
 *
 *  Created on: Dec 15, 2026
 *      Author: Rishikesh
 */


#include "f411_DMA_driver.h"



DMA_CONF_STATUS DMA_configure(f411_DMA_t* DMA_configs)
{
    // ONLY CONFIGURE DMA HERE, do not set EN = 1

    uint32_t* stream_CR_addr = (( (uint32_t*) DMA_configs->peripheral_addr) + 4) + (DMA_configs->stream_number*6) ;

    *stream_CR_addr = 0 ;  // reset everything
    *stream_CR_addr |= (DMA_configs->channel_select << 25) ;     // Channel select 
    *stream_CR_addr |= (DMA_configs->transfer_dir << 6)    ;   // Transfer Direction
    *stream_CR_addr |= (DMA_configs->priority_level << 16) ;   // priority level

}


void DMA_stream_enable(f411_DMA_t* DMA_configs)
{
   uint8_t stream_num = DMA_configs->stream_number ;
   uint32_t* stream0_addr = (uint32_t*)DMA_configs->peripheral_addr + 4 ;

   uint32_t* stream_addr = stream0_addr + (stream_num*6) ; // points to configuration register of particular stream

   *stream_addr |= 1 ; 


}


DMA_STREAM_STATUS DMA1_stream_status(f411_DMA_t* DMA_configs)
{
  uint8_t stream_num = DMA_configs->stream_number ;
  uint32_t* stream0_addr = (uint32_t*)DMA_configs->peripheral_addr + 4 ;

  uint32_t* stream_addr = stream0_addr + (stream_num*6) ; // points to configuration register of particular stream

  return (*stream_addr & 1 ) ;

}