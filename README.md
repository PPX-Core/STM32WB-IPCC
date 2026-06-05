# STM32WB-IPCC
- This code is compatible with hw_ipcc.c in the STM32WB SDK and supports BLE.
- It works only with the BLE stack. If you want to support Zigbee or Thread, you need to add corresponding hw_xxx modules, similar to hw_ble, to support them.
- The IPCC code (hw_ipcc.c) in the STM32WB SDK can be seamlessly replaced with this implementation when using BLE.
- This code helps you better understand how the IPCC operates at a low level.
- It has been tested with STM32Cube_FW_WB_V1.24.0.
