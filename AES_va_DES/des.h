#ifndef DES_H
#define DES_H

#include <math.h>

#ifndef DES_H
#define DES_H

#include <stdio.h>
#include <math.h>

// des_utils.c
void hex_to_bits64(const char hex_str[16], int bits[64]);
void bits64_to_hex(const int *bits, int len, char *out_hex);
void bytes8_to_bits64(const unsigned char bytes[8], int bits[64]);
void bits64_to_bytes8(const int bits[64], unsigned char out_bytes[8]);
void split_64_to_32(const int in_64[64], int L[32], int R[32]);
void join_32_to_64(const int L[32], const int R[32], int out_64[64]);

// des_perm.c
void permute(const int *in_bits, int *out_bits, const int *table, int table_len);
void initial_permutation(const int in_64[64], int out_64[64]);
void final_permutation(const int in_64[64], int out_64[64]);
void p_box_permutation(const int in_32[32], int out_32[32]);

// des_sbox.c
void expand_32_to_48(const int R[32], int expanded[48]);
void sbox_substitution(const int in_48[48], int out_32[32]);

// des_key.c
void left_shift_bits(int *bits, int len, int shift);
void generate_subkeys(const int key_bits[64], int subkeys[16][48]);

// des_feistel.c
void feistel_function(const int R[32], const int subkey[48], int out_32[32]);

// des_encrypt.c & des_decrypt.c
void des_encrypt_block(const unsigned char in_block[8], const unsigned char key[8], unsigned char out_block[8], FILE *log_file);
void des_decrypt_block(const unsigned char in_block[8], const unsigned char key[8], unsigned char out_block[8], FILE *log_file);

#endif
#endif
