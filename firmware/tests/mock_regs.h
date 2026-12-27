/******************************************************************************
 * File: tests/mock_regs.h
 * Description: Mock TM4C123GH6PM registers for host-side unit testing
 ******************************************************************************/

#ifndef MOCK_REGS_H_
#define MOCK_REGS_H_

#include <stdint.h>

extern volatile uint32_t MOCK_SYSCTL_RCGCGPIO_R;
extern volatile uint32_t MOCK_SYSCTL_RCGCUART_R;
extern volatile uint32_t MOCK_SYSCTL_RCGCADC_R;

#define SYSCTL_RCGCGPIO_R   MOCK_SYSCTL_RCGCGPIO_R
#define SYSCTL_RCGCUART_R   MOCK_SYSCTL_RCGCUART_R
#define SYSCTL_RCGCADC_R    MOCK_SYSCTL_RCGCADC_R

#define DECLARE_MOCK_GPIO_PORT(P) \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_DATA_R;  \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_DIR_R;   \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_IS_R;    \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_IBE_R;   \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_IEV_R;   \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_IM_R;    \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_RIS_R;   \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_MIS_R;   \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_ICR_R;   \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_AFSEL_R; \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_DR8R_R;  \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_ODR_R;   \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_PUR_R;   \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_PDR_R;   \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_DEN_R;   \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_LOCK_R;  \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_CR_R;    \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_AMSEL_R; \
    extern volatile uint32_t MOCK_GPIO_PORT##P##_PCTL_R

DECLARE_MOCK_GPIO_PORT(A);
DECLARE_MOCK_GPIO_PORT(B);
DECLARE_MOCK_GPIO_PORT(C);
DECLARE_MOCK_GPIO_PORT(D);
DECLARE_MOCK_GPIO_PORT(E);
DECLARE_MOCK_GPIO_PORT(F);

#define GPIO_PORTA_DATA_R   MOCK_GPIO_PORTA_DATA_R
#define GPIO_PORTA_DIR_R    MOCK_GPIO_PORTA_DIR_R
#define GPIO_PORTA_IS_R     MOCK_GPIO_PORTA_IS_R
#define GPIO_PORTA_IBE_R    MOCK_GPIO_PORTA_IBE_R
#define GPIO_PORTA_IEV_R    MOCK_GPIO_PORTA_IEV_R
#define GPIO_PORTA_IM_R     MOCK_GPIO_PORTA_IM_R
#define GPIO_PORTA_RIS_R    MOCK_GPIO_PORTA_RIS_R
#define GPIO_PORTA_MIS_R    MOCK_GPIO_PORTA_MIS_R
#define GPIO_PORTA_ICR_R    MOCK_GPIO_PORTA_ICR_R
#define GPIO_PORTA_AFSEL_R  MOCK_GPIO_PORTA_AFSEL_R
#define GPIO_PORTA_DR8R_R   MOCK_GPIO_PORTA_DR8R_R
#define GPIO_PORTA_ODR_R    MOCK_GPIO_PORTA_ODR_R
#define GPIO_PORTA_PUR_R    MOCK_GPIO_PORTA_PUR_R
#define GPIO_PORTA_PDR_R    MOCK_GPIO_PORTA_PDR_R
#define GPIO_PORTA_DEN_R    MOCK_GPIO_PORTA_DEN_R
#define GPIO_PORTA_LOCK_R   MOCK_GPIO_PORTA_LOCK_R
#define GPIO_PORTA_CR_R     MOCK_GPIO_PORTA_CR_R
#define GPIO_PORTA_AMSEL_R  MOCK_GPIO_PORTA_AMSEL_R
#define GPIO_PORTA_PCTL_R   MOCK_GPIO_PORTA_PCTL_R

#define GPIO_PORTB_DATA_R   MOCK_GPIO_PORTB_DATA_R
#define GPIO_PORTB_DIR_R    MOCK_GPIO_PORTB_DIR_R
#define GPIO_PORTB_AFSEL_R  MOCK_GPIO_PORTB_AFSEL_R
#define GPIO_PORTB_DR8R_R   MOCK_GPIO_PORTB_DR8R_R
#define GPIO_PORTB_ODR_R    MOCK_GPIO_PORTB_ODR_R
#define GPIO_PORTB_PUR_R    MOCK_GPIO_PORTB_PUR_R
#define GPIO_PORTB_PDR_R    MOCK_GPIO_PORTB_PDR_R
#define GPIO_PORTB_DEN_R    MOCK_GPIO_PORTB_DEN_R
#define GPIO_PORTB_LOCK_R   MOCK_GPIO_PORTB_LOCK_R
#define GPIO_PORTB_CR_R     MOCK_GPIO_PORTB_CR_R
#define GPIO_PORTB_AMSEL_R  MOCK_GPIO_PORTB_AMSEL_R
#define GPIO_PORTB_PCTL_R   MOCK_GPIO_PORTB_PCTL_R

#define GPIO_PORTC_DATA_R   MOCK_GPIO_PORTC_DATA_R
#define GPIO_PORTC_DIR_R    MOCK_GPIO_PORTC_DIR_R
#define GPIO_PORTC_AFSEL_R  MOCK_GPIO_PORTC_AFSEL_R
#define GPIO_PORTC_DR8R_R   MOCK_GPIO_PORTC_DR8R_R
#define GPIO_PORTC_ODR_R    MOCK_GPIO_PORTC_ODR_R
#define GPIO_PORTC_PUR_R    MOCK_GPIO_PORTC_PUR_R
#define GPIO_PORTC_PDR_R    MOCK_GPIO_PORTC_PDR_R
#define GPIO_PORTC_DEN_R    MOCK_GPIO_PORTC_DEN_R
#define GPIO_PORTC_LOCK_R   MOCK_GPIO_PORTC_LOCK_R
#define GPIO_PORTC_CR_R     MOCK_GPIO_PORTC_CR_R
#define GPIO_PORTC_AMSEL_R  MOCK_GPIO_PORTC_AMSEL_R

#define GPIO_PORTD_DATA_R   MOCK_GPIO_PORTD_DATA_R
#define GPIO_PORTD_DIR_R    MOCK_GPIO_PORTD_DIR_R
#define GPIO_PORTD_AFSEL_R  MOCK_GPIO_PORTD_AFSEL_R
#define GPIO_PORTD_DR8R_R   MOCK_GPIO_PORTD_DR8R_R
#define GPIO_PORTD_ODR_R    MOCK_GPIO_PORTD_ODR_R
#define GPIO_PORTD_PUR_R    MOCK_GPIO_PORTD_PUR_R
#define GPIO_PORTD_PDR_R    MOCK_GPIO_PORTD_PDR_R
#define GPIO_PORTD_DEN_R    MOCK_GPIO_PORTD_DEN_R
#define GPIO_PORTD_LOCK_R   MOCK_GPIO_PORTD_LOCK_R
#define GPIO_PORTD_CR_R     MOCK_GPIO_PORTD_CR_R
#define GPIO_PORTD_AMSEL_R  MOCK_GPIO_PORTD_AMSEL_R

#define GPIO_PORTE_DATA_R   MOCK_GPIO_PORTE_DATA_R
#define GPIO_PORTE_DIR_R    MOCK_GPIO_PORTE_DIR_R
#define GPIO_PORTE_AFSEL_R  MOCK_GPIO_PORTE_AFSEL_R
#define GPIO_PORTE_DR8R_R   MOCK_GPIO_PORTE_DR8R_R
#define GPIO_PORTE_ODR_R    MOCK_GPIO_PORTE_ODR_R
#define GPIO_PORTE_PUR_R    MOCK_GPIO_PORTE_PUR_R
#define GPIO_PORTE_PDR_R    MOCK_GPIO_PORTE_PDR_R
#define GPIO_PORTE_DEN_R    MOCK_GPIO_PORTE_DEN_R
#define GPIO_PORTE_LOCK_R   MOCK_GPIO_PORTE_LOCK_R
#define GPIO_PORTE_CR_R     MOCK_GPIO_PORTE_CR_R
#define GPIO_PORTE_AMSEL_R  MOCK_GPIO_PORTE_AMSEL_R

#define GPIO_PORTF_DATA_R   MOCK_GPIO_PORTF_DATA_R
#define GPIO_PORTF_DIR_R    MOCK_GPIO_PORTF_DIR_R
#define GPIO_PORTF_AFSEL_R  MOCK_GPIO_PORTF_AFSEL_R
#define GPIO_PORTF_DR8R_R   MOCK_GPIO_PORTF_DR8R_R
#define GPIO_PORTF_ODR_R    MOCK_GPIO_PORTF_ODR_R
#define GPIO_PORTF_PUR_R    MOCK_GPIO_PORTF_PUR_R
#define GPIO_PORTF_PDR_R    MOCK_GPIO_PORTF_PDR_R
#define GPIO_PORTF_DEN_R    MOCK_GPIO_PORTF_DEN_R
#define GPIO_PORTF_LOCK_R   MOCK_GPIO_PORTF_LOCK_R
#define GPIO_PORTF_CR_R     MOCK_GPIO_PORTF_CR_R
#define GPIO_PORTF_AMSEL_R  MOCK_GPIO_PORTF_AMSEL_R

extern volatile uint32_t MOCK_UART1_DR_R;
extern volatile uint32_t MOCK_UART1_IBRD_R;
extern volatile uint32_t MOCK_UART1_FBRD_R;
extern volatile uint32_t MOCK_UART1_LCRH_R;
extern volatile uint32_t MOCK_UART1_CTL_R;
extern volatile uint32_t MOCK_UART1_IM_R;
extern volatile uint32_t MOCK_UART1_ICR_R;

volatile uint32_t *Mock_UART1_AccessFR(void);

#define UART1_DR_R          MOCK_UART1_DR_R
#define UART1_FR_R          (*Mock_UART1_AccessFR())
#define UART1_IBRD_R        MOCK_UART1_IBRD_R
#define UART1_FBRD_R        MOCK_UART1_FBRD_R
#define UART1_LCRH_R        MOCK_UART1_LCRH_R
#define UART1_CTL_R         MOCK_UART1_CTL_R
#define UART1_IM_R          MOCK_UART1_IM_R
#define UART1_ICR_R         MOCK_UART1_ICR_R

extern volatile uint32_t MOCK_ADC0_ACTSS_R;
extern volatile uint32_t MOCK_ADC0_RIS_R;
extern volatile uint32_t MOCK_ADC0_ISC_R;
extern volatile uint32_t MOCK_ADC0_EMUX_R;
extern volatile uint32_t MOCK_ADC0_PSSI_R;
extern volatile uint32_t MOCK_ADC0_SAC_R;
extern volatile uint32_t MOCK_ADC0_CTL_R;
extern volatile uint32_t MOCK_ADC0_SSMUX3_R;
extern volatile uint32_t MOCK_ADC0_SSCTL3_R;
extern volatile uint32_t MOCK_ADC0_SSFIFO3_R;

#define ADC0_ACTSS_R        MOCK_ADC0_ACTSS_R
#define ADC0_RIS_R          MOCK_ADC0_RIS_R
#define ADC0_ISC_R          MOCK_ADC0_ISC_R
#define ADC0_EMUX_R         MOCK_ADC0_EMUX_R
#define ADC0_PSSI_R         MOCK_ADC0_PSSI_R
#define ADC0_SAC_R          MOCK_ADC0_SAC_R
#define ADC0_CTL_R          MOCK_ADC0_CTL_R
#define ADC0_SSMUX3_R       MOCK_ADC0_SSMUX3_R
#define ADC0_SSCTL3_R       MOCK_ADC0_SSCTL3_R
#define ADC0_SSFIFO3_R      MOCK_ADC0_SSFIFO3_R

extern volatile uint32_t MOCK_NVIC_ST_CTRL_R;
extern volatile uint32_t MOCK_NVIC_ST_RELOAD_R;
extern volatile uint32_t MOCK_NVIC_ST_CURRENT_R;
extern volatile uint32_t MOCK_NVIC_EN0_R;

#define NVIC_ST_CTRL_R      MOCK_NVIC_ST_CTRL_R
#define NVIC_ST_RELOAD_R    MOCK_NVIC_ST_RELOAD_R
#define NVIC_ST_CURRENT_R   MOCK_NVIC_ST_CURRENT_R
#define NVIC_EN0_R          MOCK_NVIC_EN0_R

#endif /* MOCK_REGS_H_ */
