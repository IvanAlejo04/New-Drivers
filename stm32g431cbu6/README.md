# Driver Compatibility
### ⚠️ This driver is written specifically for the STM32G431CBU6.

It is not a generic STM32 driver. The GPIO range checks and register assumptions rely on the memory map of this exact part. Do not drop this code into another STM32 without reviewing it.

`Target MCU:` STM32G431CBU6

`Headers:` CMSIS (vendor-provided device header, no HAL/LL dependency)

`Assumptions:` GPIOA–GPIOG are contiguous in the memory map (valid for this device only)
