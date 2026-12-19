#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
static char output[4096];
static unsigned length;
static int capture(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(output + length, sizeof output - length, fmt, ap);
    va_end(ap);
    assert(n >= 0 && length + n < sizeof output);
    length += n;
    return n;
}
#define printf capture
#define main firmware_main
#include "../main.c"
#undef main
#undef printf
static void clear_output(void) { length = 0; output[0] = 0; }
int main(void)
{
    const unsigned expected[4] = {EXPECT_A, EXPECT_B, EXPECT_C, EXPECT_D};
    for (unsigned i = 0; i < 4; ++i) {
        assert(ports[i].mask == expected[i]);
        gpio[i].CFGLR = 0x44444444;
        gpio[i].INDR = 0xffff;
    }
    pins_init();
    for (unsigned i = 0; i < 4; ++i) {
        assert(gpio[i].BSHR == expected[i]);
        for (unsigned bit = 0; bit < 8; ++bit)
            assert(((gpio[i].CFGLR >> (4 * bit)) & 15) ==
                   ((expected[i] & (1u << bit)) ? 8 : 4));
    }
#if PIN_CHECK_UART
    afio.PCFR1 = 0xffffffff;
    uart_init();
    assert(usart.BRR == 417);
    assert((usart.CTLR1 & (CTLR1_UE_Set | USART_Mode_Tx)) == (CTLR1_UE_Set | USART_Mode_Tx));
    assert((afio.PCFR1 & AFIO_PCFR1_USART1_RM) == (UART_TX_PD6 ? 0x40 : 0));
    assert((afio.PCFR1 & ~AFIO_PCFR1_USART1_RM) == (0xffffffffu & ~AFIO_PCFR1_USART1_RM));
    assert(((gpio[3].CFGLR >> (4 * (UART_TX_PD6 ? 6 : 5))) & 15) == 9);
#endif
    /* Already grounded at startup must be included in the initial snapshot. */
    gpio[0].INDR &= ~4u;
    scan(1);
    assert(strstr(output, "A2: L\r\n"));
    unsigned count = 0;
    for (unsigned i = 0; i < 4; ++i)
        for (unsigned bit = 0; bit < 8; ++bit)
            count += !!(expected[i] & (1u << bit));
    assert(length == count * 7);
    clear_output();
    scan(0);
    assert(length == 0);
    gpio[0].INDR |= 4;
    scan(0);
    assert(!strcmp(output, "A2: H\r\n"));
    clear_output();
    gpio[2].INDR &= ~4u;
    scan(0);
    assert(!strcmp(output, "C2: L\r\n"));
    clear_output();
    /* Every excluded pin, including SWIO/reset/UART and upper bits, is ignored. */
    for (unsigned i = 0; i < 4; ++i)
        gpio[i].INDR ^= (0xffffu & ~expected[i]);
    scan(0);
    assert(length == 0);
    puts("PASS: " DEVICE_NAME);
}
