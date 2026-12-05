
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#include "FSM.h"
#include "smath.h"

/* Test ham khoi tao FSM */
void test_FSM_init(void)
{
    FSM_State fsm;

    FSM_init(&fsm);

    assert(fsm.R1 == 0);
    assert(fsm.R2 == 0);

    printf("[PASS] FSM_init\n");
}

/* Test FSM khi bit cuoi R1 bang 0 */
void test_FSM_step_bit0(void)
{
    uint32_t s[10] = {
        0x12345678, 0x23456789,
        0x3456789A, 0x456789AB,
        0x56789ABC, 0x6789ABCD,
        0x789ABCDE, 0x89ABCDEF,
        0x9ABCDEF0, 0xABCDEF01
    };

    FSM_State fsm;

    uint32_t old_R1 = 0x12345678;
    uint32_t old_R2 = 0x87654321;

    uint32_t expected_R1;
    uint32_t expected_R2;
    uint32_t expected_output;
    uint32_t output;

    fsm.R1 = old_R1;
    fsm.R2 = old_R2;

    /* Bit cuoi R1 = 0, chon s[0] */
    expected_R1 = old_R2 + s[0];
    expected_R2 = trans(old_R1);

    expected_output =
        (s[9] + expected_R1) ^ expected_R2;

    output = FSM_step(&fsm, s);

    assert(fsm.R1 == expected_R1);
    assert(fsm.R2 == expected_R2);
    assert(output == expected_output);

    printf("[PASS] FSM_step - bit cuoi R1 = 0\n");
}

/* Test FSM khi bit cuoi R1 bang 1 */
void test_FSM_step_bit1(void)
{
    uint32_t s[10] = {
        0x12345678, 0x23456789,
        0x3456789A, 0x456789AB,
        0x56789ABC, 0x6789ABCD,
        0x789ABCDE, 0x89ABCDEF,
        0x9ABCDEF0, 0xABCDEF01
    };

    FSM_State fsm;

    uint32_t old_R1 = 0x12345679;
    uint32_t old_R2 = 0x87654321;

    uint32_t expected_R1;
    uint32_t expected_R2;
    uint32_t expected_output;
    uint32_t output;

    fsm.R1 = old_R1;
    fsm.R2 = old_R2;

    /* Bit cuoi R1 = 1, chon s[0] XOR s[7] */
    expected_R1 = old_R2 + (s[0] ^ s[7]);
    expected_R2 = trans(old_R1);

    expected_output =
        (s[9] + expected_R1) ^ expected_R2;

    output = FSM_step(&fsm, s);

    assert(fsm.R1 == expected_R1);
    assert(fsm.R2 == expected_R2);
    assert(output == expected_output);

    printf("[PASS] FSM_step - bit cuoi R1 = 1\n");
}

int main(void)
{
    printf("===== TEST FSM =====\n\n");

    test_FSM_init();
    test_FSM_step_bit0();
    test_FSM_step_bit1();

    printf("\n===== FSM TEST PASSED =====\n");

    return 0;
}
