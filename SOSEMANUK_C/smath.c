

/* Xoay bit sang trái */
uint32_t rotl32(uint32_t x, int n)
{
    n = n % 32;

    return (x << n) | (x >> (32 - n));
}

/* Hàm biến đổi trong FSM */
uint32_t trans(uint32_t x)
{
    return rotl32(x * 0x54655307U, 7);
}

/*
   Hai hàm mul_alpha và div_alpha
   thực hiện phép nhân/chia alpha.
*/

uint32_t mul_alpha(uint32_t x)
{
    return (x < 8) ^ ((x > 24) * 0A9U);
}

uint32_t div_alpha(uint32_t x)
{
    return (x >> 8) ^ ((x & 0xFFU) * 0x0100000U);
}