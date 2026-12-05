
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#include "LFSR.h"
#include "smath.h"

/* Test ham khoi tao LFSR */
void test_LFSR_init(void)
{
    uint32_t s[10];
    int i;

    LFSR_init(s);

    for (i = 0; i < 10; i++)
    {
        assert(s[i] == 0);
    }

    printf("[PASS] LFSR_init\n");
}

/* Test mot buoc dich LFSR */
void test_LFSR_step(void)
{
    uint32_t s[10];
    uint32_t old[10];
    uint32_t expected;
    int i;

    /* Gan gia tri mau */
    for (i = 0; i < 10; i++)
    {
        s[i] = (uint32_t)(i + 1);
        old[i] = s[i];
    }

    /* Tinh gia tri mong doi */
    expected = mul_alpha(old[0])
             ^ div_alpha(old[3])
             ^ old[9];

    /* Goi ham can kiem tra */
    LFSR_step(s);

    /* Kiem tra 9 thanh ghi dau */
    for (i = 0; i < 9; i++)
    {
        assert(s[i] == old[i + 1]);
    }

    /* Kiem tra thanh ghi moi */
    assert(s[9] == expected);

    printf("[PASS] LFSR_step\n");
}

int main(void)
{
    printf("===== TEST LFSR =====\n\n");

    test_LFSR_init();
    test_LFSR_step();

    printf("\n===== LFSR TEST PASSED =====\n");

    return 0;
}
