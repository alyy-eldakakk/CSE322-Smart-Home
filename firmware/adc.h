/******************************************************************************
 * File: adc.h
 * Module: ADC (Analog to Digital Converter) — MCAL
 * Description: Header file for TM4C123GH6PM 12-bit ADC0 SS3 Driver
 ******************************************************************************/

#ifndef ADC_H_
#define ADC_H_

#include <stdint.h>

#define ADC_MODULE_0        0
#define ADC_MODULE_1        1

#define ADC_SS0             0
#define ADC_SS1             1
#define ADC_SS2             2
#define ADC_SS3             3

/* PE3 = AIN0 (channel 0) */
#define ADC_CHANNEL_0       0
#define ADC_CHANNEL_1       1
#define ADC_CHANNEL_2       2
#define ADC_CHANNEL_3       3
#define ADC_CHANNEL_4       4
#define ADC_CHANNEL_5       5
#define ADC_CHANNEL_6       6
#define ADC_CHANNEL_7       7
#define ADC_CHANNEL_8       8
#define ADC_CHANNEL_9       9
#define ADC_CHANNEL_10      10
#define ADC_CHANNEL_11      11

#define ADC_MAX_VALUE       4095

/* Initializes ADC0 Sequencer 3 for single-ended software-triggered sampling */
void ADC_Init(uint8_t channel);

/* Triggers SS3 conversion and returns 12-bit raw value (0..4095) */
uint16_t ADC_Read(void);

/* Converts 12-bit ADC count to millivolts (0..3300 mV, 3.3 V reference) */
uint32_t ADC_ToMillivolts(uint16_t adcValue);

#endif /* ADC_H_ */
