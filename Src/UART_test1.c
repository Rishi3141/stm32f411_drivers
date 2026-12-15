/*
 * UART_test1.c
 *
 *  Created on: Dec 25, 2025
 *      Author: Rishikesh
 */


#include<stdio.h>
#include<string.h>
#include "stm32f411.h"

char msg[1024] = "done!! \n\r";

USART_Handle_t usart2_handle;

void USART2_Init(void)
{
	usart2_handle.pUSART_baseaddr = USART2;
	usart2_handle.USART_Config.USART_Baud = USART_STD_BAUD_115200;
	usart2_handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
	usart2_handle.USART_Config.USART_Mode = USART_MODE_ONLY_TX;
	usart2_handle.USART_Config.USART_StopBits = USART_STOPBITS_1;
	usart2_handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;
	usart2_handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
	USART_Init(&usart2_handle);
}

void USART2_GPIOInit(void)
{
	GPIO_Handle_t usart_gpios;

	usart_gpios.pGPIO_Base_Addr = GPIOA;
	usart_gpios.pinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	usart_gpios.pinConfig.GPIO_PinOPType = GPIO_OP_PP;
	usart_gpios.pinConfig.GPIO_PinPuPdControl = GPIO_PU;
	usart_gpios.pinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	usart_gpios.pinConfig.GPIO_PinAltFunMode = 7;

	//USART2 TX
	usart_gpios.pinConfig.GPIO_PinNumber  = GPIO_PIN_2;
	GPIO_Init(&usart_gpios);

	//USART2 RX
	usart_gpios.pinConfig.GPIO_PinNumber = GPIO_PIN_3;
	GPIO_Init(&usart_gpios);


}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn,GpioLed;

	//this is btn gpio configuration
	GPIOBtn.pGPIO_Base_Addr = GPIOA;
	GPIOBtn.pinConfig.GPIO_PinNumber = GPIO_PIN_0;
	GPIOBtn.pinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIOBtn.pinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.pinConfig.GPIO_PinPuPdControl = GPIO_FLOAT;

	GPIO_Init(&GPIOBtn);

	//this is led gpio configuration
	GpioLed.pGPIO_Base_Addr = GPIOD;
	GpioLed.pinConfig.GPIO_PinNumber = GPIO_PIN_12;
	GpioLed.pinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.pinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.pinConfig.GPIO_PinOPType = GPIO_OP_OD;
	GpioLed.pinConfig.GPIO_PinPuPdControl = GPIO_FLOAT;

	GPIO_ClkCtrl(GPIOD,ENABLE);

	GPIO_Init(&GpioLed);

}

void delay(void)
{
	for(uint32_t i = 0 ; i < 500000/2 ; i ++);
}


int main(void)
{
  uint8_t dummy_var ;
	GPIO_ButtonInit();

	USART2_GPIOInit();
	USART_IRQInterruptConfig(IRQ_NO_USART2,ENABLE);

    USART2_Init();

    USART_PeripheralControl(USART2,ENABLE);

    while(1)
    {
		//wait till button is pressed
		while( ! GPIO_ReadPin(GPIOA,GPIO_PIN_0) );

		//to avoid button de-bouncing related issues 200ms of delay
		delay();

	//	USART_SendData(&usart2_handle,(uint8_t*)msg,strlen(msg));
	//	dummy_var = USART_SendDataIT(&usart2_handle,(uint8_t*)msg,strlen(msg));
		while(USART_SendDataIT(&usart2_handle,(uint8_t*)msg,strlen(msg)) == USART_STATE_BUSYTX)
		{

		}


    }

	return 0;
}

void USART2_IRQHandler(void)
{
	USART_IRQHandling(&usart2_handle);
}



void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,uint8_t AppEv)
{

}
