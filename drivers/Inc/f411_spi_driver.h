/*
 * f411_spi_driver.h
 *
 *  Created on: Sep 14, 2025
 *      Author: Rishikesh
 */

#ifndef INC_F411_SPI_DRIVER_H_
#define INC_F411_SPI_DRIVER_H_

#include "stm32f411.h"



typedef struct
{
 uint8_t SPI_DeviceMode;
 uint8_t SPI_BusConfig ; // full duplex, Half duplex
 uint8_t SPI_Sclk ;
 uint8_t SPI_DFF ; // Data frame format
 uint8_t SPI_CPOL ; // clock polarity
 uint8_t SPI_CPHA ; // clock phase
 uint8_t SPI_SSM ;  // software select mode


}SPI_Config_t;


typedef struct
{
 SPI_Regdef_t *pSPI_Base_addr;
 SPI_Config_t SPI_Conf ;
 uint8_t *pTxBuffer;  // newly added for interrupt based sending/receiving data
 uint8_t *pRxBuffer;
 uint32_t TxLen ;
 uint32_t RxLen ;
 uint8_t TxState ;
 uint8_t RxState ;
}SPI_Handle_t;


void SPI_ClkCtrl(SPI_Regdef_t *pSPIx, uint8_t En);  // En means enable
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_Regdef_t *pSPIx);

void SPI_SendData(SPI_Regdef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len);
void SPI_ReceiveData(SPI_Regdef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len);
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len);

void SPI_IRQConfig(uint8_t IRQ_num, uint8_t En);
void SPI_IRQ_Priorityconfig(uint8_t IRQ_num, uint32_t IRQ_priority);
void SPI_IRQHandling(SPI_Handle_t *pHandle);

void SPI_SSIConfig(SPI_Regdef_t *pSPIx,uint8_t En);
void SPI_SSOEConfig(SPI_Regdef_t *pSPIx,uint8_t En);
void SPI_PeripheralControl(SPI_Regdef_t *pSPIx,uint8_t En);

//uint8_t SPI_Get_flagstatus(SPI_Regdef_t *pSPIx, uint32_t flagname);
uint8_t SPI_Get_flagstatus(SPI_Regdef_t *pSPIx, uint32_t flagname);
void SPI_Clk_Control(SPI_Regdef_t *pSPI_Base_addr,uint8_t en);

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle);
void SPI_CloseReception(SPI_Handle_t *pSPIHandle);
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t AppEv);
//uint8_t SPI_GetFlagStatus(SPI_Regdef_t *pSPIx , uint32_t FlagName);

// @SPI_DeviceMode
#define SPI_MASTER_MODE  1
#define SPI_SLAVE_MODE   0


// @SPI_BusConfig
#define SPI_BUS_CONFIG_FD  1  // Full Duplex
#define SPI_BUS_CONFIG_HD  2  // Half Duplex
// #define SPI_BUS_CONFIG_STX 3  // Simplex Transmit only  (STX = Full duplex without MISO connection)
#define SPI_BUS_CONFIG_SRX 3  // Simplex Receive only

// @SPI_SCLK_SPEED
#define SPI_PCLKBY2   0   // SPI_SCLK = Peripheral clock / 2
#define SPI_PCLKBY4   1
#define SPI_PCLKBY8   2
#define SPI_PCLKBY16  3
#define SPI_PCLKBY32  4
#define SPI_PCLKBY64  5
#define SPI_PCLKBY128 6
#define SPI_PCLKBY256 7

// @SPI_DFF
#define SPI_DFF_8BITS  0     // 8 bit data frame format
#define SPI_DFF_16BITS 1

// @CPOL
#define SPI_CPOL_HIGH 1    // clock is high when devices do not communicate
#define SPI_CPOL_LOW  0

// @CPHA
#define SPI_CPHA_FIRST  0  // data transfer happens at first clock edge
#define SPI_CPHA_SECOND 1

// @SPI_SSM
#define SPI_SSM_EN 1
#define SPI_SSM_DS 0


// SPI Application States
#define SPI_READY      0
#define SPI_BUSY_IN_RX 1
#define SPI_BUSY_IN_TX 2

#define  SPI_EVENT_TX_COMPLETE 1
#define SPI_EVENT_RX_COMPLETE 2
#define SPI_EVENT_OVR_ERR 3
#define SPI_EVENT_CRC_ERR 4




#endif /* INC_F411_SPI_DRIVER_H_ */
