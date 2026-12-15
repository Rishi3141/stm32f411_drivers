/*
 * f411_USART_driver.h
 *
 *  Created on: Dec 18, 2025
 *      Author: Rishikesh
 */

#ifndef INC_F411_USART_DRIVER_H_
#define INC_F411_USART_DRIVER_H_

#include "stm32f411.h"
// user application using this driver will fill config structure and driver function will fill Handle function
typedef struct
{
  uint8_t USART_Mode; // tx, rx or txrx
  uint32_t USART_Baud;
  uint8_t USART_StopBits ;
  uint8_t USART_WordLength;
  uint8_t USART_ParityControl;
  uint8_t USART_HWFlowControl;


}USART_Config_t;



typedef struct
{
	USART_Regdef_t *pUSART_baseaddr ;
	USART_Config_t USART_Config;
	uint8_t USART_state ;
	uint32_t tx_len ;
	uint32_t rx_len ;
	uint8_t *tx_buffer ;
	uint8_t *rx_buffer;
}USART_Handle_t;


#define USART_STATE_FREE 0
#define USART_STATE_BUSYTX 1
#define USART_STATE_BUSYRX 2

/*
 *@USART_Mode
 *Possible options for USART_Mode
 */
#define USART_MODE_ONLY_TX 0
#define USART_MODE_ONLY_RX 1
#define USART_MODE_TXRX  2

/*
 *@USART_Baud
 *Possible options for USART_Baud
 */
#define USART_STD_BAUD_1200					1200
#define USART_STD_BAUD_2400					400
#define USART_STD_BAUD_9600					9600
#define USART_STD_BAUD_19200 				19200
#define USART_STD_BAUD_38400 				38400
#define USART_STD_BAUD_57600 				57600
#define USART_STD_BAUD_115200 				115200
#define USART_STD_BAUD_230400 				230400
#define USART_STD_BAUD_460800 				460800
#define USART_STD_BAUD_921600 				921600
#define USART_STD_BAUD_2M 					2000000
#define SUART_STD_BAUD_3M 					3000000


/*
 *@USART_ParityControl
 *Possible options for USART_ParityControl
 */
#define USART_PARITY_EN_ODD   2
#define USART_PARITY_EN_EVEN  1
#define USART_PARITY_DISABLE   0

/*
 *@USART_WordLength
 *Possible options for USART_WordLength
 */
#define USART_WORDLEN_8BITS  0
#define USART_WORDLEN_9BITS  1

/*
 *@USART_NoOfStopBits
 *Possible options for USART_NoOfStopBits
 */
#define USART_STOPBITS_1     0
#define USART_STOPBITS_0_5   1
#define USART_STOPBITS_2     2
#define USART_STOPBITS_1_5   3

/*
 *@USART_HWFlowControl
 *Possible options for USART_HWFlowControl
 */
#define USART_HW_FLOW_CTRL_NONE    	0
#define USART_HW_FLOW_CTRL_CTS    	1
#define USART_HW_FLOW_CTRL_RTS    	2
#define USART_HW_FLOW_CTRL_CTS_RTS	3



// Application callback events
#define USART_EVENT_TX_CMPLT 0
#define USART_EVENT_RX_CMPLT 1
#define USART_EVENT_CTS      2
#define USART_EVENT_IDLE     3
#define USART_EVENT_ORE      4
#define USART_ERREVENT_FE    5
#define USART_ERREVENT_NE    6
#define USART_ERREVENT_ORE   7

void USART_PeriClockControl(USART_Regdef_t *pUSARTx, uint8_t En);  // enables USART clock in RCC
void USART_PeripheralControl(USART_Regdef_t *pUSARTx, uint8_t En); // enables USART in CR1

// to be implemented :
uint8_t USART_GetFlagstatus(USART_Regdef_t *pUSARTx,uint8_t flagname);
void USART_ClearFlag(USART_Regdef_t *pUSARTx,uint8_t flagname);

void USART_IRQInterruptConfig(uint8_t IRQnum,uint8_t En);
void USART_IRQPriorityConfig(uint8_t IRQnum,uint8_t IRQpriority);
void USART_IRQHandling(USART_Handle_t *pHandle);

void USART_Init(USART_Handle_t *pUSARTHandle);
void USART_DeInit(USART_Regdef_t *pUSARTx);

void USART_SendData(USART_Handle_t  *pUSARTx,uint8_t *pTxBuffer, uint32_t Len);
void USART_ReceiveData(USART_Handle_t *pUSARTx, uint8_t *pRxBuffer, uint32_t Len);
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len);
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);

void USART_SetBaudRate(USART_Regdef_t *pUSARTx, uint32_t BaudRate);

uint32_t RCC_GetPCLK1Value(void) ;
uint32_t RCC_GetPLLOutputclock(void);
uint32_t RCC_GetPCLK2Value(void);

void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,uint8_t AppEv);



#endif /* INC_F411_USART_DRIVER_H_ */
