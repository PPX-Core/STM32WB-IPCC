/**
  ******************************************************************************
  * @file    hal_ipcc.h
  * @author  xuping60@hotmail.com
  * @brief   Inter-processor communication controller.
  *          C1 is the core M4
  *          C2 is the core M0 (wireless firmware, such as BLE driver)
  ******************************************************************************
  */
#ifndef __HAL_IPCC_H__
#define __HAL_IPCC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

#define HIPCC_CHANNEL_1     (0x00000001U)
#define HIPCC_CHANNEL_2     (0x00000002U)
#define HIPCC_CHANNEL_3     (0x00000004U)
#define HIPCC_CHANNEL_4     (0x00000008U)
#define HIPCC_CHANNEL_5     (0x00000010U)
#define HIPCC_CHANNEL_6     (0x00000020U)
#define HIPCC_CHANNEL_ALL   (0x0000003FU)

void HIPCC_InitC1(void);
void HIPCC_EnableC2(void);
void HIPCC_Reset(void);

void HIPCC_EnableReceive(uint32_t channel);
void HIPCC_DisableReceive(uint32_t channel);
void HIPCC_EnableTransmit(uint32_t channel);
void HIPCC_DisableTransmit(uint32_t channel);

void HIPCC_SetFlag(uint32_t channel);
void HIPCC_ClearFlag(uint32_t channel);
bool HIPCC_IsActiveFlag(uint32_t channel);

void HIPCC_RxIRQCallback(uint32_t channel);
void HIPCC_TxIRQCallback(uint32_t channel);

#ifdef __cplusplus
}
#endif

#endif
