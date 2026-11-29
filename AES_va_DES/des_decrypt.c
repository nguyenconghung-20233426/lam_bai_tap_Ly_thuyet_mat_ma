#include "des.h"

void des_decrypt_block(const unsigned char in_block[8], const unsigned char key[8], unsigned char out_block[8], FILE *log_file) {
    int bits[64], ip_bits[64], key_bits[64], subkeys[16][48];
    int L[32], R[32], new_R[32], f_res[32], pre_fp[64], plain_bits[64];
    char hex_L[9], hex_R[9], hex_K[13], hex_out[17];

    bytes8_to_bits64(in_block, bits);
    initial_permutation(bits, ip_bits);
    split_64_to_32(ip_bits, L, R);

    bytes8_to_bits64(key, key_bits);
    generate_subkeys(key_bits, subkeys);

   