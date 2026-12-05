#include "LFSR.h"
#include "smath.h"

/* Khoi tao 10 thanh ghi */
void LFSR_init(uint32_t s[10])
{
    for (int i = 0; i < 10; i++) {
        s[i] = 0;
    }
}
void LFSR_step(uint32_t s[10])
{
    uint32_t new_s0 = trans(s[0]) ^ s[3] ^ mul_alpha(s[9]);
    for (int i = 9; i > 0; i--) {
        s[i] = s[i - 1];
    }
    s[0] = new_s0;
}
for (int i = 0; i < 10; i++) {
        s[i] = new_s0;
    }
}