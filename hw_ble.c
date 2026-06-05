/**
  ******************************************************************************
  * @file    hw_ble.c
  * @author  xuping60@hotmail.com
  * @brief   BLE firmware driver interfaces.
  ******************************************************************************
  */
#include "stm32wbxx_hal.h"
#include "hal_ipcc.h"

/** CoreM4(C1) */
#define HW_IPCC_BLE_CMD_CHANNEL             HIPCC_CHANNEL_1
#define HW_IPCC_SYSTEM_CMD_RSP_CHANNEL      HIPCC_CHANNEL_2
#define HW_IPCC_MM_RELEASE_BUFFER_CHANNEL   HIPCC_CHANNEL_4
#define HW_IPCC_LLD_BLE_CLI_CMD_CHANNEL     HIPCC_CHANNEL_5
#define HW_IPCC_LLD_BLE_CMD_CHANNEL         HIPCC_CHANNEL_5
#define HW_IPCC_HCI_ACL_DATA_CHANNEL        HIPCC_CHANNEL_6

/** CoreM0P(C2) */
#define HW_IPCC_BLE_EVENT_CHANNEL           HIPCC_CHANNEL_1
#define HW_IPCC_SYSTEM_EVENT_CHANNEL        HIPCC_CHANNEL_2
#define HW_IPCC_LLD_BLE_M0_CMD_CHANNEL      HIPCC_CHANNEL_3
#define HW_IPCC_TRACES_CHANNEL              HIPCC_CHANNEL_4
#define HW_IPCC_LLD_BLE_CLI_RSP_CHANNEL     HIPCC_CHANNEL_5
#define HW_IPCC_LLD_BLE_RSP_CHANNEL         HIPCC_CHANNEL_5

#define HW_IPCC_Tx_Handler  HIPCC_TxIRQCallback
#define HW_IPCC_Rx_Handler  HIPCC_RxIRQCallback

static void (*FreeBufCallback)(void);

__weak void HW_IPCC_SYS_CmdEvtNot(void) {};
__weak void HW_IPCC_SYS_EvtNot(void) {};
__weak void HW_IPCC_BLE_AclDataAckNot(void) {};
__weak void HW_IPCC_BLE_RxEvtNot(void) {};
__weak void HW_IPCC_TRACES_EvtNot(void) {};
#ifdef LLD_BLE_WB
__weak void HW_IPCC_LLD_BLE_ReceiveRsp(void) {};
__weak void HW_IPCC_LLD_BLE_ReceiveM0Cmd(void) {};
#endif /* LLD_BLE_WB */

void HW_IPCC_Tx_Handler(uint32_t channel)
{
    if (HW_IPCC_SYSTEM_CMD_RSP_CHANNEL == channel)
    {
        HIPCC_DisableTransmit(HW_IPCC_SYSTEM_CMD_RSP_CHANNEL);
        HW_IPCC_SYS_CmdEvtNot();
    }
    else if (HW_IPCC_MM_RELEASE_BUFFER_CHANNEL == channel)
    {
        HIPCC_DisableReceive(HW_IPCC_MM_RELEASE_BUFFER_CHANNEL);
        if (FreeBufCallback) FreeBufCallback();
        HIPCC_SetFlag(HW_IPCC_MM_RELEASE_BUFFER_CHANNEL);
    }
    else if (HW_IPCC_HCI_ACL_DATA_CHANNEL == channel)
    {
        HIPCC_DisableTransmit(HW_IPCC_HCI_ACL_DATA_CHANNEL);
        HW_IPCC_BLE_AclDataAckNot();
    }
}

void HW_IPCC_Rx_Handler(uint32_t channel)
{
    if (HW_IPCC_SYSTEM_EVENT_CHANNEL == channel)
    {
        HW_IPCC_SYS_EvtNot();
        HIPCC_ClearFlag(HW_IPCC_SYSTEM_EVENT_CHANNEL);
    }
    else if (HW_IPCC_BLE_EVENT_CHANNEL == channel)
    {
        HW_IPCC_BLE_RxEvtNot();
        HIPCC_ClearFlag(HW_IPCC_BLE_EVENT_CHANNEL);
    }
#ifdef LLD_BLE_WB
    else if (HW_IPCC_LLD_BLE_RSP_CHANNEL == channel)
    {
        HIPCC_DisableReceive(HW_IPCC_LLD_BLE_RSP_CHANNEL);
        HW_IPCC_LLD_BLE_ReceiveRsp();
    }
    else if (HW_IPCC_LLD_BLE_M0_CMD_CHANNEL == channel)
    {
        // HIPCC_DisableReceive(HW_IPCC_LLD_BLE_M0_CMD_CHANNEL);
        HW_IPCC_LLD_BLE_ReceiveM0Cmd();
    }
#endif /* LLD_TESTS_WB */
    else if (HW_IPCC_TRACES_CHANNEL == channel)
    {
        HW_IPCC_TRACES_EvtNot();
        HIPCC_ClearFlag(HW_IPCC_TRACES_CHANNEL);
    }
}

void HW_IPCC_Init(void)
{
    HIPCC_InitC1();
}

void HW_IPCC_Enable(void)
{
    HIPCC_EnableC2();
}

void HW_IPCC_BLE_Init(void)
{
    HIPCC_EnableReceive(HW_IPCC_BLE_EVENT_CHANNEL);
}

void HW_IPCC_BLE_SendCmd(void)
{
    HIPCC_SetFlag(HW_IPCC_BLE_CMD_CHANNEL);
}

void HW_IPCC_BLE_SendAclData(void)
{
    HIPCC_SetFlag(HW_IPCC_HCI_ACL_DATA_CHANNEL);
    HIPCC_EnableTransmit(HW_IPCC_HCI_ACL_DATA_CHANNEL);
}

void HW_IPCC_SYS_Init(void)
{
    HIPCC_EnableReceive(HW_IPCC_SYSTEM_EVENT_CHANNEL);
}

void HW_IPCC_SYS_SendCmd(void)
{
    HIPCC_SetFlag(HW_IPCC_SYSTEM_CMD_RSP_CHANNEL);
    HIPCC_EnableTransmit(HW_IPCC_SYSTEM_CMD_RSP_CHANNEL);
}

#ifdef LLD_BLE_WB
void HW_IPCC_LLD_BLE_Init(void)
{
    HIPCC_EnableReceive(HW_IPCC_LLD_BLE_RSP_CHANNEL | HW_IPCC_LLD_BLE_M0_CMD_CHANNEL);
}

void HW_IPCC_LLD_BLE_SendCliCmd(void)
{
    HIPCC_SetFlag(HW_IPCC_LLD_BLE_CLI_CMD_CHANNEL);
}

void HW_IPCC_LLD_BLE_SendCliRspAck(void)
{
    HIPCC_ClearFlag(HW_IPCC_LLD_BLE_CLI_RSP_CHANNEL);
    HIPCC_EnableReceive(HW_IPCC_LLD_BLE_CLI_RSP_CHANNEL);
}

void HW_IPCC_LLD_BLE_SendM0CmdAck(void)
{
    HIPCC_ClearFlag(HW_IPCC_LLD_BLE_M0_CMD_CHANNEL);
    // HIPCC_EnableReceive(HW_IPCC_LLD_BLE_M0_CMD_CHANNEL);
}

void HW_IPCC_LLD_BLE_SendCmd(void)
{
    HIPCC_SetFlag(HW_IPCC_LLD_BLE_CMD_CHANNEL);
}

void HW_IPCC_LLD_BLE_SendRspAck(void)
{
    HIPCC_ClearFlag(HW_IPCC_LLD_BLE_RSP_CHANNEL);
    HIPCC_EnableReceive(HW_IPCC_LLD_BLE_RSP_CHANNEL);
}
#endif /* LLD_BLE_WB */

void HW_IPCC_MM_SendFreeBuf(void (*cb)(void))
{
    if (HIPCC_IsActiveFlag(HW_IPCC_MM_RELEASE_BUFFER_CHANNEL))
    {
        FreeBufCallback = cb;
        HIPCC_EnableTransmit(HW_IPCC_MM_RELEASE_BUFFER_CHANNEL);
    }
    else
    {
        cb();
        HIPCC_SetFlag(HW_IPCC_MM_RELEASE_BUFFER_CHANNEL);
    }
}

void HW_IPCC_TRACES_Init(void)
{
    HIPCC_EnableReceive(HW_IPCC_TRACES_CHANNEL);
}
