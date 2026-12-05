#ifndef LFSR_H
#define LFSR_H

#include <stdint.h>

void LFSR_init(uint32_t s[10]);
void LFSR_step(uint32_t s[10]);

#endif