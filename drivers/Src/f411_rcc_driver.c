/*
 * f411_rcc_driver.c
 *
 *  Created on: Dec 21, 2025
 *      Author: Rishikesh
 */
#include "f411_rcc_driver.h"

uint16_t AHB_PreScaler[8] = {2,4,8,16,64,128,256,512};
uint8_t APB1_PreScaler[4] = {2,4,8,16};


uint32_t RCC_GetPLLOutputclock(void)
{
	uint32_t result = 0;

	// not implemented yet
	return result ;
}


uint32_t RCC_GetPCLK1Value(void)  // function to get APB1 clock frequency
{
  uint32_t pclk1 , Systemclk ;
  uint8_t clksrc,temp,ahbp,apb1 ;  // to hold bit position 2 and 3 from RCC_CFGR


  clksrc = ((RCC->CLCFGR >> 2) & 0x3)   ;
  if(clksrc == 0)  // internal clock
  {
	  Systemclk = 16000000;
  }
  else if(clksrc == 1) // external clock (8Mhz on discovery board)
  {
	  Systemclk = 8000000;
  }
  else if(clksrc == 2) // external clock (8Mhz on discovery board)
   {
 	  Systemclk = RCC_GetPLLOutputclock();
   }


  temp = (RCC->CLCFGR >> 4) & 0xF ;
  if(temp < 8)
  {
	  ahbp = 1 ;
  }
  else
  {
	  ahbp = AHB_PreScaler[temp-8];


  }


  temp = (RCC->CLCFGR >> 10) & 0x7 ;
  if(temp < 4)
  {
	  apb1 = 1 ;
  }
  else
  {
	  apb1 = APB1_PreScaler[temp-4];


  }

  pclk1 = (Systemclk/ahbp)/apb1 ;

  return pclk1 ;


}

uint32_t RCC_GetPCLK2Value(void) // for APB2 clock frequency
{

	uint32_t pclk1 , Systemclk ;
	  uint8_t clksrc,temp,ahbp,apb2 ;  // to hold bit position 2 and 3 from RCC_CFGR


	  clksrc = ((RCC->CLCFGR >> 2) & 0x3)   ;
	  if(clksrc == 0)  // internal clock
	  {
		  Systemclk = 16000000;
	  }
	  else if(clksrc == 1) // external clock (8Mhz on discovery board)
	  {
		  Systemclk = 8000000;
	  }
	  else if(clksrc == 2) // external clock (8Mhz on discovery board)
	   {
	 	  Systemclk = RCC_GetPLLOutputclock();
	   }


	  temp = (RCC->CLCFGR >> 4) & 0xF ;
	  if(temp < 8)
	  {
		  ahbp = 1 ;
	  }
	  else
	  {
		  ahbp = AHB_PreScaler[temp-8];


	  }


	  temp = (RCC->CLCFGR >> 13) & 0x7 ;
	  if(temp < 4)
	  {
		  apb2 = 1 ;
	  }
	  else
	  {
		  apb2 = APB1_PreScaler[temp-4];


	  }

	  pclk1 = (Systemclk/ahbp)/apb2 ;

	  return pclk1 ;

}
