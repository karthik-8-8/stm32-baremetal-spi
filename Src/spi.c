#include "spi.h"
#include <stddef.h>

void SPI_Enable(void)
{
    SPI_CR1 |= (1U<<6U);
}

void SPI_Disable(void)
{
    SPI_CR1 &= ~(1U<<6U);
}


void SPI_Init(void)
{
	GPIO_Config_t pin_config1={
				 .pin=4,
				 .mode=GPIO_MODE_OUTPUT,
				 .pull=GPIO_PULLUP,
				 .speed=GPIO_SPEED_MEDIUM,
				 .output_type=GPIO_PUSH_PULL,
				 .alternate=0
			 };
	GPIO_Config_t pin_config2={
					 	 .pin=5,
					 	 .mode=GPIO_MODE_AF,
					 	 .pull=GPIO_NOPULL,
					 	 .speed=GPIO_SPEED_MEDIUM,
					 	 .output_type=GPIO_PUSH_PULL,
					 	 .alternate=5
			 };

			 GPIO_Init(GPIOA,&pin_config1);
			 GPIO_Init(GPIOA,&pin_config2);
	GPIO_Config_t pin_config3={
					 .pin=6,
					 .mode=GPIO_MODE_AF,
					 .pull=GPIO_NOPULL,
					 .speed=GPIO_SPEED_MEDIUM,
					 .output_type=GPIO_PUSH_PULL,
					 .alternate=5
				 };
	 GPIO_Config_t pin_config4={
						 	 .pin=7,
						 	 .mode=GPIO_MODE_AF,
						 	 .pull=GPIO_PULLUP,
						 	 .speed=GPIO_SPEED_MEDIUM,
						 	 .output_type=GPIO_PUSH_PULL,
						 	 .alternate=5
				 };

				 GPIO_Init(GPIOA,&pin_config3);
				 GPIO_Init(GPIOA,&pin_config4);

		GPIO_Set(GPIOA,4);
		RCC_APB2ENR|=(1U<<12U);// SPI clk enable



		SPI_Disable();

		SPI_CR1 &=~(3U<<0U); // CPOL CPHA = 0 0 mode 0

		SPI_CR1 = (SPI_CR1 & ~(1U<<2U))|(1U<<2U); // Master Configuration

		SPI_CR1 =(SPI_CR1 & ~(7U<<3U))|(7U<<3U);// baud rate = fpckl/256 speed is low because initialization required an SPI clk less than 400Khz

		SPI_CR1 &=~(1U<<7U); //MSB FIRST SD card wants MSB first...

		SPI_CR1 =(SPI_CR1 & ~(3U<<8U))|(3U<<8U); // SSM SSI are set software NSS

		SPI_CR1 &=~(1U<<11U); // 8-bit data frame format (SD card communicate using 8-bit command)

		SPI_CR1 &= ~(1U<<15U); // 2-line unidirectional data mode

		SPI_Enable();
}

uint8_t	SPI_Error_Checker(void)
{
	uint32_t SR= SPI_SR;

	if(SR & (1U<<5U)) // mode fault
	{
		return 5U;
	}
	if(SR & (1U<<6U)) // Overrun flag
		{
			return 6U;
		}
	if(SR & (1U<<8U)) // frame format error
		{
			return 8U;
		}
	if(SR & (1U<<4U)) // CRC error flag
		{
			return 4U;
		}

	return 0U;

}
void SPI_Error_Handler(uint8_t error)
{
	if(error==6U) // overrun error handling
	{
		(void) SPI_DR;
		(void) SPI_SR;
	}
	else if(error==5U) // this is NSS related error handling
	{
		(void) SPI_SR;

		SPI_CR1 |= (1U<<2U);  // Restore master mode
		SPI_CR1 |= (1U<<8U);  // Restore SSM
		SPI_CR1 |= (1U<<9U);  // Restore SSI

		SPI_Enable(); // writing CR1 in SPI_Init itself...
	}

}


uint8_t SPI_Transmit(uint8_t data)
{
	uint8_t error = SPI_Error_Checker();

	if(error != 0U)
	{
	    SPI_Error_Handler(error);
	    return 0U;
	}

	int i;
	for(i=0;i<1000000;i++)
	{
		if(SPI_SR & (1U<<1U))
			break;

	}
	if(i==1000000)
		return 0U;

	SPI_DR=(uint16_t) data;

    for(i=0;i<1000000;i++)
    {
        if(SPI_SR & (1U<<0U))
            break;
    }

    if(i==1000000)
        return 0U;

    (void)SPI_DR;   // remember SPI is FULLduplex ..

	for(i=0;i<1000000;i++)
	    {
	        if(!(SPI_SR & (1U<<7U)))
	            break;
	    }

	if(i==1000000)
		return 0U;

    error = SPI_Error_Checker();

	if(error != 0U)
	{
	    SPI_Error_Handler(error);
	    return 0U;
	}

	return 1U;

}

uint8_t SPI_Receive(uint8_t *data)
{

	if(data == NULL)
	    return 0U;

	uint8_t error = SPI_Error_Checker();

	if(error != 0U)
	{
	    SPI_Error_Handler(error);
	    return 0U;
	}

	if(data==NULL)
		return 0U;


	int i;
	for(i=0;i<1000000;i++)
	{
		if(SPI_SR & (1U<<1U))
			break;

	}
	if(i==1000000)
		return 0U;

	SPI_DR=0xFF;

	for( i=0;i<1000000;i++)
	{
		if(SPI_SR & (1U<<0U))
			break;
	}

	if(i==1000000)
		return 0U;

	*data= (uint8_t)(SPI_DR);

	for(i=0;i<1000000;i++) //busy checking
	    {
	        if(!(SPI_SR & (1U<<7U)))
	            break;
	    }

	if(i==1000000)
		return 0U;

	error = SPI_Error_Checker();

	if(error != 0U)
	{
	    SPI_Error_Handler(error);
	    return 0U;
	}

	return 1U;
}

uint8_t SPI_TransmitReceive(uint8_t data,uint8_t *received)
{

	if(received == NULL)
	    return 0U;

	uint8_t error = SPI_Error_Checker();

	if(error != 0U)
	{
	    SPI_Error_Handler(error);
	    return 0U;
	}

	if(received==NULL)
		return 0U;


	int i;
	for(i=0;i<1000000;i++)
	{
		if(SPI_SR & (1U<<1U))
			break;

	}
	if(i==1000000)
		return 0U;

	SPI_DR=(uint32_t)data;

	for( i=0;i<1000000;i++)
	{
		if(SPI_SR & (1U<<0U))
			break;
	}

	if(i==1000000)
		return 0U;

	*received= (uint8_t)(SPI_DR);

	for(i=0;i<1000000;i++) //busy checking
	    {
	        if(!(SPI_SR & (1U<<7U)))
	            break;
	    }

	if(i==1000000)
		return 0U;

	 error = SPI_Error_Checker();

	if(error != 0U)
	{
	    SPI_Error_Handler(error);
	    return 0U;
	}


	return 1U;
}
uint8_t SPI_TransmitBuffer(uint8_t *data, uint16_t length)
{
    if(data == NULL)
        return 0U;

    for(uint16_t i=0; i<length; i++)
    {
        if(!SPI_Transmit(data[i]))
            return 0U;
    }

    return 1U;
}

uint8_t SPI_ReceiveBuffer(uint8_t *data, uint16_t length)
{
    if(data == NULL)
        return 0U;

    for(uint16_t i=0; i<length; i++)
    {
        if(!SPI_Receive(&data[i]))
            return 0U;
    }

    return 1U;
}




