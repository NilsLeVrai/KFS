#include "timer.h"


static volatile uint32_t counter = 0;

void ksleep(uint32_t ms) {
    uint32_t start = counter + ms;
    while (counter < start);
}

static void irq0_handler(registers_t* regs) {
    counter++;
}

void timer_init() {
    port_byte_out(0x43, 0x36);
    port_byte_out(0x40, 1193 & 0xFF);
    port_byte_out(0x40, 1193 >> 8);
    register_interrupt_handler(IRQ0, irq0_handler);
}

/* void sleep() {

} */

