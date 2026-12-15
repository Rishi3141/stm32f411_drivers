/*
 * i2c_slave_tx_IT.c
 *
 *  Created on: Dec 7, 2025
 *      Author: Rishikesh
 */


#include <string.h>

#include "f411_i2c_driver.h"
#include "f411_gpio_driver.h"

//extern void initialise_monitor_handles();

#define MY_ADDR 0x61
#define SLAVE_ADDR 0x68
I2C_Handle_t I2Ch ;
uint8_t Tx_buf[32] = "Stay Hard! ";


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
    I2Ch.I2C_conf.I2C_DeviceAddress = SLAVE_ADDR ;  // address of this device
    I2Ch.I2C_conf.I2C_FMDutyCycle =  I2C_FM_DUTY2  ; // since scl speed = standard mode , this also does not matter

	I2C_Init(&I2Ch);  // configures the spi registers according to values above
}



int main(void)
{
	//uint8_t command_code;
	//uint8_t len;

//	initialise_monitor_handles();
//	printf("Application is running\n");


	control_button_init();  // configures gpioA pin 0 for input
	control_led_init();
	GPIO_WritePin(GPIOD ,12,RESET);

	I2C_GPIO_Init(); // initialize the gpio pins to be used for i2c



	I2C1_Init();  // I2C1 peripheral initialization

	//I2C_IRQ_Priorityconfig(IRQ_NO_I2C1_EV, ENABLE); // Enable events interrupt since this code uses interrupt based functions
	//I2C_IRQ_Priorityconfig(IRQ_NO_I2C1_ER, ENABLE); // Enable error interrupts

	I2C_IRQConfig(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQConfig(IRQ_NO_I2C1_ER, ENABLE);

	I2C_SlaveEnableDisableCallback(I2C1,ENABLE);

	I2C_PeripheralControl(I2C1, ENABLE); // sets PE = 1 in CR1
   //(I2C_Regdef_t*)
	I2C1->CR1 |= 1 << 10 ; // set ACK bit after enabling PE

   while(1);

	return 0;
}


void I2C1_EV_IRQHandler(void)           			// I2C1 event interrupt
 {
	I2C_EV_IRQHandling(&I2Ch);
 }

void I2C1_ER_IRQHandler(void)
{
	I2C_ER_IRQHandling(&I2Ch);
}



void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t AppEv)
{
	static uint8_t CommandCode = 0;
	static uint8_t Cnt = 0;

	 GPIO_WritePin(GPIOD ,12,SET);
   if(AppEv == I2C_EV_DATA_REQ)
   {
	   // master wants data. send it...
	   if(CommandCode == 0x51) // send length of Tx buffer
	   {

		   I2C_SlaveSendData(pI2CHandle->I2C_base_addr,strlen((char*)Tx_buf  ));
	   }

	   else if (CommandCode == 0x52) // send the content of Tx buffer
	   {
		  I2C_SlaveSendData(pI2CHandle->I2C_base_addr,Tx_buf[Cnt++]); // no loop required since AF event resets Cnt variable
	   }

   }

   else if(AppEv == I2C_EV_DATA_RCV)
   {
	   // slave(this device) must read the data

	   CommandCode = I2C_SlaveReceiveData(pI2CHandle->I2C_base_addr);
   }
   else if(AppEv == I2C_ERROR_AF)
   {
	   // happens only when slave is transmitting
	   CommandCode = 0xff ;
	   Cnt = 0;
   }

   else if (AppEv == I2C_EV_STOP)
   {
	   // happens only when slave in receiving
   }

}


