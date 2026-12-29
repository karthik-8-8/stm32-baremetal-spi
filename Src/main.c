#include "spi.h"
#include "uart.h"


void SPI_CS_LOW(void)
{
    GPIO_Reset(GPIOA,4);
}

void SPI_CS_HIGH(void)
{
    GPIO_Set(GPIOA,4);
}

void PrintHex(uint8_t value)
{
    const char hex[] = "0123456789ABCDEF";

    USART2_WriteChar(hex[(value >> 4) & 0x0F]);
    USART2_WriteChar(hex[value & 0x0F]);
}

int main(void)
{
    uint8_t response = 0xFF;
    uint8_t clocks[10];

    SystemClock_Config();

    USART2_Init();

    USART2_WriteString("\r\nSPI SD CARD TEST\r\n");

    SPI_Init();

    USART2_WriteString("SPI INITIALIZED\r\n");

    for(int i=0; i<10; i++)
        clocks[i] = 0xFF;

    SPI_CS_HIGH();

    if(!SPI_TransmitBuffer(clocks,10))
    {
        USART2_WriteString("INITIAL CLOCK FAILED\r\n");
        while(1);
    }

    USART2_WriteString("80 CLOCKS SENT\r\n");

    SPI_CS_LOW();

    USART2_WriteString("SENDING CMD0\r\n");

    SPI_Transmit(0x40);
    SPI_Transmit(0x00);
    SPI_Transmit(0x00);
    SPI_Transmit(0x00);
    SPI_Transmit(0x00);
    SPI_Transmit(0x95);

    for(int i=0; i<10; i++)
    {
        if(!SPI_Receive(&response))
        {
            USART2_WriteString("SPI RECEIVE FAILED\r\n");
            break;
        }

        if((response & 0x80U) == 0U)
            break;
    }

    SPI_CS_HIGH();

    SPI_Transmit(0xFF);

    USART2_WriteString("CMD0 RESPONSE: 0x");
    PrintHex(response);
    USART2_WriteString("\r\n");

    if(response == 0x01)
    {
        USART2_WriteString("CMD0 PASSED - SD CARD IN IDLE STATE\r\n");
    }
    else
    {
        USART2_WriteString("CMD0 FAILED\r\n");
    }

    while(1);
}
