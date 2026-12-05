#include <stdio.h>
#include <stdint.h>

#include "smath.h"
#include "LFSR.h"
#include "FSM.h"

int main()
{
    uint32_t s[10] = {
        0x12345678,
        0x23456789,
        0x3456789A,
        0x456789AB,
        0x56789ABC,
        0x6789ABCD,
        0x789ABCDE,
        0x89ABCDEF,
        0x9ABCDEF0,
        0xABCDEF01
    };

    FSM_State fsm;
    uint32_t f;
    int i, buoc;

    /* Khoi tao FSM */
    FSM_init(&fsm);

    printf("===== TRANG THAI BAN DAU =====\n");

    for (i = 0; i < 10; i++)
    {
        printf("s[%d] = %08X\n", i, (unsigned int)s[i]);
    }

    printf("R1 = %08X\n", (unsigned int)fsm.R1);
    printf("R2 = %08X\n", (unsigned int)fsm.R2);

    /* Chay 5 buoc */
    for (buoc = 1; buoc <= 5; buoc++)
    {
        printf("\n===== BUOC %d =====\n", buoc);

        /* Cap nhat FSM va lay dau ra */
        f = FSM_step(&fsm, s);

        /* Cap nhat LFSR */
        LFSR_step(s);

        printf("R1 = %08X\n", (unsigned int)fsm.R1);
        printf("R2 = %08X\n", (unsigned int)fsm.R2);
        printf("f  = %08X\n", (unsigned int)f);

        printf("LFSR: ");

        for (i = 0; i < 10; i++)
        {
            printf("%08X ", (unsigned int)s[i]);
        }

        printf("\n");
    }

    return 0;
}