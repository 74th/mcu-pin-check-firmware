#ifndef PIN_CHECK_FUNCONFIG_H
#define PIN_CHECK_FUNCONFIG_H
#define HSI_VALUE 24000000
#define FUNCONF_USE_HSI 1
#define FUNCONF_USE_PLL 1
/* UART setup lives in main.c: upstream SetupUART does not handle CH32V00x. */
#define FUNCONF_USE_UARTPRINTF 0
#define FUNCONF_USE_DEBUGPRINTF (!PIN_CHECK_UART)
#endif
