#include "ch32fun.h"
#include <stdio.h>
#include "devices.h"

struct port_status {
    GPIO_TypeDef *gpio;
    char name;
    uint8_t mask;
    uint8_t state;
};
static struct port_status ports[] = {
    {GPIOA, 'A', MASK_A, 0}, {GPIOB, 'B', MASK_B, 0},
    {GPIOC, 'C', MASK_C, 0}, {GPIOD, 'D', MASK_D, 0},
};
#define PORT_COUNT (sizeof ports / sizeof ports[0])

#if PIN_CHECK_UART
static void uart_init(void)
{
    RCC->APB2PCENR |= RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOD |
                      RCC_APB2Periph_USART1;
    AFIO->PCFR1 = (AFIO->PCFR1 & ~AFIO_PCFR1_USART1_RM) |
                 (UART_TX_PD6 ? AFIO_PCFR1_USART1_RM_0 : 0);
    const unsigned pin = UART_TX_PD6 ? 6 : 5;
    GPIOD->CFGLR = (GPIOD->CFGLR & ~(0xfu << (4 * pin))) |
                  ((GPIO_Speed_10MHz | GPIO_CNF_OUT_PP_AF) << (4 * pin));
    USART1->CTLR1 = USART_WordLength_8b | USART_Parity_No | USART_Mode_Tx;
    USART1->CTLR2 = USART_StopBits_1;
    USART1->CTLR3 = USART_HardwareFlowControl_None;
    USART1->BRR = (FUNCONF_SYSTEM_CORE_CLOCK + 115200 / 2) / 115200;
    USART1->CTLR1 |= CTLR1_UE_Set;
}
int _write(int fd, const char *buf, int size)
{
    (void)fd;
    for (int i = 0; i < size; ++i) {
        while (!(USART1->STATR & USART_FLAG_TXE)) {}
        USART1->DATAR = (uint8_t)buf[i];
    }
    return size;
}
int putchar(int c)
{
    char ch = c;
    _write(1, &ch, 1);
    return (unsigned char)ch;
}
#endif

static void pins_init(void)
{
    RCC->APB2PCENR |= RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB |
                      RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD;
    for (unsigned i = 0; i < PORT_COUNT; ++i) {
        struct port_status *p = &ports[i];
        if (!p->mask) continue;
        /* Set pull-up latch before enabling the input pull resistor. */
        p->gpio->BSHR = p->mask;
        for (unsigned bit = 0; bit < 8; ++bit) {
            if (p->mask & (1u << bit)) {
                p->gpio->CFGLR = (p->gpio->CFGLR & ~(0xfu << (4 * bit))) |
                                (GPIO_CNF_IN_PUPD << (4 * bit));
            }
        }
    }
    Delay_Ms(10);
}

static void report(unsigned index, uint8_t changed, uint8_t state)
{
    for (unsigned bit = 0; bit < 8; ++bit) {
        if (changed & (1u << bit))
            printf("%c%u: %c\r\n", ports[index].name, bit,
                   (state & (1u << bit)) ? 'H' : 'L');
    }
}
static void scan(int initial)
{
    /* Snapshot every port before printing, so logging cannot skew this scan. */
    uint8_t values[PORT_COUNT];
    for (unsigned i = 0; i < PORT_COUNT; ++i)
        values[i] = ports[i].mask ? (ports[i].gpio->INDR & ports[i].mask) : 0;
    for (unsigned i = 0; i < PORT_COUNT; ++i) {
        uint8_t changed = initial ? ports[i].mask :
                          (values[i] ^ ports[i].state) & ports[i].mask;
        report(i, changed, values[i]);
        ports[i].state = values[i];
    }
}
int main(void)
{
    SystemInit();
    pins_init();
#if PIN_CHECK_UART
    uart_init();
#endif
    printf("init: %s %s\r\n", DEVICE_NAME, PIN_CHECK_UART ? "UART" : "SDI");
    scan(1); /* Include pins already held low at power-on. */
    printf("start\r\n");
    for (;;) {
        Delay_Ms(10);
        scan(0);
    }
}
