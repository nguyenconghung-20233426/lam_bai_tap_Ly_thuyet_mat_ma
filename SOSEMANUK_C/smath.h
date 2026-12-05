#ifndef SMATH_H
#define SMATH_H

#include <stdint.h>

uint32_t rotl32(uint32_t x, int n);
uint32_t trans(uint32_t x);
uint32_t mul_alpha(uint32_t x);
uint32_t div_alpha(uint32_t x);

#endif