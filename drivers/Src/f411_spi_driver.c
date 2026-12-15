/*
 * f411_spi_driver.c
 *
 *  Created on: Sep 14, 2025
 *      Author: Rishikesh
 */

#include "f411_spi_driver.h"

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle);


void SPI_ClkCtrl(SPI_Regdef_t *pSPIx, uint8_t En)  // En means enable
{
	 if (En == ENABLE)
	   {
		  if(pSPIx == SPI1)
		  {
			  SPI1_CLK_EN();
		  }
		  else if(pSPIx == SPI2)
		  {
			  SPI2_CLK_EN();
		  }
		  else // (pSPIx == SPI3)
		  {
			  SPI3_CLK_EN();
		  }


	   }

	   else
	   {
		   if(pSPIx == SPI1)
		   		  {
		   			  SPI1_CLK_DS();
		   		  }
		   		  else if(pSPIx == SPI2)
		   		  {
		   			  SPI2_CLK_DS();
		   		  }
		   		  else // (pSPIx == SPI3)
		   		  {
		   			  SPI3_CLK_DS();
		   		  }



	   }


}

void SPI_Clk_Control(SPI_Regdef_t *pSPI_Base_addr,uint8_t en)
{
	if(en == ENABLE)
	{
		if(pSPI_Base_addr == SPI1)
		{
			SPI1_CLK_EN() ;
		}
		else if(pSPI_Base_addr == SPI2)
		{
			SPI2_CLK_EN() ;
		}
		else  // SPI3
		{
			SPI3_CLK_EN() ;
		}
	}

	else
	{
		if(pSPI_Base_addr == SPI1)
		{
			SPI1_CLK_DS() ;
		}
		else if(pSPI_Base_addr == SPI2)
		{
			SPI2_CLK_DS() ;
		}
		else  // SPI3
		{
			SPI3_CLK_DS() ;
		}

	}
}

void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	uint32_t tempreg = 0;  // temporary variable which will be assigned to CR1

	SPI_Clk_Control(pSPIHandle->pSPI_Base_addr, ENABLE);  // enable clock for SPI peripheral in RCC
	tempreg |= pSPIHandle->SPI_Conf.SPI_DeviceMode << SPI_CR1_MSTR ;
	if(pSPIHandle->SPI_Conf.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
        tempreg &= ~(1 << SPI_CR1_BIDIMODE);  // clear BIDIMODE bit from CR1 (full duplex mode)
	}

	else if (pSPIHandle->SPI_Conf.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
      tempreg |= (1 << SPI_CR1_BIDIMODE); // Half duplex mode
	}

	else if (pSPIHandle->SPI_Conf.SPI_BusConfig ==  SPI_BUS_CONFIG_SRX)
	{
      tempreg &= ~(1 << SPI_CR1_BIDIMODE); // full duplex
      tempreg |= (1 << SPI_CR1_RXONLY);  // RXONLY bit is set

	}

	tempreg |= pSPIHandle->SPI_Conf.SPI_Sclk << SPI_CR1_BR  ;
	tempreg |= pSPIHandle->SPI_Conf.SPI_DFF << SPI_CR1_DFF ;
	tempreg |= pSPIHandle->SPI_Conf.SPI_CPOL << SPI_CR1_CPOL ;
	tempreg |= pSPIHandle->SPI_Conf.SPI_CPHA << SPI_CR1_CPHA ;
	tempreg |= pSPIHandle->SPI_Conf.SPI_SSM << SPI_CR1_SSM ;
	pSPIHandle->pSPI_Base_addr->CR1 = tempreg;  // not assigning value to CR1.



}
void SPI_DeInit(SPI_Regdef_t *pSPIx)
{
   if(pSPIx == SPI1)
   {
	   SPI1_CLK_DS() ;
   }
   else if(pSPIx == SPI2)
   {
	   SPI2_CLK_DS();
   }
   else if(pSPIx == SPI3)
    {
	   SPI3_CLK_DS();
    }



}


uint8_t SPI_Get_flagstatus(SPI_Regdef_t *pSPIx, uint32_t flagname) // checks status of various flags in SPI status register
{
	if(((pSPIx->SR) & (1 << flagname)))
	{
		return 1 ;
	}
	else
		return 0 ;

}

/*
uint8_t SPI_GetFlagStatus(SPI_Regdef_t *pSPIx , uint32_t FlagName)
{
	if(pSPIx->SR & FlagName)
	{
		return 1;
	}
	return 0;
}
*/

void SPI_SendData(SPI_Regdef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len) // Blocking function call (while loop)
{
	while(Len > 0)
	{

//		while(SPI_Get_flagstatus(pSPIx, SPI_SR_TXE ) == 0)  // when TX buffer is empty (TXE = 1), leave this loop
//		{

//		}

		while(SPI_Get_flagstatus(pSPIx,SPI_SR_TXE)  == 0 );

		GPIO_WritePin(GPIOD ,13,1);
		if(pSPIx->CR1 & (1 << SPI_DFF_16BITS))  // when data frame format is 16 bits
		{
			pSPIx->DR  = *((uint16_t*)pTxBuffer ); // load data register with 1 word
			Len -= 2 ;
			(uint16_t*)pTxBuffer++;
		}

		else
		{
			pSPIx->DR  = *pTxBuffer ;
			Len-- ;
			pTxBuffer++;
		}

	}

}

uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len) // non blocking function call (interrupt based, no while loop)
{
	uint8_t state = pSPIHandle->TxState ;
	if(state != SPI_BUSY_IN_TX)
	{
		pSPIHandle->pTxBuffer = pTxBuffer ; // save the tx buffer address in SPI_Handle structure element
		pSPIHandle->TxLen = Len ;

		pSPIHandle->TxState = SPI_BUSY_IN_TX ;
		pSPIHandle->pSPI_Base_addr->CR2 |= (1 << SPI_CR2_TXEIE);
	}

	return state ;
}



void SPI_PeripheralControl(SPI_Regdef_t *pSPIx,uint8_t En)
{
	if(En == ENABLE)
	{
	  pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	}

	else
	{
	 pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
	}

}

void SPI_SSIConfig(SPI_Regdef_t *pSPIx,uint8_t En)
{
	if(En == ENABLE)
	{
	  pSPIx->CR1 |= (1 << SPI_CR1_SSI);
	}

	else
	{
	 pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
	}

}

void SPI_SSOEConfig(SPI_Regdef_t *pSPIx,uint8_t En)
{
	if(En == ENABLE)
	{
	  pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
	}

	else
	{
	 pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
	}

}



void SPI_ReceiveData(SPI_Regdef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len)
{
	while(Len > 0)
		{

			while(SPI_Get_flagstatus(pSPIx, SPI_SR_RXNE ) == 0) ; // when RX buffer is empty (RXNE = 1), leave this loop

			if(pSPIx->CR1 & (1 << SPI_DFF_16BITS))  // when data frame format is 16 bits
			{
				*((uint16_t*)pRxBuffer) = pSPIx->DR; // load Rx Buffer with 1 word from Data register
				Len -= 2 ;
				(uint16_t*)pRxBuffer++;
			}

			else
			{
			   *pRxBuffer = pSPIx->DR  ;
				Len-- ;
				pRxBuffer++;
			}

		}

}


uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len) // non blocking function call (interrupt based, no while loop)
{
	uint8_t state = pSPIHandle->RxState ;
	if(state != SPI_BUSY_IN_RX)
	{
		pSPIHandle->pRxBuffer = pRxBuffer ; // save the tx buffer address in SPI_Handle structure element
		pSPIHandle->RxLen = Len ;

		pSPIHandle->RxState = SPI_BUSY_IN_RX ;
		pSPIHandle->pSPI_Base_addr->CR2 |= (1 << SPI_CR2_RXNEIE);
	}

	return state ;


}



void SPI_IRQConfig(uint8_t IRQ_num, uint8_t En)
{

	if(En == ENABLE)
	{
		if(IRQ_num < 32)
		{
           *NVIC_ISER0 |= (1 << IRQ_num);
		}
		else if (IRQ_num > 31 && IRQ_num < 64)
		{
			*NVIC_ISER1 |= (1 << (IRQ_num%32));
		}
		else if( IRQ_num > 63 && IRQ_num < 96)
		{
			*NVIC_ISER2 |= (1 << (IRQ_num%64));
		}

	}

	else
	{

		if(IRQ_num < 32)
			{
	           *NVIC_ICER0 |= (1 << IRQ_num);
			}
			else if (IRQ_num > 31 && IRQ_num < 64)
			{
				*NVIC_ICER1 |= (1 << (IRQ_num%32));
			}
			else if( IRQ_num > 63 && IRQ_num < 96)
			{
				*NVIC_ICER2 |= (1 << (IRQ_num%64));
			}


	}

}
void SPI_IRQ_Priorityconfig(uint8_t IRQ_num, uint32_t IRQ_priority)
{

	  uint8_t ipr_reg_num = IRQ_num/4 ; // gives register number from irq number
	  uint8_t pos         = IRQ_num%4 ; // gives byte position (0 to 3)
	  *(INT_PRI_ADDR + ipr_reg_num) |= (IRQ_priority << (8*pos + (8 - NUM_PRI_BITS)) );
}

void SPI_IRQHandling(SPI_Handle_t *pHandle)
{
  uint8_t temp1, temp2 ;

  temp1 = pHandle->pSPI_Base_addr->SR  & (1 << SPI_SR_TXE); // check if TX buffer is empty
  temp2 = pHandle->pSPI_Base_addr->CR2 & (1 << SPI_CR2_TXEIE); // check if TX buffer empty interrupt is enabled

  if(temp1 && temp2)
  {
	  spi_txe_interrupt_handle(pHandle);
  }


  temp1 = pHandle->pSPI_Base_addr->SR  & (1 << SPI_SR_RXNE); // check if RX buffer is not empty
  temp2 = pHandle->pSPI_Base_addr->CR2 & (1 << SPI_CR2_RXNEIE); // check if corresponding interrupt is enabled

  if(temp1 && temp2)
  {
	  spi_rxne_interrupt_handle(pHandle);
  }

  temp1 = pHandle->pSPI_Base_addr->SR & (1 << SPI_SR_OVR);
  temp2 = pHandle->pSPI_Base_addr->CR2 & (1 << SPI_CR2_ERRIE);

  if(temp1 && temp2)
  {
	  spi_ovr_err_interrupt_handle(pHandle);
  }


}


static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle)
{

  if( (pSPIHandle->pSPI_Base_addr->CR1 & (1 << SPI_CR1_DFF)) )  // is DFF = 16 bits
  {
	  pSPIHandle->pSPI_Base_addr->DR = *((uint16_t *)pSPIHandle->pTxBuffer) ;
	  pSPIHandle->TxLen-- ;
	  pSPIHandle->TxLen-- ;
     (uint16_t*)pSPIHandle->pTxBuffer++ ;
  }
  else
  {
	  pSPIHandle->pSPI_Base_addr->DR = *pSPIHandle->pTxBuffer;
	  pSPIHandle->TxLen-- ;
	  pSPIHandle->pTxBuffer++ ;
  }

  if(! pSPIHandle->TxLen)
  {
	  SPI_CloseTransmission(pSPIHandle) ;
	  SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_TX_COMPLETE);

  }

}
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	 if( (pSPIHandle->pSPI_Base_addr->CR1 & (1 << SPI_CR1_DFF)) )  // is DFF = 16 bits
	  {
		  *((uint16_t *)pSPIHandle->pRxBuffer) = pSPIHandle->pSPI_Base_addr->DR  ;
		  pSPIHandle->RxLen -= 2 ;
	     pSPIHandle->pRxBuffer-- ;
	     pSPIHandle->pRxBuffer-- ;
	  }
	  else
	  {
		  *pSPIHandle->pRxBuffer =  pSPIHandle->pSPI_Base_addr->DR ;
		  pSPIHandle->RxLen-- ;
		  pSPIHandle->pRxBuffer++ ;
	  }

	  if(! pSPIHandle->RxLen)  // When length = 0
	  {
		  SPI_CloseReception(pSPIHandle);
		  SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_COMPLETE);

	  }

}
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
  uint8_t temp ;
   if(pSPIHandle->TxState != SPI_BUSY_IN_TX)
   {
	   temp = pSPIHandle->pSPI_Base_addr->DR ;   // clear OVR flag
	   temp = pSPIHandle->pSPI_Base_addr->SR ;
	   (void)temp;
   }

   SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_OVR_ERR);
}

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPI_Base_addr->CR2 &= ~(1 << SPI_CR2_TXEIE);
    pSPIHandle->pTxBuffer = NULL ; // ?
    pSPIHandle->TxLen = 0 ;
    pSPIHandle->TxState = SPI_READY ;
}
void SPI_CloseReception(SPI_Handle_t *pSPIHandle)
{
	  pSPIHandle->pSPI_Base_addr->CR2 &= ~(1 << SPI_CR2_RXNEIE); // Disable "Rx Buffer not empty" interrupt
	  pSPIHandle->pRxBuffer = NULL ; // ?
	  pSPIHandle->RxLen = 0 ;
	  pSPIHandle->RxState = SPI_READY ;
}


__attribute__((weak)) void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t AppEv)
{
	// weak implementation. The user application may override this function


}






