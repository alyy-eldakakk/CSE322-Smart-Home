/******************************************************************************
 * File: adc.c
 * Module: ADC (Analog to Digital Converter) — MCAL
 * Description: Source file for TM4C123GH6PM ADC0 SS3 Driver (PE3 / AIN0)
 ******************************************************************************/

#include "adc.h"
#include "tm4c123gh6pm.h"

void ADC_Init(uint8_t channel)
{
    volatile uint32_t delay;

    /* 1. Enable ADC0 clock */
    SYSCTL_RCGCADC_R |= 0x01UL;
    delay = SYSCTL_RCGCADC_R;
    delay = SYSCTL_RCGCADC_R;

    /* 2. Enable GPIO Port E clock (PE3 = AIN0) */
    SYSCTL_RCGCGPIO_R |= 0x10UL;
    delay = SYSCTL_RCGCGPIO_R;
    delay = SYSCTL_RCGCGPIO_R;
    (void)delay;

    /* 3. Configure PE3 as analog input */
    GPIO_PORTE_DIR_R &= ~0x08UL;        /* PE3 input */
    GPIO_PORTE_AFSEL_R |= 0x08UL;       /* Enable alternate function */
    GPIO_PORTE_DEN_R &= ~0x08UL;        /* Disable digital buffer */
    GPIO_PORTE_AMSEL_R |= 0x08UL;       /* Enable analog isolation circuit */

    /* 4. Configure ADC0 Sample Sequencer 3 (1 sample, software trigger) */
    ADC0_ACTSS_R &= ~0x08UL;            /* Disable SS3 during configuration */
    ADC0_EMUX_R &= ~0xF000UL;           /* Software trigger for SS3 */
    ADC0_SSMUX3_R = (channel & 0x0FUL); /* Select analog input channel */
    ADC0_SSCTL3_R = 0x06UL;             /* END0 | IE0 (single sample, set RIS) */
    ADC0_SAC_R = 0x00UL;                /* Hardware averaging disabled */
    ADC0_CTL_R &= ~0x01UL;              /* Internal 3.3 V reference */
    ADC0_ACTSS_R |= 0x08UL;             /* Enable SS3 */
}

uint16_t ADC_Read(void)
{
    uint16_t result;
    volatile uint32_t delay;

    ADC0_PSSI_R = 0x08UL;                       /* Start SS3 conversion */
    while ((ADC0_RIS_R & 0x08UL) == 0UL)        /* Wait for completion */
    {
    }
    result = (uint16_t)(ADC0_SSFIFO3_R & 0xFFFUL);
    ADC0_ISC_R = 0x08UL;                        /* Clear completion flag */

    for (delay = 0; delay < 10UL; delay++)
    {
    }

    return result;
}

uint32_t ADC_ToMillivolts(uint16_t adcValue)
{
    return ((uint32_t)adcValue * 3300UL) / 4095UL;
}
