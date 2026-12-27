/******************************************************************************
 * File: lm35.c
 * Module: LM35 HAL (Temperature Sensor)
 * Description: Reads 16 ADC samples on PE3 (AIN0) and converts to 0.1 °C units
 ******************************************************************************/

#include "lm35.h"
#include "adc.h"

void LM35_Init(void)
{
    ADC_Init(LM35_ADC_CHANNEL);
}

int16_t LM35_ReadTenths(void)
{
    uint32_t sum = 0UL;
    uint8_t i;

    for (i = 0U; i < LM35_SAMPLES; i++)
    {
        sum += (uint32_t)ADC_Read();
    }

    return (int16_t)ADC_ToMillivolts((uint16_t)(sum / LM35_SAMPLES));
}
