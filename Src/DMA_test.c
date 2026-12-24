#include "f411_DMA_driver.h"
#include <stdint.h>

f411_DMA_t* set_dma1(void)
{
    f411_DMA_t DMA1_peri ;
    DMA1_peri.peripheral_addr = DMA1 ;
    DMA1_peri.stream_number = STREAM0 ;  // stream which i want to configure

    DMA1_peri.channel_select = CH0 ;     // only one channel at a time
    DMA1_peri.transfer_dir = P_TO_M ;
    DMA1_peri.priority_level = HIGH ;

    DMA1_peri.peri_incr_mode    = 1        ;
    DMA1_peri.peri_data_size    = WORD     ;
    DMA1_peri.peri_burst_config = SINGLE   ; // decides how many beats per burst,  possible values from : @burst_transfer_configuration   
    DMA1_peri.peri_incr_offset_size ;
   
    DMA1_peri.memory_burst_config ; // possible values from : @burst_transfer_configuration


   
    if( DMA_configure(DMA1_peri) == DMA_SUCCESS )
        return &DMA1_peri ;
    
    else
        return NULL ;

}


int main()
{
    f411_DMA_t* DMA ;
    DMA = set_dma1() ;  // configures dma1

    DMA_stream_enable(DMA) ;





    return 0;
}