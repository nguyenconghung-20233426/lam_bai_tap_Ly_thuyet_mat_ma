

#include <stdio.h>
#include "modes.h"

static void fprint_hex_bytes(FILE *f, const unsigned char *data, int len) {
    for (int i = 0; i < len; i++) {
        fprintf(f, "%02X", data[i]);
    }
}

// =========================================================================
// 1. CHẾ ĐỘ CBC CHO DES (PKCS#7 Padding)
// =========================================================================
int des_cbc_encrypt(const unsigned char *plaintext, int plain_len, const unsigned char key[8], const unsigned char iv[8], unsigned char *out_cipher, FILE *log_file) {
    int pad_len = 8 - (plain_len % 8);
    int total_len = plain_len + pad_len;
    unsigned char prev_block[8], block[8], xored[8], cipher_block[8];

    for (int i = 0; i < 8; i++) prev_block[i] = iv[i];

    for (int offset = 0; offset < total_len; offset += 8) {
        for (int i = 0; i < 8; i++) {
            block[i] = (offset + i < plain_len) ? plaintext[offset + i] : (unsigned char)pad_len;
            xored[i] = block[i] ^ prev_block[i];
        }
        if (log_file) {
            fprintf(log_file, "[DES-CBC Encrypt] Khoi %d | XOR truoc=", offset / 8 + 1);
            fprint_hex_bytes(log_file, xored, 8);
            fprintf(log_file, "\n");
        }
        des_encrypt_block(xored, key, cipher_block, log_file);
        for (int i = 0; i < 8; i++) {
            out_cipher[offset + i] = cipher_block[i];
            prev_block[i] = cipher_block[i];
        }
    }
    return total_len;
}

int des_cbc_decrypt(const unsigned char *ciphertext, int cipher_len, const unsigned char key[8], const unsigned char iv[8], unsigned char *out_plain, FILE *log_file) {
    if (cipher_len <= 0 || cipher_len % 8 != 0) return -1;
    unsigned char prev_block[8], cipher_block[8], dec_block[8];

    for (int i = 0; i < 8; i++) prev_block[i] = iv[i];

    for (int offset = 0; offset < cipher_len; offset += 8) {
        for (int i = 0; i < 8; i++) cipher_block[i] = ciphertext[offset + i];
        des_decrypt_block(cipher_block, key, dec_block, log_file);
        for (int i = 0; i < 8; i++) {
            out_plain[offset + i] = dec_block[i] ^ prev_block[i];
            prev_block[i] = cipher_block[i];
        }
    }

    int pad_len = out_plain[cipher_len - 1];
    if (pad_len < 1 || pad_len > 8) return -1;
    int plain_len = cipher_len - pad_len;
    out_plain[plain_len] = '\0';
    return plain_len;
}

// =========================================================================
// 2. CHẾ ĐỘ CTR CHO DES (Bộ đếm Counter)
// =========================================================================
static void increment_counter64(unsigned char counter[8]) {
    for (int i = 7; i >= 0; i--) {
        if (++counter[i] != 0) break;
    }
}

int des_ctr_encrypt(const unsigned char *plaintext, int plain_len, const unsigned char key[8], const unsigned char nonce_iv[8], unsigned char *out_cipher, FILE *log_file) {
    unsigned char counter[8], keystream[8];
    for (int i = 0; i < 8; i++) counter[i] = nonce_iv[i];

    for (int offset = 0; offset < plain_len; offset += 8) {
        if (log_file) {
            fprintf(log_file, "[DES-CTR] Khoi %d | Counter=", offset / 8 + 1);
            fprint_hex_bytes(log_file, counter, 8);
            fprintf(log_file, "\n");
        }
        des_encrypt_block(counter, key, keystream, log_file);
        int chunk = (plain_len - offset < 8) ? (plain_len - offset) : 8;
        for (int i = 0; i < chunk; i++) {
            out_cipher[offset + i] = plaintext[offset + i] ^ keystream[i];
        }
        increment_counter64(counter);
    }
    return plain_len;
}

int des_ctr_decrypt(const unsigned char *ciphertext, int cipher_len, const unsigned char key[8], const unsigned char nonce_iv[8], unsigned char *out_plain, FILE *log_file) {
    int len = des_ctr_encrypt(ciphertext, cipher_len, key, nonce_iv, out_plain, log_file);
    out_plain[len] = '\0';
    return len;
}
