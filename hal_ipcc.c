/**
  ******************************************************************************
  * @file    hal_ipcc.c
  * @author  xuping60@hotmail.com
  * @brief   Inter-processor communication controller.
  *          C1 is the core M4 (running user application)
  *          C2 is the core M0P (running wireless stack)
  ******************************************************************************
  */
#include "stm32wbxx_hal.h"
#include "hal_ipcc.h"

#ifndef IPCC
#define IPCC    ((IPCC_TypeDef *) (0x40000000UL + 0x18000000UL + 0x00000C00UL))
#endif

#define UTILS_ENTER_CRITICAL_SECTION()  uint32_t primask_bit = __get_PRIMASK( ); __disable_irq()
#define UTILS_EXIT_CRITICAL_SECTION()   __set_PRIMASK( primask_bit )

/* initialize core M4 */
void HIPCC_InitC1(void)
{
    /* IPCC should have been initialized already in HAL_IPCC_Init (see MX_IPCC_Init in main.c) */
    LL_AHB3_GRP1_EnableClock(LL_AHB3_GRP1_PERIPH_IPCC);

    SET_BIT(IPCC->C1CR, IPCC_C1CR_RXOIE | IPCC_C1CR_TXFIE); // activate RX and TX interrupts

    HAL_NVIC_EnableIRQ(IPCC_C1_RX_IRQn);
    HAL_NVIC_EnableIRQ(IPCC_C1_TX_IRQn);
}

/* enable core M0P */
void HIPCC_EnableC2(void)
{
    /**
     * Such as IPCC IP available to the CPU2, it is required to keep the IPCC clock running
     * when FUS is running on CPU2 and CPU1 enters deep sleep mode
     */
    LL_C2_AHB3_GRP1_EnableClock(LL_C2_AHB3_GRP1_PERIPH_IPCC);

    /**
     * When the device is out of standby, it is required to use the EXTI mechanism to wakeup CPU2
     */
    LL_EXTI_EnableRisingTrig_32_63(LL_EXTI_LINE_41);
    /* It is required to have at least a system clock cycle before a SEV after LL_EXTI_EnableRisingTrig_32_63() */
    LL_C2_EXTI_EnableEvent_32_63(LL_EXTI_LINE_41);

    /**
     * In case the SBSFU is implemented, it may have already set the C2BOOT bit to startup the CPU2.
     * In that case, to keep the mechanism transparent to the user application, it shall call the system command
     * SHCI_C2_Reinit( ) before jumping to the application.
     * When the CPU2 receives that command, it waits for its event input to be set to restart the CPU2 firmware.
     * This is required because once C2BOOT has been set once, a clear/set on C2BOOT has no effect.
     * When SHCI_C2_Reinit( ) is not called, generating an event to the CPU2 does not have any effect
     * So, by default, the application shall both set the event flag and set the C2BOOT bit.
     */
    __SEV();    /* Set the internal event flag and send an event to the CPU2 */
    __WFE();    /* Clear the internal event flag */
    LL_PWR_EnableBootC2();
}

void HIPCC_Reset(void)
{
    // clear flag
    WRITE_REG(IPCC->C1SCR, HIPCC_CHANNEL_ALL);
    WRITE_REG(IPCC->C2SCR, HIPCC_CHANNEL_ALL);
    // disable transmit
    SET_BIT(IPCC->C1MR, HIPCC_CHANNEL_ALL << 16U);
    SET_BIT(IPCC->C2MR, HIPCC_CHANNEL_ALL << 16U);
    // disable receive
    SET_BIT(IPCC->C1MR, HIPCC_CHANNEL_ALL);
    SET_BIT(IPCC->C2MR, HIPCC_CHANNEL_ALL);
}

void HIPCC_EnableReceive(uint32_t channel)
{
    UTILS_ENTER_CRITICAL_SECTION();
    CLEAR_BIT(IPCC->C1MR, channel);
    UTILS_EXIT_CRITICAL_SECTION();
}

void HIPCC_DisableReceive(uint32_t channel)
{
    UTILS_ENTER_CRITICAL_SECTION();
    SET_BIT(IPCC->C1MR, channel);
    UTILS_EXIT_CRITICAL_SECTION();
}

void HIPCC_EnableTransmit(uint32_t channel)
{
    UTILS_ENTER_CRITICAL_SECTION();
    CLEAR_BIT(IPCC->C1MR, channel << 16U);
    UTILS_EXIT_CRITICAL_SECTION();
}

void HIPCC_DisableTransmit(uint32_t channel)
{
    UTILS_ENTER_CRITICAL_SECTION();
    SET_BIT(IPCC->C1MR, channel << 16U);
    UTILS_EXIT_CRITICAL_SECTION();
}

void HIPCC_SetFlag(uint32_t channel)
{
    WRITE_REG(IPCC->C1SCR, channel << 16U);
}

void HIPCC_ClearFlag(uint32_t channel)
{
    WRITE_REG(IPCC->C1SCR, channel);
}

bool HIPCC_IsActiveFlag(uint32_t channel)
{
    return (READ_BIT(IPCC->C1TOC2SR, channel) == channel) ? true : false;
}

#define USE_STM32_IRQ   1
#if USE_STM32_IRQ
#define HIPCC_TxInterruptHandler    HW_IPCC_Tx_Handler
#define HIPCC_RxInterruptHandler    HW_IPCC_Rx_Handler
#else
#define HIPCC_TxInterruptHandler    IPCC_C1_TX_IRQHandler
#define HIPCC_RxInterruptHandler    IPCC_C1_RX_IRQHandler
#endif
#define HIPCC_TX_PENDING(channel)   (!(READ_BIT(IPCC->C1TOC2SR, channel) == channel)) && ((~(IPCC->C1MR)) & (channel << 16U))
#define HIPCC_RX_PENDING(channel)   (READ_BIT(IPCC->C2TOC1SR, channel) == channel) && ((~(IPCC->C1MR)) & (channel << 0U))

// IPCC Tx interrupt (M4 -> M0P)
void HIPCC_TxInterruptHandler(void)
{
    if (HIPCC_TX_PENDING(HIPCC_CHANNEL_1))
        HIPCC_TxIRQCallback(HIPCC_CHANNEL_1);
    else if (HIPCC_TX_PENDING(HIPCC_CHANNEL_2))
        HIPCC_TxIRQCallback(HIPCC_CHANNEL_2);
    else if (HIPCC_TX_PENDING(HIPCC_CHANNEL_3))
        HIPCC_TxIRQCallback(HIPCC_CHANNEL_3);
    else if (HIPCC_TX_PENDING(HIPCC_CHANNEL_4))
        HIPCC_TxIRQCallback(HIPCC_CHANNEL_4);
    else if (HIPCC_TX_PENDING(HIPCC_CHANNEL_5))
        HIPCC_TxIRQCallback(HIPCC_CHANNEL_5);
    else if (HIPCC_TX_PENDING(HIPCC_CHANNEL_6))
        HIPCC_TxIRQCallback(HIPCC_CHANNEL_6);
}

// IPCC Rx interrupt (M0P -> M4)
void HIPCC_RxInterruptHandler(void)
{
    if (HIPCC_RX_PENDING(HIPCC_CHANNEL_1))
        HIPCC_RxIRQCallback(HIPCC_CHANNEL_1);
    else if (HIPCC_RX_PENDING(HIPCC_CHANNEL_2))
        HIPCC_RxIRQCallback(HIPCC_CHANNEL_2);
    else if (HIPCC_RX_PENDING(HIPCC_CHANNEL_3))
        HIPCC_RxIRQCallback(HIPCC_CHANNEL_3);
    else if (HIPCC_RX_PENDING(HIPCC_CHANNEL_4))
        HIPCC_RxIRQCallback(HIPCC_CHANNEL_4);
    else if (HIPCC_RX_PENDING(HIPCC_CHANNEL_5))
        HIPCC_RxIRQCallback(HIPCC_CHANNEL_5);
    else if (HIPCC_RX_PENDING(HIPCC_CHANNEL_6))
        HIPCC_RxIRQCallback(HIPCC_CHANNEL_6);
}

__weak void HIPCC_TxIRQCallback(uint32_t channel) { UNUSED(channel); };
__weak void HIPCC_RxIRQCallback(uint32_t channel) { UNUSED(channel); };
