/******************************************************************************
 * File: dio.c
 * Module: DIO (Digital Input/Output) — MCAL
 * Description: Source file for TM4C123GH6PM GPIO Driver (Register Level)
 ******************************************************************************/

#include "dio.h"
#include "tm4c123gh6pm.h"

/* Helper macros to get register address based on port (0-5) */
#ifndef HOST_TEST
#define GET_GPIO_DATA_BITS(port) ((port) == 0 ? GPIO_PORTA_DATA_BITS_R : \
                                  (port) == 1 ? GPIO_PORTB_DATA_BITS_R : \
                                  (port) == 2 ? GPIO_PORTC_DATA_BITS_R : \
                                  (port) == 3 ? GPIO_PORTD_DATA_BITS_R : \
                                  (port) == 4 ? GPIO_PORTE_DATA_BITS_R : \
                                  GPIO_PORTF_DATA_BITS_R)
#endif

#define GET_GPIO_DATA(port)   ((port) == 0 ? &GPIO_PORTA_DATA_R : \
                               (port) == 1 ? &GPIO_PORTB_DATA_R : \
                               (port) == 2 ? &GPIO_PORTC_DATA_R : \
                               (port) == 3 ? &GPIO_PORTD_DATA_R : \
                               (port) == 4 ? &GPIO_PORTE_DATA_R : \
                               &GPIO_PORTF_DATA_R)

#define GET_GPIO_DIR(port)    ((port) == 0 ? &GPIO_PORTA_DIR_R : \
                               (port) == 1 ? &GPIO_PORTB_DIR_R : \
                               (port) == 2 ? &GPIO_PORTC_DIR_R : \
                               (port) == 3 ? &GPIO_PORTD_DIR_R : \
                               (port) == 4 ? &GPIO_PORTE_DIR_R : \
                               &GPIO_PORTF_DIR_R)

#define GET_GPIO_DEN(port)    ((port) == 0 ? &GPIO_PORTA_DEN_R : \
                               (port) == 1 ? &GPIO_PORTB_DEN_R : \
                               (port) == 2 ? &GPIO_PORTC_DEN_R : \
                               (port) == 3 ? &GPIO_PORTD_DEN_R : \
                               (port) == 4 ? &GPIO_PORTE_DEN_R : \
                               &GPIO_PORTF_DEN_R)

#define GET_GPIO_AFSEL(port)  ((port) == 0 ? &GPIO_PORTA_AFSEL_R : \
                               (port) == 1 ? &GPIO_PORTB_AFSEL_R : \
                               (port) == 2 ? &GPIO_PORTC_AFSEL_R : \
                               (port) == 3 ? &GPIO_PORTD_AFSEL_R : \
                               (port) == 4 ? &GPIO_PORTE_AFSEL_R : \
                               &GPIO_PORTF_AFSEL_R)

#define GET_GPIO_AMSEL(port)  ((port) == 0 ? &GPIO_PORTA_AMSEL_R : \
                               (port) == 1 ? &GPIO_PORTB_AMSEL_R : \
                               (port) == 2 ? &GPIO_PORTC_AMSEL_R : \
                               (port) == 3 ? &GPIO_PORTD_AMSEL_R : \
                               (port) == 4 ? &GPIO_PORTE_AMSEL_R : \
                               &GPIO_PORTF_AMSEL_R)

#define GET_GPIO_DR8R(port)   ((port) == 0 ? &GPIO_PORTA_DR8R_R : \
                               (port) == 1 ? &GPIO_PORTB_DR8R_R : \
                               (port) == 2 ? &GPIO_PORTC_DR8R_R : \
                               (port) == 3 ? &GPIO_PORTD_DR8R_R : \
                               (port) == 4 ? &GPIO_PORTE_DR8R_R : \
                               &GPIO_PORTF_DR8R_R)

#define GET_GPIO_ODR(port)    ((port) == 0 ? &GPIO_PORTA_ODR_R : \
                               (port) == 1 ? &GPIO_PORTB_ODR_R : \
                               (port) == 2 ? &GPIO_PORTC_ODR_R : \
                               (port) == 3 ? &GPIO_PORTD_ODR_R : \
                               (port) == 4 ? &GPIO_PORTE_ODR_R : \
                               &GPIO_PORTF_ODR_R)

#define GET_GPIO_PUR(port)    ((port) == 0 ? &GPIO_PORTA_PUR_R : \
                               (port) == 1 ? &GPIO_PORTB_PUR_R : \
                               (port) == 2 ? &GPIO_PORTC_PUR_R : \
                               (port) == 3 ? &GPIO_PORTD_PUR_R : \
                               (port) == 4 ? &GPIO_PORTE_PUR_R : \
                               &GPIO_PORTF_PUR_R)

#define GET_GPIO_PDR(port)    ((port) == 0 ? &GPIO_PORTA_PDR_R : \
                               (port) == 1 ? &GPIO_PORTB_PDR_R : \
                               (port) == 2 ? &GPIO_PORTC_PDR_R : \
                               (port) == 3 ? &GPIO_PORTD_PDR_R : \
                               (port) == 4 ? &GPIO_PORTE_PDR_R : \
                               &GPIO_PORTF_PDR_R)

#define GET_GPIO_LOCK(port)   ((port) == 0 ? &GPIO_PORTA_LOCK_R : \
                               (port) == 1 ? &GPIO_PORTB_LOCK_R : \
                               (port) == 2 ? &GPIO_PORTC_LOCK_R : \
                               (port) == 3 ? &GPIO_PORTD_LOCK_R : \
                               (port) == 4 ? &GPIO_PORTE_LOCK_R : \
                               &GPIO_PORTF_LOCK_R)

#define GET_GPIO_CR(port)     ((port) == 0 ? &GPIO_PORTA_CR_R : \
                               (port) == 1 ? &GPIO_PORTB_CR_R : \
                               (port) == 2 ? &GPIO_PORTC_CR_R : \
                               (port) == 3 ? &GPIO_PORTD_CR_R : \
                               (port) == 4 ? &GPIO_PORTE_CR_R : \
                               &GPIO_PORTF_CR_R)

void DIO_Init(uint8_t port, uint8_t pin, uint8_t direction)
{
    volatile uint32_t delay;
    uint32_t mask = (1UL << pin);

    SYSCTL_RCGCGPIO_R |= (1UL << port); /* Enable clock for port */
    delay = SYSCTL_RCGCGPIO_R;          /* Dummy read for clock stabilization */
    delay = SYSCTL_RCGCGPIO_R;
    (void)delay;

    /* Unlock port (required for PD7, PF0; harmless on others) */
    *GET_GPIO_LOCK(port) = GPIO_LOCK_KEY;
    *GET_GPIO_CR(port) |= mask;

    /* Plain digital GPIO: disable alternate function, analog mode, and open-drain */
    *GET_GPIO_AFSEL(port) &= ~mask;
    *GET_GPIO_AMSEL(port) &= ~mask;
    *GET_GPIO_ODR(port) &= ~mask;

    /* Set direction */
    if (direction == OUTPUT)
    {
        *GET_GPIO_DIR(port) |= mask;
    }
    else
    {
        *GET_GPIO_DIR(port) &= ~mask;
    }

    /* Enable digital buffer and re-lock */
    *GET_GPIO_DEN(port) |= mask;
    *GET_GPIO_LOCK(port) = 0;
}

void DIO_WritePin(uint8_t port, uint8_t pin, uint8_t value)
{
    uint32_t mask = (1UL << pin);
#ifndef HOST_TEST
    GET_GPIO_DATA_BITS(port)[mask] = (value != LOW) ? mask : 0UL;
#else
    if (value != LOW)
    {
        *GET_GPIO_DATA(port) |= mask;
    }
    else
    {
        *GET_GPIO_DATA(port) &= ~mask;
    }
#endif
}

uint8_t DIO_ReadPin(uint8_t port, uint8_t pin)
{
    uint32_t mask = (1UL << pin);
#ifndef HOST_TEST
    return (GET_GPIO_DATA_BITS(port)[mask] != 0UL) ? HIGH : LOW;
#else
    return ((*GET_GPIO_DATA(port) & mask) != 0UL) ? HIGH : LOW;
#endif
}

void DIO_TogglePin(uint8_t port, uint8_t pin)
{
    uint32_t mask = (1UL << pin);
#ifndef HOST_TEST
    uint32_t cur = GET_GPIO_DATA_BITS(port)[mask];
    GET_GPIO_DATA_BITS(port)[mask] = cur ^ mask;
#else
    *GET_GPIO_DATA(port) ^= mask;
#endif
}

void DIO_SetPUR(uint8_t port, uint8_t pin, uint8_t enable)
{
    if (enable)
    {
        *GET_GPIO_PUR(port) |= (1UL << pin);
    }
    else
    {
        *GET_GPIO_PUR(port) &= ~(1UL << pin);
    }
}

void DIO_SetPDR(uint8_t port, uint8_t pin, uint8_t enable)
{
    if (enable)
    {
        *GET_GPIO_PDR(port) |= (1UL << pin);
    }
    else
    {
        *GET_GPIO_PDR(port) &= ~(1UL << pin);
    }
}

void DIO_SetODR(uint8_t port, uint8_t pin, uint8_t enable)
{
    uint32_t mask = (1UL << pin);

    if (enable != DISABLE)
    {
        *GET_GPIO_DR8R(port) |= mask;
        *GET_GPIO_ODR(port) |= mask;
    }
    else
    {
        *GET_GPIO_ODR(port) &= ~mask;
    }
}
