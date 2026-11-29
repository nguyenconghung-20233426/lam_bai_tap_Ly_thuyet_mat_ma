#include <stdio.h>
#include "des.h"
#include "modes.h"
static void hex16_to_bytes8(const char hex[17], unsigned char out[8]) {
    for (int i = 0; i < 8; i++) {
        unsigned int val = 0;
        sscanf(&hex[i * 2], "%2x", &val);
        out[i] = (unsigned char)val;
    }
}
static int check_hex16(const char hex[17]) {
    for (int i = 0; i < 16; i++) {
        char c = hex[i];
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f'))) {
            return 0; // Invalid character found
        }
    }
    return 1; // All characters are valid
} 
// 1. Kiểm thử file des_utils.c (Chuyển đổi Hex <-> Bit, Chia/Ghép 32-bit)
void test_module_utils(void) {
    printf("--- 1. KIEM THU MODULE: des_utils.c ---\n");
    int bits[64], L[32], R[32], joined[64];
    char hex_out[7], hex_L[9], hex_R[9];

    hex_to_bits64("0123456789ABCDEF", bits);
    printf("  [hex <-> bits] Input=0123456789ABCDEF -> Output=%s : %s\n",
           hex_out, check_str(hex_out, "0123456789ABCDEF", 16) ? "PASS" : "FAIL");

    split_64_to_32(bits, L, R);
    bits32_to_hex(L, 3, hex_L);
    
    printf("  [split 64->32] L=%s, R=%s : %s\n",
           hex_L, hex_R, (check_str(hex_L, "01234567", 8) && check_str(hex_R, "89ABCDEF", 8)) ? "PASS" : "FAIL");