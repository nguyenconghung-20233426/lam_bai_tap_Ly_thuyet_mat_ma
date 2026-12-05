
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#include "LFSR.h"
#include "FSM.h"

int main(void)
{
    uint32_t s[10];
    FSM_State fsm;
    uint32_t output;
    int i, n;

    printf("===== SOSEMANUK LFSR va FSM =====\n");

    /* Nhap 10 thanh ghi LFSR */
    printf("\nNhap 10 gia tri LFSR (he HEX):\n");

    for (i = 0; i < 10; i++)
    {
        printf("s[%d] = ", i);

        if (scanf("%" SCNx32, &s[i]) != 1)
        {
            printf("Du lieu khong hop le!\n");
            return 1;
        }
    }

    /* Nhap trang thai ban dau FSM */
    printf("\nNhap R1 ban dau (HEX): ");
    if (scanf("%" SCNx32, &fsm.R1) != 1)
    {
        printf("Du lieu khong hop le!\n");
        return 1;
    }

    printf("Nhap R2 ban dau (HEX): ");
    if (scanf("%" SCNx32, &fsm.R2) != 1)
    {
        printf("Du lieu khong hop le!\n");
        return 1;
    }

    /* Nhap so buoc chay */
    printf("\nNhap so buoc muon chay: ");

    if (scanf("%d", &n) != 1 || n < 1)
    {
        printf("So buoc khong hop le!\n");
        return 1;
    }

    printf("\n===== TRANG THAI BAN DAU =====\n");

    for (i = 0; i < 10; i++)
    {
        printf("s[%d] = %08" PRIX32 "\n", i, s[i]);
    }

    printf("R1 = %08" PRIX32 "\n", fsm.R1);
    printf("R2 = %08" PRIX32 "\n", fsm.R2);

    /* Chay LFSR va FSM */
    for (i = 1; i <= n; i++)
    {
        printf("\n===== BUOC %d =====\n", i);

        /* Cap nhat FSM va lay dau ra */
        output = FSM_step(&fsm, s);

        /* Cap nhat LFSR */
        LFSR_step(s);

        printf("R1 = %08" PRIX32 "\n", fsm.R1);
        printf("R2 = %08" PRIX32 "\n", fsm.R2);
        printf("Output = %08" PRIX32 "\n", output);

        printf("LFSR: ");

        for (int j = 0; j < 10; j++)
        {
            printf("%08" PRIX32 " ", s[j]);
        }

        printf("\n");
    }

    return 0;
}
