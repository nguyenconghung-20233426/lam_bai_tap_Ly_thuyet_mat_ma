#include "des.h"

void feistel_function(const int R[32], const int subkey[48], int out_32[32]) {
    int expanded[48], xored[48], sbox_out[32];
    expand_32_to_48(R, expanded);
    for (int i = 0; i < 48; i++) xored[i] = expanded[i] ^ subkey[i];
    sbox_substitution(xored, sbox_out);
    p_box_permutation(sbox_out, out_32);
}