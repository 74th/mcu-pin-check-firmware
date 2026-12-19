#ifndef PIN_CHECK_DEVICES_H
#define PIN_CHECK_DEVICES_H
/* Package pins from WCH CH32V002DS0 V1.7 and CH32V006DS0 V2.0.
 * Always preserve SWIO and reset. Do not monitor internally bonded aliases.
 * BIT masks are GPIO numbers, not physical package pin numbers. */
#if defined(DEVICE_CH32V002F4P6)
#define DEVICE_NAME "CH32V002F4P6"
#define MASK_A 0x06u
#define MASK_B 0x00u
#define MASK_C 0xffu
#define MASK_D (0x7du & ~(PIN_CHECK_UART ? 0x20u : 0u))
#elif defined(DEVICE_CH32V002J4M6)
#define DEVICE_NAME "CH32V002J4M6"
/* PA1/PD6 share pin 1; PD1/PD4/PD5 share pin 8 (SWIO).
 * UART uses remap 1, PD6 on physical pin 1. */
#define MASK_A (PIN_CHECK_UART ? 0x04u : 0x06u)
#define MASK_B 0x00u
#define MASK_C 0x16u
#define MASK_D 0x00u
#define UART_TX_PD6 1
#elif defined(DEVICE_CH32V006K8U7)
#define DEVICE_NAME "CH32V006K8U7"
#define MASK_A 0x7fu /* PA7 is reset */
#define MASK_B 0x7fu /* no PB7 */
#define MASK_C 0xffu
#define MASK_D (0xfdu & ~(PIN_CHECK_UART ? 0x20u : 0u))
#elif defined(DEVICE_CH32V006F8P7)
#define DEVICE_NAME "CH32V006F8P7"
#define MASK_A 0x06u /* PA4 is bonded to reset PD7; leave both alone */
#define MASK_B 0x00u
#define MASK_C 0xffu
#define MASK_D (0x7du & ~(PIN_CHECK_UART ? 0x20u : 0u))
#else
#error Select a supported DEVICE_ part number
#endif
#ifndef UART_TX_PD6
#define UART_TX_PD6 0
#endif
#endif
