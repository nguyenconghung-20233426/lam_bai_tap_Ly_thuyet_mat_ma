#include "des.h"
void des_encrypt(const char plain_hex[16], const char key_hex[16], char out_cipher[17], int print_trace) {
    int plain_bits[64], key_bits[64], subkeys[16][48], ip_bits[64], L[32], R[32];
    hex_to_bits64(plain_hex, plain_bits);
    hex_to_bits64(key_hex, key_bits);
    split_64_to_32(ip_bits, L, R);

    for (int round = 0; round < 16; round++) {
        int temp_R[32];
        for (int i = 0; i < 32; i++) temp_R[i] = R[i];
        feistel_function(R, subkeys[round], R);
        for (int i = 0; i < 32; i++) R[i] ^= L[i];
        for (int i = 0; i < 32; i++) L[i] = temp_R[i];

        if (print_trace) {
            printf("Round %2d: L = ", round + 1);
            for (int i = 0; i < 32; i++) printf("%d", L[i]);
            printf(", R = ");
            for (int i = 0; i < 32; i++) printf("%d", R[i]);
            printf("\n");
        }
    }

    int pre_output[64];
    join_32_to_4(R, L, pre_output); // Note the order: R then L
    final_permutation(pre_output, ip_bits);
    bits64_to_hex(ip_bits, 64, out_cipher);
}