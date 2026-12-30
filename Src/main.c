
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
    uint8_t clocks[10];
    uint8_t cmd0[6]={0x40,0x00,0x00,0x00,0x00,0x95};
    uint8_t response[10]={0};
    uint8_t received_data[16]={0};
    uint8_t response_index=0xFF;

    uint8_t tx_rx_data[16]={
        0x40,0x00,0x00,0x00,0x00,0x95,
        0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
        0xFF,0xFF,0xFF,0xFF
    };

    SystemClock_Config();
    USART2_Init();

    USART2_WriteString("\r\nSPI INTERRUPT DRIVER TEST\r\n");

    SPI_Init();

    USART2_WriteString("SPI INITIALIZED\r\n");

    for(int i=0;i<10;i++)
    {
        clocks[i]=0xFF;
    }

    SPI_CS_HIGH();

    if(!SPI_TransmitBuffer(clocks,10U))
    {
        USART2_WriteString("INITIAL CLOCK FAILED\r\n");
        while(1);
    }

    USART2_WriteString("80 CLOCKS SENT\r\n");


    USART2_WriteString("\r\nTX INTERRUPT TEST\r\n");

    SPI_CS_LOW();

    if(!SPI_Transmit_IT(cmd0,6U))
    {
        USART2_WriteString("TX START FAILED\r\n");
        SPI_CS_HIGH();
        while(1);
    }

    while(!SPI_TransferComplete() && !SPI_TransferError());

    if(SPI_TransferError())
    {
        USART2_WriteString("TX ERROR\r\n");
        SPI_CS_HIGH();
        while(1);
    }

    while(SPI_SR & (1U<<7U));

    USART2_WriteString("TX COMPLETE\r\n");


    USART2_WriteString("\r\nRX INTERRUPT TEST\r\n");

    if(!SPI_Receive_IT(response,10U))
    {
        USART2_WriteString("RX START FAILED\r\n");
        SPI_CS_HIGH();
        while(1);
    }

    while(!SPI_TransferComplete() && !SPI_TransferError());

    if(SPI_TransferError())
    {
        USART2_WriteString("RX ERROR\r\n");
        SPI_CS_HIGH();
        while(1);
    }

    while(SPI_SR & (1U<<7U));

    for(int i=0;i<10;i++)
    {
        if((response[i]&0x80U)==0U)
        {
            response_index=i;
            break;
        }
    }

    SPI_CS_HIGH();

    SPI_Transmit(0xFF);

    if(response_index!=0xFF)
    {
        USART2_WriteString("RX RESPONSE: 0x");
        PrintHex(response[response_index]);
        USART2_WriteString("\r\nRX COMPLETE\r\n");
    }
    else
    {
        USART2_WriteString("NO VALID RESPONSE\r\n");
    }


    USART2_WriteString("\r\nTX/RX INTERRUPT TEST\r\n");

    SPI_CS_LOW();

    if(!SPI_TransmitReceive_IT(tx_rx_data,received_data,16U))
    {
        USART2_WriteString("TX/RX START FAILED\r\n");
        SPI_CS_HIGH();
        while(1);
    }

    while(!SPI_TransferComplete() && !SPI_TransferError());

    if(SPI_TransferError())
    {
        USART2_WriteString("TX/RX ERROR\r\n");
        SPI_CS_HIGH();
        while(1);
    }

    while(SPI_SR & (1U<<7U));

    SPI_CS_HIGH();

    USART2_WriteString("TX/RX RECEIVED: ");

    for(int i=0;i<16;i++)
    {
        PrintHex(received_data[i]);
        USART2_WriteChar(' ');
    }

    USART2_WriteString("\r\nTX/RX COMPLETE\r\n");

    USART2_WriteString("\r\nSPI INTERRUPT TEST FINISHED\r\n");

    while(1);
}
