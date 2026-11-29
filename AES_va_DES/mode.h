#ifndef MODES_H
#define MODES_H

#include <stdio.h>
#include "des.h"

// Chế độ CBC cho DES (Hàm mã hóa & giải mã độc lập, đệm PKCS#7 cho text bất kỳ)
int des_cbc_encrypt(const unsigned char *plaintext, int plain_len, const unsigned char key[8], const unsigned char iv[8], unsigned char *out_cipher, FILE *log_file);
int des_cbc_decrypt(const unsigned char *ciphertext, int cipher_len, const unsigned char key[8], const unsigned char iv[8], unsigned char *out_plain, FILE *log_file);

// Chế độ CTR cho DES (Hàm mã hóa & giải mã độc lập, không cần padding)
int des_ctr_encrypt(const unsigned char *plaintext, int plain_len, const unsigned char key[8], const unsigned char nonce_iv[8], unsigned char *out_cipher, FILE *log_file);
int des_ctr_decrypt(const unsigned char *ciphertext, int cipher_len, const unsigned char key[8], const unsigned char nonce_iv[8], unsigned char *out_plain, FILE *log_file);

#endif