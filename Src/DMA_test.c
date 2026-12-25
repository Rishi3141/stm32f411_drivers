#include "f411_DMA_driver.h"
#include <stdint.h>

#define ADC_PERI_ADDR  ((uint32_t*)0x40012000)


int arr[2][100] ;


f411_DMA_t* set_dma2(void)
{
    f411_DMA_t DMA_peri ;
    DMA_peri.peripheral_addr = DMA2 ;
    DMA_peri.stream_number = STREAM0 ;  // stream which i want to configure
    DMA_peri.channel_select = CH0 ;     // only one channel at a time
    // DMA2 channel 0 maps to ADC (page 171 of reference manual)
    DMA_peri.double_buf_mode = 0 ;
    DMA_peri.current_target  = 0 ; // start with region 0 in the beggining

    DMA_peri.transfer_dir = P_TO_M ;  // ADC to array
    DMA_peri.priority_level = HIGH ;

    DMA_peri.peri_incr_mode    = 0        ; // 1 to increment memory address, 0 otherwise
    DMA_peri.peri_data_size    = WORD     ;
    DMA_peri.peri_burst_config = SINGLE   ; // decides how many beats per burst,  possible values from : @burst_transfer_configuration   
    DMA_peri.peri_incr_offset_size = 0    ;  // 0 : calculate based on peri_data_size
   
    DMA_peri.memory_burst_config = SINGLE ; // possible values from : @burst_transfer_configuration
    DMA_peri.mem_data_size = WORD         ;
    DMA_peri.mem_incr_mode    = 1         ;  // 1 to increment memory address, 0 otherwise

    if((DMA_stream_status(&DMA_peri) == STREAM_ENABLED) )
        DMA_stream_disable(&DMA_peri) ;

    
    if( (DMA_stream_status(&DMA_peri) == STREAM_DISABLED)    &&  (DMA_configure(DMA_peri) == DMA_SUCCESS) )
        return &DMA_peri ;  // if stream is already enabled, do not configure it

    
    else
        return NULL ;

}




void set_mem_peri_addr(f411_DMA_t* DMA,uint32_t data_number)
{   // note : data_number depends on peri_data_size, with WORD selected
    // this number represents the number of WORDS (32bit) to tranfer
    // in circular mode, default memory region is mem0


    uint32_t* peri_addr = ADC_PERI_ADDR ;

    set_peri_addr(DMA,peri_addr);
    set_mem_addr(DMA,arr[0],arr[1]) ;
    set_NDTR(DMA,data_number) ;


}




int main()
{
    #define NUM_DATA 100U

    // page number 185 for stream configuration procedure
    f411_DMA_t* DMA ;
    DMA = set_dma2() ;  // configures dma2 by calling DMA_configure within
    set_mem_peri_addr(DMA,NUM_DATA);
    
    // Remaining item :
    // configure the fifo usage in FCR 
    //  Hardware FIFO limit: 16 bytes for STM32 DMA
    // FTH bits must be selected based on : @Peripheral_Data_size and @burst_transfer_configuration
    // if (for source) bytes_per_beat*num_of_beats > FIFO limit, this triggers FIFO error


    DMA_stream_enable(DMA) ; // this is the last step to start DMA

    return 0;
}