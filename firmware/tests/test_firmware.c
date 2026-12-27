/******************************************************************************
 * File: tests/test_firmware.c
 * Description: Comprehensive end-to-end verification suite for TM4C123GH6PM
 *              Home Appliances Control firmware (all 6 project requirements).
 ******************************************************************************/

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../tm4c123gh6pm.h"
#include "../systick.h"
#include "../dio.h"
#include "../adc.h"
#include "../uart1.h"
#include "../relay.h"
#include "../door.h"
#include "../lm35.h"
#include "../bluetooth.h"
#include "../protocol.h"
#include "../app.h"

void Firmware_Init(void);
void Firmware_Step(void);

/* Mock Register Storage */
volatile uint32_t MOCK_SYSCTL_RCGCGPIO_R = 0;
volatile uint32_t MOCK_SYSCTL_RCGCUART_R = 0;
volatile uint32_t MOCK_SYSCTL_RCGCADC_R  = 0;

#define DEFINE_MOCK_GPIO_PORT(P) \
    volatile uint32_t MOCK_GPIO_PORT##P##_DATA_R  = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_DIR_R   = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_IS_R    = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_IBE_R   = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_IEV_R   = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_IM_R    = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_RIS_R   = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_MIS_R   = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_ICR_R   = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_AFSEL_R = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_DR8R_R  = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_ODR_R   = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_PUR_R   = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_PDR_R   = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_DEN_R   = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_LOCK_R  = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_CR_R    = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_AMSEL_R = 0; \
    volatile uint32_t MOCK_GPIO_PORT##P##_PCTL_R  = 0

DEFINE_MOCK_GPIO_PORT(A);
DEFINE_MOCK_GPIO_PORT(B);
DEFINE_MOCK_GPIO_PORT(C);
DEFINE_MOCK_GPIO_PORT(D);
DEFINE_MOCK_GPIO_PORT(E);
DEFINE_MOCK_GPIO_PORT(F);

volatile uint32_t MOCK_UART1_DR_R   = 0xFFFFFFFFUL;
static volatile uint32_t mockUartFr = UART_FR_RXFE;
volatile uint32_t MOCK_UART1_IBRD_R = 0;
volatile uint32_t MOCK_UART1_FBRD_R = 0;
volatile uint32_t MOCK_UART1_LCRH_R = 0;
volatile uint32_t MOCK_UART1_CTL_R  = 0;
volatile uint32_t MOCK_UART1_IM_R   = 0;
volatile uint32_t MOCK_UART1_ICR_R  = 0;

volatile uint32_t MOCK_ADC0_ACTSS_R   = 0;
volatile uint32_t MOCK_ADC0_RIS_R     = 0x08;
volatile uint32_t MOCK_ADC0_ISC_R     = 0;
volatile uint32_t MOCK_ADC0_EMUX_R    = 0;
volatile uint32_t MOCK_ADC0_PSSI_R    = 0;
volatile uint32_t MOCK_ADC0_SAC_R     = 0;
volatile uint32_t MOCK_ADC0_CTL_R     = 0;
volatile uint32_t MOCK_ADC0_SSMUX3_R  = 0;
volatile uint32_t MOCK_ADC0_SSCTL3_R  = 0;
volatile uint32_t MOCK_ADC0_SSFIFO3_R = 342;

volatile uint32_t MOCK_NVIC_ST_CTRL_R    = 0;
volatile uint32_t MOCK_NVIC_ST_RELOAD_R  = 0;
volatile uint32_t MOCK_NVIC_ST_CURRENT_R = 0;
volatile uint32_t MOCK_NVIC_EN0_R        = 0;

/* Simulated HC-05 RX/TX serial wire buffers */
static char hcRxWire[256];
static size_t hcRxPos = 0;
static size_t hcRxLen = 0;
static uint8_t inUartIsr = 0;

static char hcTxLog[1024];
static size_t hcTxLen = 0;

static void FlushPendingTxByte(void)
{
    if (!inUartIsr && MOCK_UART1_DR_R != 0xFFFFFFFFUL)
    {
        if (hcTxLen + 1 < sizeof(hcTxLog))
        {
            hcTxLog[hcTxLen++] = (char)(MOCK_UART1_DR_R & 0xFFUL);
            hcTxLog[hcTxLen] = '\0';
        }
        MOCK_UART1_DR_R = 0xFFFFFFFFUL;
    }
}

volatile uint32_t *Mock_UART1_AccessFR(void)
{
    if (inUartIsr)
    {
        if (hcRxPos < hcRxLen)
        {
            MOCK_UART1_DR_R = (uint8_t)hcRxWire[hcRxPos++];
            mockUartFr = 0; /* RXFE = 0 -> byte ready */
        }
        else
        {
            MOCK_UART1_DR_R = 0xFFFFFFFFUL;
            mockUartFr = UART_FR_RXFE;
        }
    }
    else
    {
        FlushPendingTxByte();
        mockUartFr = UART_FR_RXFE; /* TXFF = 0 -> ready to transmit */
    }
    return &mockUartFr;
}

static void ClearTxLog(void)
{
    FlushPendingTxByte();
    hcTxLen = 0;
    hcTxLog[0] = '\0';
}

static const char *GetTxLog(void)
{
    FlushPendingTxByte();
    return hcTxLog;
}

static void PhoneSendRaw(const char *bytes)
{
    FlushPendingTxByte();
    hcRxLen = strlen(bytes);
    assert(hcRxLen < sizeof(hcRxWire));
    memcpy(hcRxWire, bytes, hcRxLen);
    hcRxPos = 0;

    inUartIsr = 1;
    UART1_Handler();
    inUartIsr = 0;
    MOCK_UART1_DR_R = 0xFFFFFFFFUL;
}

static void AdvanceMs(uint32_t ms)
{
    uint32_t i;
    for (i = 0; i < ms; i++)
    {
        MOCK_ADC0_RIS_R = 0x08;
        SystickHandler();
    }
}

int main(void)
{
    Command cmd;
    char fmtBuf[16];

    printf("=== Running TM4C123GH6PM Firmware Verification Suite ===\n");

    /* 1. Verify Register-Level Boot & Startup Telemetry */
    MOCK_GPIO_PORTA_DATA_R = 0x00; /* PA4 = 0 -> Door CLOSED */
    MOCK_ADC0_SSFIFO3_R = 342;     /* 342 * 3300 / 4095 = 275 mV = 27.5 C */
    ClearTxLog();
    Firmware_Init();

    assert((MOCK_SYSCTL_RCGCGPIO_R & 0x01) != 0); /* Port A clock ON */
    assert((MOCK_SYSCTL_RCGCGPIO_R & 0x02) != 0); /* Port B clock ON */
    assert((MOCK_SYSCTL_RCGCGPIO_R & 0x10) != 0); /* Port E clock ON */
    assert((MOCK_SYSCTL_RCGCUART_R & 0x02) != 0); /* UART1 clock ON  */
    assert((MOCK_SYSCTL_RCGCADC_R  & 0x01) != 0); /* ADC0 clock ON   */
    assert(MOCK_UART1_IBRD_R == 104);
    assert(MOCK_UART1_FBRD_R == 11);
    assert(MOCK_NVIC_ST_RELOAD_R == 15999);
    assert((MOCK_GPIO_PORTA_ODR_R & 0x0CUL) == 0x0CUL); /* PA2 & PA3 Open-Drain */
    assert((MOCK_GPIO_PORTA_DR8R_R & 0x0CUL) == 0x0CUL); /* PA2 & PA3 8mA drive */
    assert(strcmp(GetTxLog(), "DOOR:CLOSED\nTEMP:27.5\n") == 0);
    printf("[PASS] Hardware register init & initial boot telemetry (DOOR:CLOSED, TEMP:27.5)\n");

    /* 2. Verify Full End-to-End UART1 ISR -> Ring Buffer -> BT_ReadLine -> App */
    ClearTxLog();
    PhoneSendRaw("STATUS?\r\n"); /* Test CRLF handling too! */
    Firmware_Step();
    assert(strcmp(GetTxLog(),
        "LAMP:0\n"
        "PLUG:0\n"
        "DOOR:CLOSED\n"
        "TEMP:27.5\n"
        "ALARM:0\n") == 0);
    printf("[PASS] End-to-end UART1 ISR ring buffer + CRLF handling + STATUS? 5-line response\n");

    /* 3. Verify LAMP:1 / PLUG:1 / LAMP:0 Active-LOW PA2 & PA3 + ACK responses */
    ClearTxLog();
    PhoneSendRaw("LAMP:1\nPLUG:1\n");
    Firmware_Step(); /* Processes LAMP:1 */
    Firmware_Step(); /* Processes PLUG:1 */
    assert(Relay_Get(RELAY_LAMP) == RELAY_ON);
    assert(Relay_Get(RELAY_PLUG) == RELAY_ON);
    assert((MOCK_GPIO_PORTA_DATA_R & (1UL << 2)) == 0); /* PA2 LOW */
    assert((MOCK_GPIO_PORTA_DATA_R & (1UL << 3)) == 0); /* PA3 LOW */
    assert(strcmp(GetTxLog(), "ACK:LAMP:1\nACK:PLUG:1\n") == 0);

    ClearTxLog();
    PhoneSendRaw("LAMP:0\n");
    Firmware_Step();
    assert(Relay_Get(RELAY_LAMP) == RELAY_OFF);
    assert((MOCK_GPIO_PORTA_DATA_R & (1UL << 2)) != 0); /* PA2 HIGH */
    assert(strcmp(GetTxLog(), "ACK:LAMP:0\n") == 0);
    printf("[PASS] Lamp (PA2) and Plug (PA3) active-low switching & ACK messages\n");

    /* 4. Verify Overlong Line Rejection & Malformed Command ERR responses */
    ClearTxLog();
    PhoneSendRaw("THIS_LINE_IS_WAY_TOO_LONG_AND_MUST_BE_DROPPED_SAFELY_123456789\nLAMP:2\n");
    Firmware_Step(); /* Overlong line dropped, next line LAMP:2 parsed */
    assert(strcmp(GetTxLog(), "ERR:LAMP:2\n") == 0);

    cmd = Protocol_Parse("LIMIT:-5");
    assert(cmd.type == CMD_LIMIT && cmd.value == -5);
    App_FormatTenths(-12, fmtBuf);
    assert(strcmp(fmtBuf, "-1.2") == 0);
    printf("[PASS] Overlong line overflow protection & malformed command rejection\n");

    /* 5. Verify LIMIT Command & Immediate ALARM:1 / ALARM:0 Transitions */
    ClearTxLog();
    PhoneSendRaw("LIMIT:25\n"); /* Current temp is 27.5 C > 25 C -> ALARM:1! */
    Firmware_Step();
    assert(App_GetLimit() == 25);
    assert(App_GetAlarm() == 1);
    assert(strcmp(GetTxLog(), "ACK:LIMIT:25\nALARM:1\n") == 0);

    /* Next 1-second tick at same 27.5 C: sends TEMP:27.5, does NOT spam ALARM:1 */
    ClearTxLog();
    AdvanceMs(1000);
    Firmware_Step();
    assert(strcmp(GetTxLog(), "TEMP:27.5\n") == 0);

    /* Cool LM35 down to 24.8 C (raw 308 -> 308*3300/4095 = 248 mV = 24.8 C) */
    MOCK_ADC0_SSFIFO3_R = 308;
    ClearTxLog();
    AdvanceMs(1000);
    Firmware_Step();
    assert(App_GetAlarm() == 0);
    assert(strcmp(GetTxLog(), "TEMP:24.8\nALARM:0\n") == 0);
    printf("[PASS] 1-second periodic TEMP telemetry & ALARM:1 / ALARM:0 edge transitions\n");

    /* 6. Verify Door PA4 Contact Bounce + 50 ms Debounce End-to-End */
    ClearTxLog();
    MOCK_GPIO_PORTA_DATA_R |= (1UL << 4);  /* Bounce 1: OPEN */
    GPIOPortA_Handler();
    AdvanceMs(6);
    Firmware_Step();
    MOCK_GPIO_PORTA_DATA_R &= ~(1UL << 4); /* Bounce 2: CLOSED */
    GPIOPortA_Handler();
    AdvanceMs(5);
    Firmware_Step();
    MOCK_GPIO_PORTA_DATA_R |= (1UL << 4);  /* Final settle: OPEN */
    GPIOPortA_Handler();
    AdvanceMs(49);
    Firmware_Step();
    assert(strcmp(GetTxLog(), "") == 0);   /* Still debouncing at 49 ms */

    AdvanceMs(1);                          /* 50 ms quiet reached! */
    Firmware_Step();
    assert(Door_GetState() == DOOR_OPEN);
    assert(strcmp(GetTxLog(), "DOOR:OPEN\n") == 0);
    printf("[PASS] Door PA4 edge interrupt, multi-bounce filtering & DOOR:OPEN message\n");

    printf("=== ALL 6 PROJECT REQUIREMENTS VERIFIED (100%% PASS) ===\n");
    return 0;
}
