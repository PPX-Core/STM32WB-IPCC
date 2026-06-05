#ifndef __HW_BLE_H__
#define __HW_BLE_H__

#ifdef __cplusplus
extern "C" {
#endif

void HW_IPCC_Init(void);
void HW_IPCC_Enable(void);

void HW_IPCC_SYS_Init(void);
void HW_IPCC_SYS_SendCmd(void);
void HW_IPCC_SYS_CmdEvtNot(void);
void HW_IPCC_SYS_EvtNot(void);

void HW_IPCC_BLE_Init(void);
void HW_IPCC_BLE_SendCmd(void);
void HW_IPCC_BLE_SendAclData(void);
void HW_IPCC_BLE_AclDataAckNot(void);
void HW_IPCC_BLE_RxEvtNot(void);

#ifdef LLD_BLE_WB
void HW_IPCC_LLD_BLE_Init(void);
void HW_IPCC_LLD_BLE_SendCliCmd(void);
void HW_IPCC_LLD_BLE_SendCliRspAck(void);
void HW_IPCC_LLD_BLE_SendM0CmdAck(void);
void HW_IPCC_LLD_BLE_SendCmd(void);
void HW_IPCC_LLD_BLE_SendRspAck(void);
void HW_IPCC_LLD_BLE_ReceiveRsp(void);
void HW_IPCC_LLD_BLE_ReceiveM0Cmd(void);
#endif /* LLD_BLE_WB */

void HW_IPCC_MM_SendFreeBuf(void (*cb)(void));

void HW_IPCC_TRACES_Init(void);
void HW_IPCC_TRACES_EvtNot(void);

#ifdef __cplusplus
}
#endif

#endif
