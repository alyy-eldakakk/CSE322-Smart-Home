/******************************************************************************
 * File: tm4c123gh6pm.h
 * Description: Register definitions for Texas Instruments TM4C123GH6PM
 *              Self-contained header for CSE322 Home Appliances Control.
 *              Supports both target ARM compilation (IAR/Keil/CCS/GCC) and
 *              host-side unit testing (when HOST_TEST is defined).
 ******************************************************************************/

#ifndef TM4C123GH6PM_H_
#define TM4C123GH6PM_H_

#include <stdint.h>

#ifdef HOST_TEST
#include "tests/mock_regs.h"
#else

/*============================================================================*
 * System Control (SYSCTL) Registers (Base: 0x400FE000)
 *============================================================================*/
#define SYSCTL_RCGCGPIO_R       (*((volatile uint32_t *)0x400FE608UL))
#define SYSCTL_RCGCUART_R       (*((volatile uint32_t *)0x400FE618UL))
#define SYSCTL_RCGCADC_R        (*((volatile uint32_t *)0x400FE638UL))
#define SYSCTL_PRGPIO_R         (*((volatile uint32_t *)0x400FEA08UL))
#define SYSCTL_PRUART_R         (*((volatile uint32_t *)0x400FEA18UL))
#define SYSCTL_PRADC_R          (*((volatile uint32_t *)0x400FEA38UL))

/*============================================================================*
 * GPIO Port A (APB) Registers (Base: 0x40004000)
 *============================================================================*/
#define GPIO_PORTA_DATA_BITS_R  ((volatile uint32_t *)0x40004000UL)
#define GPIO_PORTA_DATA_R       (*((volatile uint32_t *)0x400043FCUL))
#define GPIO_PORTA_DIR_R        (*((volatile uint32_t *)0x40004400UL))
#define GPIO_PORTA_IS_R         (*((volatile uint32_t *)0x40004404UL))
#define GPIO_PORTA_IBE_R        (*((volatile uint32_t *)0x40004408UL))
#define GPIO_PORTA_IEV_R        (*((volatile uint32_t *)0x4000440CUL))
#define GPIO_PORTA_IM_R         (*((volatile uint32_t *)0x40004410UL))
#define GPIO_PORTA_RIS_R        (*((volatile uint32_t *)0x40004414UL))
#define GPIO_PORTA_MIS_R        (*((volatile uint32_t *)0x40004418UL))
#define GPIO_PORTA_ICR_R        (*((volatile uint32_t *)0x4000441CUL))
#define GPIO_PORTA_AFSEL_R      (*((volatile uint32_t *)0x40004420UL))
#define GPIO_PORTA_DR8R_R       (*((volatile uint32_t *)0x40004508UL))
#define GPIO_PORTA_ODR_R        (*((volatile uint32_t *)0x4000450CUL))
#define GPIO_PORTA_PUR_R        (*((volatile uint32_t *)0x40004510UL))
#define GPIO_PORTA_PDR_R        (*((volatile uint32_t *)0x40004514UL))
#define GPIO_PORTA_DEN_R        (*((volatile uint32_t *)0x4000451CUL))
#define GPIO_PORTA_LOCK_R       (*((volatile uint32_t *)0x40004520UL))
#define GPIO_PORTA_CR_R         (*((volatile uint32_t *)0x40004524UL))
#define GPIO_PORTA_AMSEL_R      (*((volatile uint32_t *)0x40004528UL))
#define GPIO_PORTA_PCTL_R       (*((volatile uint32_t *)0x4000452CUL))

/*============================================================================*
 * GPIO Port B (APB) Registers (Base: 0x40005000)
 *============================================================================*/
#define GPIO_PORTB_DATA_BITS_R  ((volatile uint32_t *)0x40005000UL)
#define GPIO_PORTB_DATA_R       (*((volatile uint32_t *)0x400053FCUL))
#define GPIO_PORTB_DIR_R        (*((volatile uint32_t *)0x40005400UL))
#define GPIO_PORTB_IS_R         (*((volatile uint32_t *)0x40005404UL))
#define GPIO_PORTB_IBE_R        (*((volatile uint32_t *)0x40005408UL))
#define GPIO_PORTB_IEV_R        (*((volatile uint32_t *)0x4000540CUL))
#define GPIO_PORTB_IM_R         (*((volatile uint32_t *)0x40005410UL))
#define GPIO_PORTB_RIS_R        (*((volatile uint32_t *)0x40005414UL))
#define GPIO_PORTB_MIS_R        (*((volatile uint32_t *)0x40005418UL))
#define GPIO_PORTB_ICR_R        (*((volatile uint32_t *)0x4000541CUL))
#define GPIO_PORTB_AFSEL_R      (*((volatile uint32_t *)0x40005420UL))
#define GPIO_PORTB_DR8R_R       (*((volatile uint32_t *)0x40005508UL))
#define GPIO_PORTB_ODR_R        (*((volatile uint32_t *)0x4000550CUL))
#define GPIO_PORTB_PUR_R        (*((volatile uint32_t *)0x40005510UL))
#define GPIO_PORTB_PDR_R        (*((volatile uint32_t *)0x40005514UL))
#define GPIO_PORTB_DEN_R        (*((volatile uint32_t *)0x4000551CUL))
#define GPIO_PORTB_LOCK_R       (*((volatile uint32_t *)0x40005520UL))
#define GPIO_PORTB_CR_R         (*((volatile uint32_t *)0x40005524UL))
#define GPIO_PORTB_AMSEL_R      (*((volatile uint32_t *)0x40005528UL))
#define GPIO_PORTB_PCTL_R       (*((volatile uint32_t *)0x4000552CUL))

/*============================================================================*
 * GPIO Port C (APB) Registers (Base: 0x40006000)
 *============================================================================*/
#define GPIO_PORTC_DATA_BITS_R  ((volatile uint32_t *)0x40006000UL)
#define GPIO_PORTC_DATA_R       (*((volatile uint32_t *)0x400063FCUL))
#define GPIO_PORTC_DIR_R        (*((volatile uint32_t *)0x40006400UL))
#define GPIO_PORTC_IS_R         (*((volatile uint32_t *)0x40006404UL))
#define GPIO_PORTC_IBE_R        (*((volatile uint32_t *)0x40006408UL))
#define GPIO_PORTC_IEV_R        (*((volatile uint32_t *)0x4000640CUL))
#define GPIO_PORTC_IM_R         (*((volatile uint32_t *)0x40006410UL))
#define GPIO_PORTC_RIS_R        (*((volatile uint32_t *)0x40006414UL))
#define GPIO_PORTC_MIS_R        (*((volatile uint32_t *)0x40006418UL))
#define GPIO_PORTC_ICR_R        (*((volatile uint32_t *)0x4000641CUL))
#define GPIO_PORTC_AFSEL_R      (*((volatile uint32_t *)0x40006420UL))
#define GPIO_PORTC_DR8R_R       (*((volatile uint32_t *)0x40006508UL))
#define GPIO_PORTC_ODR_R        (*((volatile uint32_t *)0x4000650CUL))
#define GPIO_PORTC_PUR_R        (*((volatile uint32_t *)0x40006510UL))
#define GPIO_PORTC_PDR_R        (*((volatile uint32_t *)0x40006514UL))
#define GPIO_PORTC_DEN_R        (*((volatile uint32_t *)0x4000651CUL))
#define GPIO_PORTC_LOCK_R       (*((volatile uint32_t *)0x40006520UL))
#define GPIO_PORTC_CR_R         (*((volatile uint32_t *)0x40006524UL))
#define GPIO_PORTC_AMSEL_R      (*((volatile uint32_t *)0x40006528UL))
#define GPIO_PORTC_PCTL_R       (*((volatile uint32_t *)0x4000652CUL))

/*============================================================================*
 * GPIO Port D (APB) Registers (Base: 0x40007000)
 *============================================================================*/
#define GPIO_PORTD_DATA_BITS_R  ((volatile uint32_t *)0x40007000UL)
#define GPIO_PORTD_DATA_R       (*((volatile uint32_t *)0x400073FCUL))
#define GPIO_PORTD_DIR_R        (*((volatile uint32_t *)0x40007400UL))
#define GPIO_PORTD_IS_R         (*((volatile uint32_t *)0x40007404UL))
#define GPIO_PORTD_IBE_R        (*((volatile uint32_t *)0x40007408UL))
#define GPIO_PORTD_IEV_R        (*((volatile uint32_t *)0x4000740CUL))
#define GPIO_PORTD_IM_R         (*((volatile uint32_t *)0x40007410UL))
#define GPIO_PORTD_RIS_R        (*((volatile uint32_t *)0x40007414UL))
#define GPIO_PORTD_MIS_R        (*((volatile uint32_t *)0x40007418UL))
#define GPIO_PORTD_ICR_R        (*((volatile uint32_t *)0x4000741CUL))
#define GPIO_PORTD_AFSEL_R      (*((volatile uint32_t *)0x40007420UL))
#define GPIO_PORTD_DR8R_R       (*((volatile uint32_t *)0x40007508UL))
#define GPIO_PORTD_ODR_R        (*((volatile uint32_t *)0x4000750CUL))
#define GPIO_PORTD_PUR_R        (*((volatile uint32_t *)0x40007510UL))
#define GPIO_PORTD_PDR_R        (*((volatile uint32_t *)0x40007514UL))
#define GPIO_PORTD_DEN_R        (*((volatile uint32_t *)0x4000751CUL))
#define GPIO_PORTD_LOCK_R       (*((volatile uint32_t *)0x40007520UL))
#define GPIO_PORTD_CR_R         (*((volatile uint32_t *)0x40007524UL))
#define GPIO_PORTD_AMSEL_R      (*((volatile uint32_t *)0x40007528UL))
#define GPIO_PORTD_PCTL_R       (*((volatile uint32_t *)0x4000752CUL))

/*============================================================================*
 * GPIO Port E (APB) Registers (Base: 0x40024000)
 *============================================================================*/
#define GPIO_PORTE_DATA_BITS_R  ((volatile uint32_t *)0x40024000UL)
#define GPIO_PORTE_DATA_R       (*((volatile uint32_t *)0x400243FCUL))
#define GPIO_PORTE_DIR_R        (*((volatile uint32_t *)0x40024400UL))
#define GPIO_PORTE_IS_R         (*((volatile uint32_t *)0x40024404UL))
#define GPIO_PORTE_IBE_R        (*((volatile uint32_t *)0x40024408UL))
#define GPIO_PORTE_IEV_R        (*((volatile uint32_t *)0x4002440CUL))
#define GPIO_PORTE_IM_R         (*((volatile uint32_t *)0x40024410UL))
#define GPIO_PORTE_RIS_R        (*((volatile uint32_t *)0x40024414UL))
#define GPIO_PORTE_MIS_R        (*((volatile uint32_t *)0x40024418UL))
#define GPIO_PORTE_ICR_R        (*((volatile uint32_t *)0x4002441CUL))
#define GPIO_PORTE_AFSEL_R      (*((volatile uint32_t *)0x40024420UL))
#define GPIO_PORTE_DR8R_R       (*((volatile uint32_t *)0x40024508UL))
#define GPIO_PORTE_ODR_R        (*((volatile uint32_t *)0x4002450CUL))
#define GPIO_PORTE_PUR_R        (*((volatile uint32_t *)0x40024510UL))
#define GPIO_PORTE_PDR_R        (*((volatile uint32_t *)0x40024514UL))
#define GPIO_PORTE_DEN_R        (*((volatile uint32_t *)0x4002451CUL))
#define GPIO_PORTE_LOCK_R       (*((volatile uint32_t *)0x40024520UL))
#define GPIO_PORTE_CR_R         (*((volatile uint32_t *)0x40024524UL))
#define GPIO_PORTE_AMSEL_R      (*((volatile uint32_t *)0x40024528UL))
#define GPIO_PORTE_PCTL_R       (*((volatile uint32_t *)0x4002452CUL))

/*============================================================================*
 * GPIO Port F (APB) Registers (Base: 0x40025000)
 *============================================================================*/
#define GPIO_PORTF_DATA_BITS_R  ((volatile uint32_t *)0x40025000UL)
#define GPIO_PORTF_DATA_R       (*((volatile uint32_t *)0x400253FCUL))
#define GPIO_PORTF_DIR_R        (*((volatile uint32_t *)0x40025400UL))
#define GPIO_PORTF_IS_R         (*((volatile uint32_t *)0x40025404UL))
#define GPIO_PORTF_IBE_R        (*((volatile uint32_t *)0x40025408UL))
#define GPIO_PORTF_IEV_R        (*((volatile uint32_t *)0x4002540CUL))
#define GPIO_PORTF_IM_R         (*((volatile uint32_t *)0x40025410UL))
#define GPIO_PORTF_RIS_R        (*((volatile uint32_t *)0x40025414UL))
#define GPIO_PORTF_MIS_R        (*((volatile uint32_t *)0x40025418UL))
#define GPIO_PORTF_ICR_R        (*((volatile uint32_t *)0x4002541CUL))
#define GPIO_PORTF_AFSEL_R      (*((volatile uint32_t *)0x40025420UL))
#define GPIO_PORTF_DR8R_R       (*((volatile uint32_t *)0x40025508UL))
#define GPIO_PORTF_ODR_R        (*((volatile uint32_t *)0x4002550CUL))
#define GPIO_PORTF_PUR_R        (*((volatile uint32_t *)0x40025510UL))
#define GPIO_PORTF_PDR_R        (*((volatile uint32_t *)0x40025514UL))
#define GPIO_PORTF_DEN_R        (*((volatile uint32_t *)0x4002551CUL))
#define GPIO_PORTF_LOCK_R       (*((volatile uint32_t *)0x40025520UL))
#define GPIO_PORTF_CR_R         (*((volatile uint32_t *)0x40025524UL))
#define GPIO_PORTF_AMSEL_R      (*((volatile uint32_t *)0x40025528UL))
#define GPIO_PORTF_PCTL_R       (*((volatile uint32_t *)0x4002552CUL))

/*============================================================================*
 * UART1 Registers (Base: 0x4000D000)
 *============================================================================*/
#define UART1_DR_R              (*((volatile uint32_t *)0x4000D000UL))
#define UART1_RSR_R             (*((volatile uint32_t *)0x4000D004UL))
#define UART1_ECR_R             (*((volatile uint32_t *)0x4000D004UL))
#define UART1_FR_R              (*((volatile uint32_t *)0x4000D018UL))
#define UART1_IBRD_R            (*((volatile uint32_t *)0x4000D024UL))
#define UART1_FBRD_R            (*((volatile uint32_t *)0x4000D028UL))
#define UART1_LCRH_R            (*((volatile uint32_t *)0x4000D02CUL))
#define UART1_CTL_R             (*((volatile uint32_t *)0x4000D030UL))
#define UART1_IFLS_R            (*((volatile uint32_t *)0x4000D034UL))
#define UART1_IM_R              (*((volatile uint32_t *)0x4000D038UL))
#define UART1_RIS_R             (*((volatile uint32_t *)0x4000D03CUL))
#define UART1_MIS_R             (*((volatile uint32_t *)0x4000D040UL))
#define UART1_ICR_R             (*((volatile uint32_t *)0x4000D044UL))
#define UART1_CC_R              (*((volatile uint32_t *)0x4000DFC8UL))

/*============================================================================*
 * ADC0 Registers (Base: 0x40038000)
 *============================================================================*/
#define ADC0_ACTSS_R            (*((volatile uint32_t *)0x40038000UL))
#define ADC0_RIS_R              (*((volatile uint32_t *)0x40038004UL))
#define ADC0_IM_R               (*((volatile uint32_t *)0x40038008UL))
#define ADC0_ISC_R              (*((volatile uint32_t *)0x4003800CUL))
#define ADC0_OSTAT_R            (*((volatile uint32_t *)0x40038010UL))
#define ADC0_EMUX_R             (*((volatile uint32_t *)0x40038014UL))
#define ADC0_USTAT_R            (*((volatile uint32_t *)0x40038018UL))
#define ADC0_SSPRI_R            (*((volatile uint32_t *)0x40038020UL))
#define ADC0_SPC_R              (*((volatile uint32_t *)0x40038024UL))
#define ADC0_PSSI_R             (*((volatile uint32_t *)0x40038028UL))
#define ADC0_SAC_R              (*((volatile uint32_t *)0x40038030UL))
#define ADC0_CTL_R              (*((volatile uint32_t *)0x40038038UL))
#define ADC0_SSMUX3_R           (*((volatile uint32_t *)0x400380A0UL))
#define ADC0_SSCTL3_R           (*((volatile uint32_t *)0x400380A4UL))
#define ADC0_SSFIFO3_R          (*((volatile uint32_t *)0x400380A8UL))
#define ADC0_SSFSTAT3_R         (*((volatile uint32_t *)0x400380ACUL))
#define ADC0_PC_R               (*((volatile uint32_t *)0x40038FC4UL))
#define ADC0_CC_R               (*((volatile uint32_t *)0x40038FC8UL))

/*============================================================================*
 * Cortex-M4 SysTick & NVIC Registers (Base: 0xE000E000)
 *============================================================================*/
#define NVIC_ST_CTRL_R          (*((volatile uint32_t *)0xE000E010UL))
#define NVIC_ST_RELOAD_R        (*((volatile uint32_t *)0xE000E014UL))
#define NVIC_ST_CURRENT_R       (*((volatile uint32_t *)0xE000E018UL))
#define NVIC_EN0_R              (*((volatile uint32_t *)0xE000E100UL))
#define NVIC_EN1_R              (*((volatile uint32_t *)0xE000E104UL))
#define NVIC_EN2_R              (*((volatile uint32_t *)0xE000E108UL))
#define NVIC_EN3_R              (*((volatile uint32_t *)0xE000E10CUL))
#define NVIC_EN4_R              (*((volatile uint32_t *)0xE000E110UL))
#define NVIC_DIS0_R             (*((volatile uint32_t *)0xE000E180UL))
#define NVIC_PRI0_R             (*((volatile uint32_t *)0xE000E400UL))
#define NVIC_PRI1_R             (*((volatile uint32_t *)0xE000E404UL))
#define NVIC_CPAC_R             (*((volatile uint32_t *)0xE000ED88UL))

#endif /* HOST_TEST */

/*============================================================================*
 * Common Bit-Field Constants
 *============================================================================*/
#define GPIO_LOCK_KEY           0x4C4F434BUL

/* UART Flag Register (UARTFR) bits */
#define UART_FR_TXFE            0x00000080UL
#define UART_FR_RXFF            0x00000040UL
#define UART_FR_TXFF            0x00000020UL
#define UART_FR_RXFE            0x00000010UL
#define UART_FR_BUSY            0x00000008UL

/* UART Line Control Register (UARTLCRH) bits */
#define UART_LCRH_WLEN_8        0x00000060UL
#define UART_LCRH_FEN           0x00000010UL

/* UART Control Register (UARTCTL) bits */
#define UART_CTL_RXE            0x00000200UL
#define UART_CTL_TXE            0x00000100UL
#define UART_CTL_LBE            0x00000080UL
#define UART_CTL_UARTEN         0x00000001UL

/* UART Interrupt Mask / Clear Register bits */
#define UART_IM_RXIM            0x00000010UL
#define UART_ICR_RXIC           0x00000010UL

#endif /* TM4C123GH6PM_H_ */
