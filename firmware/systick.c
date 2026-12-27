/******************************************************************************
 * File: systick.c
 * Module: SysTick (System Timer) — MCAL
 * Description: 1 ms interrupt time base + 1-second periodic flag
 ******************************************************************************/

#include "systick.h"
#include "tm4c123gh6pm.h"

static volatile uint32_t msTicks = 0;
static volatile uint8_t secondFlag = 0;

void SysTick_Init(void)
{
    msTicks = 0;
    secondFlag = 0;

    NVIC_ST_CTRL_R = 0UL;                           /* Disable during setup */
    NVIC_ST_RELOAD_R = SYSTICK_RELOAD_1MS - 1UL;    /* 15999 -> 1 ms period */
    NVIC_ST_CURRENT_R = 0UL;                        /* Clear counter + flag */
    NVIC_ST_CTRL_R = 0x07UL;                        /* ENABLE | TICKINT | CLK_SRC */
}

void SystickHandler(void)
{
    uint32_t t = msTicks + 1UL;
    msTicks = t;
    if ((t % 1000UL) == 0UL)
    {
        secondFlag = 1U;
    }
}

uint32_t Millis(void)
{
    return msTicks;
}

uint8_t SysTick_SecondElapsed(void)
{
    if (secondFlag != 0U)
    {
        secondFlag = 0U;
        return 1U;
    }
    return 0U;
}
