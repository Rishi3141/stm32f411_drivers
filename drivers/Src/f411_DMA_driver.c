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
    *stream_CR_addr |= (DMA_configs->channel_select << 25) ;    // Channel select 
    *stream_CR_addr |= (DMA_configs->transfer_dir << 6)    ;    // Transfer Direction
    *stream_CR_addr |= (DMA_configs->priority_level << 16) ;    // priority level
    *stream_CR_addr |= (DMA_configs->circ_mode_enable << 8) ;   // 1 to enable circular mode 
    *stream_CR_addr |= (DMA_configs->double_buf_mode << 18) ;   // 0 : no buffer switching after transfer finishes   , 1  : switch buffer at the end of transfer
    *stream_CR_addr |= (DMA_configs->current_target << 19) ;    // while EN bit in DMA_SxCR is set,this is field is read only :  0 : memory region 0 active , 1 : memory region 1 active




    *stream_CR_addr |= (DMA_configs->peri_data_size << 11) ;   //  possible values : BYTE,HALF_WORD or WORD 
    *stream_CR_addr |= (DMA_configs->peri_incr_offset_size << 15) ;  // 0 : offset calculated based on PSIZE, 1 : fixed to 4 (32-bit alignment).
    *stream_CR_addr |= (DMA_configs->peri_incr_mode << 9) ;     // 1 to increment peripheral address, 0 otherwise

    *stream_CR_addr |= (DMA_configs->mem_data_size << 13) ;   //  possible values : BYTE,HALF_WORD or WORD 
    *stream_CR_addr |= (DMA_configs->mem_incr_mode << 10) ;  // 1 to increment peripheral address, 0 otherwise


   
}


void DMA_stream_enable(f411_DMA_t* DMA_configs)
{
   uint8_t stream_num = DMA_configs->stream_number ;
   uint32_t* stream0_addr = (uint32_t*)DMA_configs->peripheral_addr + 4 ;

   uint32_t* stream_addr = stream0_addr + (stream_num*6) ; // points to configuration register of particular stream

   *stream_addr |= 1 ; 

}


void DMA_stream_disable(f411_DMA_t* DMA_configs)
{
   uint8_t stream_num = DMA_configs->stream_number ;
   uint32_t* stream0_addr = (uint32_t*)DMA_configs->peripheral_addr + 4 ;

   uint32_t* stream_addr = stream0_addr + (stream_num*6) ; // points to configuration register of particular stream

   *stream_addr &= ~(1 << 0) ; 


}



DMA_STREAM_STATUS DMA_stream_status(f411_DMA_t* DMA_configs)
{
  uint8_t stream_num = DMA_configs->stream_number ;
  uint32_t* stream0_addr = (uint32_t*)DMA_configs->peripheral_addr + 0x4 ;

  uint32_t* stream_addr = stream0_addr + (stream_num*6) ; // points to configuration register of particular stream

  return (*stream_addr & 1) ;

}



void set_peri_addr(f411_DMA_t* DMA,uint32_t* peri_addr)
{
  uint32_t* peri_addr_reg =   (uint32_t*)((uint8_t*)DMA->peripheral_addr + 0x18U + 0x18U*DMA->stream_number) ;
  *peri_addr_reg = *peri_addr ;

}


void set_mem_addr(f411_DMA_t* DMA,uint32_t* mem0_addr, uint32_t* mem1_addr)
{
  uint32_t* mem0_peri_addr =  (uint32_t*)((uint8_t*)DMA->peripheral_addr + 0x1CU + 0x18U*DMA->stream_number) ;
  uint32_t* mem1_peri_addr =  (uint32_t*)((uint8_t*)DMA->peripheral_addr + 0x20U + 0x18U*DMA->stream_number) ;

  *mem0_peri_addr = *mem0_addr ;
  *mem1_peri_addr = *mem1_addr ; 

}


void set_NDTR(f411_DMA_t* DMA,uint32_t data_number) 
{
  uint32_t* peri_ndtr_addr =   (uint32_t*)((uint8_t*)DMA->peripheral_addr + 0x14U + 0x18U*DMA->stream_number) ;
  *peri_ndtr_addr = data_number ;

}
