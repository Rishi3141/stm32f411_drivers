/*
 * 01driver_proj.c
 *
 *  Created on: Aug 31, 2025
 *      Author: Rishikesh
 */


//#include <stdint.h>
#include "stm32f411.h"
//#include "f411_gpio_driver.h"



void delay(void)
{
    for(uint32_t i = 0 ; i < (500000/2) ; i++)
    {

    }
}

int main(void)
{
	GPIO_Handle_t Gpioled;
	GPIO_Handle_t button ;
	button.pGPIO_Base_Addr = GPIOA ;
	button.pinConfig.GPIO_PinMode = GPIO_MODE_IT_RS ;
	button.pinConfig.GPIO_PinNumber = GPIO_PIN_0 ;
	button.pinConfig.GPIO_PinPuPdControl = GPIO_FLOAT ;
	GPIO_ClkCtrl(GPIOA,ENABLE);
	GPIO_Init(&button);

	GPIO_IRQ_Priorityconfig(IRQ_NO_EXTI0,NVIC_PRI15);
	GPIO_IRQConfig(IRQ_NO_EXTI0,ENABLE);  // to enable PA0 GPIO interrupt


	Gpioled.pGPIO_Base_Addr = GPIOD ;
	Gpioled.pinConfig.GPIO_PinNumber = GPIO_PIN_12 ;
	Gpioled.pinConfig.GPIO_PinMode = GPIO_MODE_OUT ;
	Gpioled.pinConfig.GPIO_PinOPType = GPIO_OP_PP ;
	Gpioled.pinConfig.GPIO_PinPuPdControl = GPIO_FLOAT ;
	GPIO_ClkCtrl(GPIOD,ENABLE);
	GPIO_Init(&Gpioled);
    /* Loop forever */
	for(;;)
		{
     //    if(GPIO_ReadPin(GPIOA,GPIO_PIN_0))
     //    {
	//	GPIO_Togglepin(GPIOD,GPIO_PIN_12)    ;
	//	delay();
     //    }
		}


}

void EXTI0_IRQHandler(void)
{
	delay();
	GPIO_IRQHandling(GPIO_PIN_0 );
	GPIO_Togglepin(GPIOD,GPIO_PIN_12) ;
}




