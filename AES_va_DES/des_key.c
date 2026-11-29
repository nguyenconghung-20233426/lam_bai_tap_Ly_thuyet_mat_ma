#include "des.h"

static const int PC1[56] = {
    57, 49, 41, 33, 25, 17, 9, 1, 58, 50, 42, 34, 26, 18,
    10, 2, 59, 51, 43, 35, 27, 19, 11, 3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15, 7, 62, 54, 46, 38, 30, 22,
    14, 6, 61, 53, 45, 37, 29, 21, 13, 5, 28, 20, 12, 4
};

static const int PC2[48] = {
    14, 17, 11, 24, 1, 5, 3, 28, 15, 6, 21, 10, 23, 19, 12, 4,
    26, 8, 16, 7, 27, 20, 13, 2, 41, 52, 31, 37, 47, 55, 30, 40,
    51, 45, 33, 48, 44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32
};

static const int SHIFT[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};
void left_shift_bits(int *bits, int len, int shift) {
    int temp[2];
    for (int s = 0; s < shift; s++) {
        temp[0] = bits[0];
        temp[1] = bits[len / 2];
        for (int i = 0; i < len / 2 - 1; i++) {
            bits[i] = bits[i + 1];
            bits[i + len / 2] = bits[i + len / 2 + 1];
        }
        bits[len / 2 - 1] = temp[0];
        bits[len - 1] = temp[1];
    }
}
void generate_subkeys(const int key_bits[64], int subkeys[16][48]) {
    int permuted_key[56];
    permute(key_bits, permuted_key, PC1, 56);

    int C[28], D[28];
    for (int i = 0; i < 28; i++) {
        C[i] = permuted_key[i];
        D[i] = permuted_key[i + 28];
    }

    for (int round = 0; round < 16; round++) {
        left_shift_bits(C, 28, SHIFT[round]);
        left_shift_bits(D, 28, SHIFT[round]);

        int combined[56];
        for (int i = 0; i < 28; i++) {
            combined[i] = C[i];
            combined[i + 28] = D[i];
        }

        permute(combined, subkeys[round], PC2, 48);
    }
}