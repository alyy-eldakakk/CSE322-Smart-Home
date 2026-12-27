/******************************************************************************
 * File: lm35.h
 * Module: LM35 HAL (Temperature Sensor)
 * Description: LM35 OUT on PE3 (AIN0), 10 mV per degree Celsius
 ******************************************************************************/

#ifndef LM35_H_
#define LM35_H_

#include <stdint.h>

#define LM35_ADC_CHANNEL    0U      /* PE3 = AIN0 */
#define LM35_SAMPLES        16U     /* 16-sample oversampling average */

/* Initializes ADC0 SS3 on PE3 (AIN0) */
void LM35_Init(void);

/*
 * Returns temperature in tenths of °C (e.g., 275 -> 27.5 °C).
 * Because LM35 outputs 10 mV/°C, 1 mV == 0.1 °C (millivolts == tenths of °C).
 */
int16_t LM35_ReadTenths(void);

#endif /* LM35_H_ */
