/******************************************************************************
 * File: uart1.c
 * Module: UART1 (Universal Asynchronous Receiver/Transmitter) — MCAL
 * Description: Register-level UART1 driver with interrupt-driven RX ring buffer
 *
 * Baud Rate Calculation (16 MHz PIOSC/SysClk, HSE=0 -> /16):
 *   BRD  = 16,000,000 / (16 * 9600) = 104.166667
 *   IBRD = 104
 *   FBRD = integer(0.166667 * 64 + 0.5) = 11
 *   Actual baud = 16,000,000 / (16 * (104 + 11/64)) = 9599.52 (error: 0.005%)
 ******************************************************************************/

#include "uart1.h"
#include "tm4c123gh6pm.h"

static volatile char rxBuffer[UART1_RX_BUFFER_SIZE];
static volatile uint8_t rxHead = 0;
static volatile uint8_t rxTail = 0;

void UART1_Init(void)
{
    volatile uint32_t delay;

    rxHead = 0;
    rxTail = 0;

    /* 1. Enable clocks for UART1 (bit 1) and GPIO Port B (bit 1) */
    SYSCTL_RCGCUART_R |= 0x02UL;
    delay = SYSCTL_RCGCUART_R;
    SYSCTL_RCGCGPIO_R |= 0x02UL;
    delay = SYSCTL_RCGCGPIO_R;
    (void)delay;

    /* 2. Disable UART1 during configuration */
    UART1_CTL_R &= ~UART_CTL_UARTEN;

    /* 3. Set baud rate to 9600 */
    UART1_IBRD_R = 104UL;
    UART1_FBRD_R = 11UL;

    /* 4. 8-bit word length, no parity, 1 stop bit, FIFOs disabled (1 IRQ/byte) */
    UART1_LCRH_R = UART_LCRH_WLEN_8;

    /* 5. Configure PB0 (U1Rx) and PB1 (U1Tx) */
    GPIO_PORTB_AFSEL_R |= 0x03UL;
    GPIO_PORTB_PCTL_R = (GPIO_PORTB_PCTL_R & 0xFFFFFF00UL) | 0x00000011UL;
    GPIO_PORTB_DEN_R |= 0x03UL;
    GPIO_PORTB_AMSEL_R &= ~0x03UL;

    /* 6. Enable UART1 Receive Interrupt (NVIC IRQ 6) */
    UART1_ICR_R = UART_ICR_RXIC;
    UART1_IM_R |= UART_IM_RXIM;
    NVIC_EN0_R |= (1UL << 6);

    /* 7. Enable UART1, TX, and RX */
    UART1_CTL_R = (UART_CTL_UARTEN | UART_CTL_TXE | UART_CTL_RXE);
}

void UART1_Handler(void)
{
    uint8_t head = rxHead;
    uint8_t tail = rxTail;

    while ((UART1_FR_R & UART_FR_RXFE) == 0UL)
    {
        char c = (char)(UART1_DR_R & 0xFFUL);
        uint8_t next = (uint8_t)((head + 1U) % UART1_RX_BUFFER_SIZE);
        if (next != tail)
        {
            rxBuffer[head] = c;
            head = next;
        }
    }

    rxHead = head;
    UART1_ICR_R = UART_ICR_RXIC;
}

void UART1_SendChar(char data)
{
    while ((UART1_FR_R & UART_FR_TXFF) != 0UL)
    {
    }
    UART1_DR_R = (uint32_t)((uint8_t)data);
}

void UART1_SendString(const char *str)
{
    while (*str != '\0')
    {
        UART1_SendChar(*str);
        str++;
    }
}

uint8_t UART1_IsDataAvailable(void)
{
    uint8_t head = rxHead;
    uint8_t tail = rxTail;
    return (head != tail) ? 1U : 0U;
}

char UART1_ReadChar(void)
{
    uint8_t tail = rxTail;
    char c = rxBuffer[tail];
    rxTail = (uint8_t)((tail + 1U) % UART1_RX_BUFFER_SIZE);
    return c;
}
