/* delay.h */
#ifndef DELAY_H
#define DELAY_H

#include "stm32f103xb.h"
#include <stdint.h>

void delay_timer_init(void);
void delay_us(uint32_t us);
void delay_ms(uint32_t ms);

#endif 