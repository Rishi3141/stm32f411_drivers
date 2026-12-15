/*
 * i2c_master_rx.c
 *
 *  Created on: Nov 30, 2025
 *      Author: Rishikesh
 */


/*
 * i2c_test.c
 *
 *  Created on: Nov 25, 2025
 *      Author: Rishikesh
 */


/*
 * spi_test.c
 *
 *  Created on: Sep 27, 2025
 *      Author: Rishikesh
 */

#include <string.h>

#include "f411_i2c_driver.h"
#include "f411_gpio_driver.h"

//extern void initialise_monitor_handles();

#define MY_ADDR 0x61
#define SLAVE_ADDR 0x68
I2C_Handle_t I2Ch ;

uint8_t receive_buf[32];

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



void I2C_GPIO_Init(void)
{
	GPIO_Handle_t I2CPins;
	I2CPins.pGPIO_Base_Addr = GPIOB ;
	I2CPins.pinConfig.GPIO_PinMode =  GPIO_MODE_ALTFN ;
	I2CPins.pinConfig.GPIO_PinAltFunMode = 4 ;
	I2CPins.pinConfig.GPIO_PinOPType = GPIO_OP_OD ;
	I2CPins.pinConfig.GPIO_PinPuPdControl = GPIO_PU ;
	I2CPins.pinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST ;

	I2CPins.pinConfig.GPIO_PinNumber = 6 ;  // SCL
	GPIO_Init(&I2CPins);

	I2CPins.pinConfig.GPIO_PinNumber = 7 ;  // SDA
	GPIO_Init(&I2CPins);




}



void I2C1_Init(void)
{


	I2Ch.I2C_base_addr = I2C1 ;
    I2Ch.I2C_conf.I2C_ACKControl = I2C_ACK_ENABLE ;
    I2Ch.I2C_conf.I2C_SCLSpeed = I2C_SCL_SPEED_SM  ;
    I2Ch.I2C_conf.I2C_DeviceAddress = 0x61 ;  // when acting as master this field does not matter
    I2Ch.I2C_conf.I2C_FMDutyCycle =  I2C_FM_DUTY2  ; // since scl speed = standard mode , this also does not matter

	I2C_Init(&I2Ch);  // configures the spi registers according to values above
}



int main(void)
{
	uint8_t command_code;

	uint8_t len;

//	initialise_monitor_handles();
//	printf("Application is running\n");


	control_button_init();  // configures gpioA pin 0 for input
//	control_led_init();

	I2C_GPIO_Init(); // initialize the gpio pins to be used for spi



	I2C1_Init();  // I2C1 peripheral initialization

	I2C_PeripheralControl(I2C1, ENABLE); // sets PE = 1 in CR1
   //(I2C_Regdef_t*)
	I2C1->CR1 |= 1 << 10 ; // set ACK bit after enabling PE

	while(1)
		{

 			while(! GPIO_ReadPin(GPIOA,0));

			//	GPIO_WritePin(GPIOD ,12,1);

		//	GPIO_WritePin(GPIOD ,12,0);
	         delay();

	         command_code = 0x51 ;  // command for reading length from slave
	         I2C_SendData(&I2Ch,&command_code,1,SLAVE_ADDR,1 );
	         I2C_ReceiveData(&I2Ch,&len,1,SLAVE_ADDR,1);  // receive length information

	         command_code = 0x52 ;  // command for receiving data from slave
			 I2C_SendData(&I2Ch,&command_code,1,SLAVE_ADDR, 1 );


			 I2C_ReceiveData(&I2Ch,receive_buf,len,SLAVE_ADDR,0);


		}

	return 0;
}
