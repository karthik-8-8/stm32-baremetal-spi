/*
 * stm32f401_baremetal.h
 *
 *  Created on: 26-Aug-2026
 *      Author: karth
 */

#ifndef STM32F401_BAREMETAL_H_
#define STM32F401_BAREMETAL_H_


#include <stdint.h>

#define reg_32(addr)	*(volatile uint32_t*)(addr)

#define RCC_BASE_ADDR  0x40023800UL
#define FLASH_INF_BASE 0x40023C00UL
#define GPIOA_BASE	   0x40020000UL
#define TIM2_BASE	   0x40000000UL
#define TIM3_BASE	   0x40000400UL
#define SYSCFG_BASE    0x40013800UL
#define EXTI_BASE	   0x40013C00UL
#define NVIC_BASE	   0xE000E000UL
#define USART2_BASE    0x40004400UL
#define ADC1_BASE      0x40012000UL
#define I2C1_BASE	   0x40005400UL
#define SPI1_BASE	   0x40013000UL

#define RCC_CR		reg_32(RCC_BASE_ADDR+0x00) //offset of RCC_CR
#define RCC_PLLCFGR reg_32(RCC_BASE_ADDR+0x04) //offset of RCC_PLLCFGR
#define RCC_CFGR	reg_32(RCC_BASE_ADDR+0x08)
#define RCC_AHB1ENR reg_32(RCC_BASE_ADDR+0x30)
#define RCC_APB1ENR reg_32(RCC_BASE_ADDR+0x40)
#define RCC_APB2ENR reg_32(RCC_BASE_ADDR+0x44)

#define FLASH_ACR	reg_32(FLASH_INF_BASE+0x00)//offset of FLASH_ACR

#define GPIOA_MODER reg_32(GPIOA_BASE+0x00)
#define GPIOA_ODR   reg_32(GPIOA_BASE+0x14)
#define GPIOA_BSRR  reg_32(GPIOA_BASE+0x18)
#define GPIOA_IDR	reg_32(GPIOA_BASE+0x10)
#define GPIOA_PUPDR reg_32(GPIOA_BASE+0x0C)
#define GPIOA_AFRL  reg_32(GPIOA_BASE+0x20)


#define TIM2_CR1	reg_32(TIM2_BASE+0x00)
#define TIM2_PSC	reg_32(TIM2_BASE+0x28)
#define TIM2_ARR	reg_32(TIM2_BASE+0x2C)
#define TIM2_CNT	reg_32(TIM2_BASE+0x24)
#define TIM2_SR		reg_32(TIM2_BASE+0x10)
#define TIM2_EGR    reg_32(TIM2_BASE+0x14)
#define TIM2_DIER	reg_32(TIM2_BASE+0x0C)

#define TIM3_CR1	reg_32(TIM3_BASE+0x00)
#define TIM3_PSC	reg_32(TIM3_BASE+0x28)
#define TIM3_ARR	reg_32(TIM3_BASE+0x2C)
#define TIM3_CNT	reg_32(TIM3_BASE+0x24)
#define TIM3_SR		reg_32(TIM3_BASE+0x10)
#define TIM3_EGR    reg_32(TIM3_BASE+0x14)
#define TIM3_DIER	reg_32(TIM3_BASE+0x0C)

#define TIM3_CCMR1	reg_32(TIM3_BASE+0x18)
#define TIM3_CCMR2	reg_32(TIM3_BASE+0x1C)
#define TIM3_CCER	reg_32(TIM3_BASE+0x20)



#define TIM3_CCR1	reg_32(TIM3_BASE+0x34)
#define TIM3_CCR2	reg_32(TIM3_BASE+0x38)
#define TIM3_CCR3	reg_32(TIM3_BASE+0x3C)
#define TIM3_CCR4	reg_32(TIM3_BASE+0x40)

#define SYSCFG_EXTICR1 reg_32(SYSCFG_BASE+0x08)

#define EXTI_FTSR	reg_32(EXTI_BASE+0x0C)
#define EXTI_IMR	reg_32(EXTI_BASE+0x00)
#define EXTI_PR		reg_32(EXTI_BASE+0x14)


#define NVIC_ISER0  reg_32(NVIC_BASE+0x100)
#define NVIC_ISER1  reg_32(NVIC_BASE+0x104)

#define USART2_SR	reg_32(USART2_BASE+0x00)
#define USART2_DR	reg_32(USART2_BASE+0x04)
#define USART2_BRR	reg_32(USART2_BASE+0x08)
#define USART2_CR1	reg_32(USART2_BASE+0x0C)
#define USART2_CR3  reg_32(USART2_BASE+0x14)

#define ADC1_SR			reg_32(ADC1_BASE+0x00)
#define ADC1_DR			reg_32(ADC1_BASE+0x4C)
#define ADC1_CCR		reg_32(ADC1_BASE+0x300+0x04)
#define ADC1_CR1		reg_32(ADC1_BASE+0x04)
#define ADC1_CR2		reg_32(ADC1_BASE+0x08)
#define ADC1_SMPR2		reg_32(ADC1_BASE+0x10)
#define ADC1_SQR1		reg_32(ADC1_BASE+0x2C)
#define ADC1_SQR3 		reg_32(ADC1_BASE + 0x34)


#define I2C_CR1			reg_32(I2C1_BASE+0x00)
#define I2C_CR2			reg_32(I2C1_BASE+0x04)
#define I2C_CCR			reg_32(I2C1_BASE+0x1C)
#define I2C_TRISE		reg_32(I2C1_BASE+0x20)
#define I2C_SR1			reg_32(I2C1_BASE+0x14)
#define I2C_SR2 		reg_32(I2C1_BASE+0x18)
#define I2C_DR			reg_32(I2C1_BASE+0x10)


#define SPI_CR1			reg_32(SPI1_BASE+0x00)
#define SPI_CR2			reg_32(SPI1_BASE+0x04)
#define SPI_SR			reg_32(SPI1_BASE+0x08)
#define SPI_DR			reg_32(SPI1_BASE+0x0C)

void SystemClock_Config(void);
//void GPIO_Init(void);

#endif /* STM32F401_BAREMETAL_H_ */
