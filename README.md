STM32 BARE-METAL SPI DRIVER



A register-level SPI driver developed for the STM32F401RE microcontroller using direct peripheral register access without HAL libraries.



This project implements SPI communication using polling and interrupt-driven methods. Hardware testing was performed using an SD card module as the SPI slave device.



Project Status: Completed and Hardware Tested



HARDWARE USED



\- STM32 NUCLEO-F401RE

\- STM32F401RE ARM Cortex-M4

\- SPI SD card module

\- UART for debugging

\- STM32CubeIDE



SPI CONFIGURATION



\- Peripheral: SPI1

\- Mode: Master

\- Communication: Full Duplex

\- Data Frame: 8-bit

\- Clock Polarity: 0

\- Clock Phase: 0

\- SPI Mode: Mode 0

\- Bit Order: MSB First

\- NSS: Software controlled

\- Baud Rate Prescaler: 256

\- SPI Clock: Approximately 328.125 kHz



PIN CONFIGURATION



PA4 - GPIO Output - Chip Select

PA5 - SPI1\_SCK - Serial Clock

PA6 - SPI1\_MISO - Master In Slave Out

PA7 - SPI1\_MOSI - Master Out Slave In



PA4 is used to control the slave device through an active-low chip select signal.



DRIVER FEATURES



1\. SPI initialization using direct register configuration.

2\. SPI peripheral enable and disable.

3\. Polling-based data transmission.

4\. Polling-based data reception.

5\. Polling-based full-duplex communication.

6\. Buffer-based transmission and reception.

7\. Interrupt-driven transmission.

8\. Interrupt-driven reception.

9\. Interrupt-driven full-duplex communication.

10\. SPI error detection and handling.



POLLING APIs



void SPI\_Enable(void);

void SPI\_Disable(void);

void SPI\_Init(void);



uint8\_t SPI\_Transmit(uint8\_t data);

uint8\_t SPI\_Receive(uint8\_t \*data);



uint8\_t SPI\_TransmitReceive(uint8\_t data, uint8\_t \*received);



uint8\_t SPI\_TransmitBuffer(uint8\_t \*data, uint16\_t length);

uint8\_t SPI\_ReceiveBuffer(uint8\_t \*data, uint16\_t length);



uint8\_t SPI\_Error\_Checker(void);

void SPI\_Error\_Handler(uint8\_t error);



INTERRUPT APIs



uint8\_t SPI\_Transmit\_IT(uint8\_t \*data, uint16\_t length);



uint8\_t SPI\_Receive\_IT(uint8\_t \*data, uint16\_t length);



uint8\_t SPI\_TransmitReceive\_IT(uint8\_t \*tx\_data, uint8\_t \*rx\_data, uint16\_t length);



uint8\_t SPI\_TransferComplete(void);

uint8\_t SPI\_TransferError(void);



INTERRUPT IMPLEMENTATION



The SPI1 interrupt handler manages data transmission, reception and error conditions.



The driver uses the following SPI status flags:



TXE - Transmit buffer empty.

RXNE - Receive buffer not empty.

BSY - SPI communication is busy.

OVR - Overrun error.

MODF - Mode fault.

FRE - Frame format error.

CRCERR - CRC error.



The following interrupt enable bits are configured:



TXEIE - Transmit buffer empty interrupt.

RXNEIE - Receive buffer not empty interrupt.

ERRIE - Error interrupt.



Static variables maintain the transfer buffers, transfer length, byte counters, transfer mode and completion/error status.



During transmission, the TXE interrupt loads the next byte into the SPI data register.



During reception, dummy bytes are transmitted to generate clock pulses while received bytes are stored in the reception buffer.



During full-duplex communication, transmitted and received bytes are handled simultaneously.



The transfer completion flag is set after the expected number of bytes has been received.



HARDWARE TESTING



The SPI driver was tested using an SD card module.



The SD card CMD0 command was used to verify SPI communication.



CMD0 command:



40 00 00 00 00 95



Expected R1 response:



0x01



This response indicates that the SD card accepted CMD0 and entered the idle state.



INTERRUPT TEST RESULTS



SPI INTERRUPT DRIVER TEST



SPI INITIALIZED

80 CLOCKS SENT



TX INTERRUPT TEST

TX COMPLETE



RX INTERRUPT TEST

RX RESPONSE: 0x01

RX COMPLETE



TX/RX INTERRUPT TEST

TX/RX RECEIVED:

FF FF FF FF FF FF FF 01 FF FF FF FF FF FF FF FF



TX/RX COMPLETE



SPI INTERRUPT TEST FINISHED



All three interrupt-driven communication tests were successfully verified on hardware.



DEVELOPMENT APPROACH



1\. Configured GPIO pins for SPI alternate-function operation.

2\. Enabled the SPI1 peripheral clock.

3\. Configured SPI master mode and communication parameters.

4\. Implemented polling-based transmission and reception.

5\. Implemented buffer-based communication.

6\. Added SPI error detection and handling.

7\. Implemented interrupt-driven transmission.

8\. Implemented interrupt-driven reception.

9\. Implemented interrupt-driven full-duplex communication.

10\. Verified all three interrupt APIs using the SD card module.



LEARNING OUTCOMES



\- SPI master-slave communication.

\- Direct peripheral register configuration.

\- Full-duplex data transfer.

\- SPI status flag handling.

\- Interrupt-driven peripheral communication.

\- Transmission and reception buffer management.

\- SPI error handling.

\- Embedded hardware debugging.



TOOLS USED



\- STM32CubeIDE

\- C Programming

\- STM32F401RE Reference Manual

\- STM32F401RE Datasheet

\- UART Serial Terminal



This project is part of my STM32 bare-metal driver development journey, focusing on low-level peripheral programming, register-level configuration and hardware debugging.

