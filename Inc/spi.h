#ifndef SPI_H
#define SPI_H

#include "stm32f401_baremetal.h"
#include "gpio.h"

void SPI_Init(void);
void SPI_Enable(void);
void SPI_Disable(void);

uint8_t SPI_Transmit(uint8_t data);
uint8_t SPI_Receive(uint8_t *data);
uint8_t SPI_TransmitReceive(uint8_t data,uint8_t *received);
uint8_t SPI_TransmitBuffer(uint8_t *data, uint16_t length);
uint8_t SPI_ReceiveBuffer(uint8_t *data, uint16_t length);
uint8_t	SPI_Error_Checker(void);
void SPI_Error_Handler(uint8_t error);

uint8_t SPI_Transmit_IT(uint8_t *data,uint16_t length);
uint8_t SPI_Receive_IT(uint8_t *data,uint16_t length);
uint8_t SPI_TransmitReceive_IT(uint8_t *tx_data,uint8_t *rx_data,uint16_t length);

uint8_t SPI_TransferComplete(void);
uint8_t SPI_TransferError(void);
#endif
