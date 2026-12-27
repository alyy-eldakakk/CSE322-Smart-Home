/******************************************************************************
 * File: door.c
 * Module: Door HAL (Magnetic Reed Switch)
 * Description: Edge interrupt on PA4 + race-safe 50 ms debounce in main loop
 ******************************************************************************/

#include "door.h"
#include "dio.h"
#include "systick.h"
#include "tm4c123gh6pm.h"

#define PA4_BIT     (1UL << 4)

static volatile uint8_t edgeSeen = 0U;
static volatile uint32_t lastEdgeMs = 0UL;
static uint8_t stableState = DOOR_CLOSED;

void Door_Init(void)
{
    edgeSeen = 0U;
    lastEdgeMs = 0UL;

    DIO_Init(DOOR_PORT, DOOR_PIN, INPUT);
    DIO_SetPUR(DOOR_PORT, DOOR_PIN, ENABLE);

    /* Configure PA4 for interrupt on both rising and falling edges */
    GPIO_PORTA_IS_R &= ~PA4_BIT;    /* Edge-sensitive */
    GPIO_PORTA_IBE_R |= PA4_BIT;    /* Both edges */
    GPIO_PORTA_ICR_R = PA4_BIT;     /* Clear any prior latch */
    GPIO_PORTA_IM_R |= PA4_BIT;     /* Unmask PA4 interrupt */
    NVIC_EN0_R |= (1UL << 0);       /* Enable GPIO Port A (IRQ 0) in NVIC */

    stableState = DIO_ReadPin(DOOR_PORT, DOOR_PIN);
}

void GPIOPortA_Handler(void)
{
    GPIO_PORTA_ICR_R = PA4_BIT;     /* Acknowledge interrupt */
    lastEdgeMs = Millis();
    edgeSeen = 1U;
}

uint8_t Door_Update(uint32_t nowMs)
{
    if (edgeSeen != 0U)
    {
        /* Signed delta safely handles both timer wrap-around and any ISR
         * firing between Millis() evaluation in main() and this check. */
        int32_t elapsed = (int32_t)(nowMs - lastEdgeMs);
        if (elapsed >= (int32_t)DOOR_DEBOUNCE_MS)
        {
            uint8_t raw;
            edgeSeen = 0U;
            raw = DIO_ReadPin(DOOR_PORT, DOOR_PIN);
            if (raw != stableState)
            {
                stableState = raw;
                return 1U;
            }
        }
    }
    return 0U;
}

uint8_t Door_GetState(void)
{
    return (stableState != 0U) ? DOOR_OPEN : DOOR_CLOSED;
}
