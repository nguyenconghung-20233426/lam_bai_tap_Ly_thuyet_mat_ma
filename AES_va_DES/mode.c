#include "modes.h"
static void xor_blocks(const unsigned char *block1, const unsigned char *block2, unsigned char *out_block, int block_size) {
    for (int i = 0; i < block_size; i++) {
        out_block[i] = block1[i] ^ block2[i];
    }
}
static void increment_counter(unsigned char *counter, int counter_size) {
    for (int i = counter_size - 1; i >= 0; i--) {
        if (++counter[i] != 0) break;
    }
}
# 1 chế độ CBC
int des_cbc_encrypt(const unsigned char *plaintext, int plain_len, const unsigned char key[8], const unsigned char iv[8], unsigned char *out_cipher, FILE *log_file) {
    int block_size = 8;
    int padded_len = ((plain_len + block_size - 1) / block_size) * block_size;
    unsigned char padded_plain[padded_len];
    memcpy(padded_plain, plaintext, plain_len);
    // PKCS#7 padding
    for (int i = plain_len; i < padded_len; i++) {
        padded_plain[i] = (unsigned char)(padded_len - plain_len);
    }

    unsigned char prev_block[block_size];
    memcpy(prev_block, iv, block_size);

    for (int i = 0; i < padded_len; i += block_size) {
        unsigned char xor_block[block_size];
        xor_blocks(&padded_plain[i], prev_block, xor_block, block_size);
        des_encrypt_block(xor_block, key, &out_cipher[i], log_file);
        memcpy(prev_block, &out_cipher[i], block_size);
    }
    return padded_len;
}
int des_cbc_decrypt(const unsigned char *ciphertext, int cipher_len, const unsigned char key[8], const unsigned char iv[8], unsigned char *out_plain, FILE *log_file) {
    if (cipher_len % 8 != 0) return -1; // Cipher length must be multiple of block size
    int block_size = 8;
    unsigned char prev_block[block_size];
    memcpy(prev_block, iv, block_size);

    for (int i = 0; i < cipher_len; i += block_size) {
        unsigned char decrypted_block[block_size];
        des_decrypt_block(&ciphertext[i], key, decrypted_block, log_file);
        xor_blocks(decrypted_block, prev_block, &out_plain[i], block_size);
        memcpy(prev_block, &ciphertext[i], block_size);
    }
    // Remove PKCS#7 padding
    int pad_value = out_plain[cipher_len - 1];
    if (pad_value < 1 || pad_value > block_size) return -1; // Invalid padding
    for (int i = cipher_len - pad_value; i < cipher_len; i++) {
        if (out_plain[i] != pad_value) return -1; // Invalid padding
    }
    return cipher_len - pad_value;
}
void  des_cbc_encrypt_with_logging(const unsigned char *plaintext, int plain_len, const unsigned char key[8], const unsigned char iv[8], unsigned char *out_cipher, FILE *log_file) {
    int padded_len = des_cbc_encrypt(plaintext, plain_len, key, iv, out_cipher, log_file);
    if (log_file) {
        fprintf(log_file, "  [DES CBC Encrypt] Ban ma: ");
        for (int i = 0; i < padded_len; i++) {
            fprintf(log_file, "%02X", out_cipher[i]);
        }
        fprintf(log_file, "\n");
    }
}

