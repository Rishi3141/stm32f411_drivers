/*
 * spi_test.c
 *
 *  Created on: Sep 27, 2025
 *      Author: Rishikesh
 */

#include <string.h>

#include "f411_spi_driver.h"
#include "f411_gpio_driver.h"

void control_button_init(void) ;
void delay(void);

void delay(void) // for debouncing
	{
		for(uint32_t i = 0 ; i < (500000/2) ; i++)
		{

		}
	}

void control_button_init(void)
{
	GPIO_Handle_t GP_A ;
	GP_A.pGPIO_Base_Addr = GPIOA ;
	GP_A.pinConfig.GPIO_PinNumber = 0 ;
	GP_A.pinConfig.GPIO_PinMode = GPIO_MODE_IN ;
	GP_A.pinConfig.GPIO_PinPuPdControl =  GPIO_FLOAT ;
	GP_A.pinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST ;
	//GPIO_ClkCtrl(GPIOA,ENABLE);   // enable gpio A in RCC
	GPIO_Init(&GP_A);
}

void control_led_init(void)
{
	GPIO_Handle_t GP_D ;
	GP_D.pGPIO_Base_Addr = GPIOD ;
	GP_D.pinConfig.GPIO_PinNumber = 12 ;
	GP_D.pinConfig.GPIO_PinMode = GPIO_MODE_OUT ;
	GP_D.pinConfig.GPIO_PinOPType =  GPIO_OP_PP ;
	GPIO_ClkCtrl(GPIOD,ENABLE);   // enable gpio A in RCC
	GPIO_Init(&GP_D);
	GP_D.pinConfig.GPIO_PinNumber = 13 ;
	GPIO_Init(&GP_D);
}



void SPI2_GPIO_Init(void)
{
	GPIO_Handle_t SPIPins;
	SPIPins.pGPIO_Base_Addr = GPIOB ;
	SPIPins.pinConfig.GPIO_PinMode =  GPIO_MODE_ALTFN ;
	SPIPins.pinConfig.GPIO_PinAltFunMode = 5 ;
	SPIPins.pinConfig.GPIO_PinOPType = GPIO_OP_PP ;  // SPI uses push-pull
	SPIPins.pinConfig.GPIO_PinPuPdControl = GPIO_FLOAT ;
	SPIPins.pinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST ;

	SPIPins.pinConfig.GPIO_PinNumber = 12 ;  // NSS
	GPIO_Init(&SPIPins);

	SPIPins.pinConfig.GPIO_PinNumber = 13 ;  // SCLK
	GPIO_Init(&SPIPins);

//	SPIPins.pinConfig.GPIO_PinNumber = 14 ;  // MISO   // Since sending data out only
//	GPIO_Init(&SPIPins);

	SPIPins.pinConfig.GPIO_PinNumber = 15 ;  // MOSI
	GPIO_Init(&SPIPins);


}



void SPI2_Init(void)
{
	SPI_Handle_t SP2 ;

	SP2.pSPI_Base_addr = SPI2 ;
	SP2.SPI_Conf.SPI_BusConfig = SPI_BUS_CONFIG_FD ;
	SP2.SPI_Conf.SPI_DeviceMode = SPI_MASTER_MODE ;
	SP2.SPI_Conf.SPI_Sclk =  SPI_PCLKBY8  ;
	SP2.SPI_Conf.SPI_DFF = SPI_DFF_8BITS ;
	SP2.SPI_Conf.SPI_CPOL = SPI_CPOL_LOW ;
	SP2.SPI_Conf.SPI_CPHA = SPI_CPHA_FIRST ;
	SP2.SPI_Conf.SPI_SSM = SPI_SSM_DS ;  // hardware slave management

	SPI_Init(&SP2);  // configures the spi registers according to values above
}



int main(void)
{

	char message[] = "Hella World";
	control_button_init();  // configures gpioA pin 0 for input
	control_led_init();

	SPI2_GPIO_Init(); // initialize the gpio pins to be used for spi
	SPI2_Init();
	SPI_SSOEConfig(SPI2,ENABLE);



	while(1)
	{

		while(! GPIO_ReadPin(GPIOA,0))
		{
			GPIO_WritePin(GPIOD ,12,1);
		}
		GPIO_WritePin(GPIOD ,12,0);
         delay();

		SPI_PeripheralControl(SPI2,ENABLE); // Set the SPI Enable bit in SPI Control Reg 1
		uint8_t length = strlen(message);
	//	GPIO_WritePin(GPIOD ,13,1);
		SPI_SendData(SPI2,&length,1); // send length information in first byte


		SPI_SendData(SPI2,(uint8_t*)message,strlen(message));
		while(SPI_Get_flagstatus(SPI2,SPI_SR_BSY  )) // wait till SPI is busy in transmission before disabling it
		{

		}
	//	 GPIO_WritePin(GPIOD ,13,0);
		SPI_PeripheralControl(SPI2,DISABLE);


	}

	return 0;
}
