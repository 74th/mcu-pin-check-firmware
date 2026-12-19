/* Host-only register substitutes for testing main.c. */
#ifndef TEST_CH32FUN_H
#define TEST_CH32FUN_H
#include <stdint.h>
typedef struct { uint32_t CFGLR, BSHR, INDR; } GPIO_TypeDef;
static GPIO_TypeDef gpio[4];
#define GPIOA (&gpio[0])
#define GPIOB (&gpio[1])
#define GPIOC (&gpio[2])
#define GPIOD (&gpio[3])
static struct { uint32_t APB2PCENR; } rcc;
#define RCC (&rcc)
static struct { uint32_t PCFR1; } afio;
#define AFIO (&afio)
static struct { uint32_t CTLR1, CTLR2, CTLR3, BRR, STATR, DATAR; } usart;
#define USART1 (&usart)
#define RCC_APB2Periph_AFIO 1
#define RCC_APB2Periph_GPIOA 4
#define RCC_APB2Periph_GPIOB 8
#define RCC_APB2Periph_GPIOC 16
#define RCC_APB2Periph_GPIOD 32
#define RCC_APB2Periph_USART1 16384
#define AFIO_PCFR1_USART1_RM 0x3c0
#define AFIO_PCFR1_USART1_RM_0 0x40
#define GPIO_Speed_10MHz 1
#define GPIO_CNF_OUT_PP_AF 8
#define GPIO_CNF_IN_PUPD 8
#define USART_WordLength_8b 0
#define USART_Parity_No 0
#define USART_Mode_Tx 8
#define USART_StopBits_1 0
#define USART_HardwareFlowControl_None 0
#define CTLR1_UE_Set 8192
#define USART_FLAG_TXE 128
#define FUNCONF_SYSTEM_CORE_CLOCK 48000000
static void SystemInit(void) {}
static void Delay_Ms(unsigned ms) { (void)ms; }
#endif
