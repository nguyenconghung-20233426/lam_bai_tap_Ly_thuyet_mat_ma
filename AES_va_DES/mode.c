#include "modes.h"
static void increment_counter64(unsigned char counter[8]) {
    for (int i = 7; i >= 0; i--) {
        counter[i]++;
        if (counter[i] != 0) break;
    }
}

// 1. DES - CHẾ ĐỘ CBC 
int des_cbc_encrypt(const unsigned char *plaintext, int plain_len, const unsigned char key[8], const unsigned char iv[8], unsigned char *out_cipher, FILE *log_file) {
    // Đệm PKCS#7: luôn thêm từ 1 đến 8 byte đệm để tổng độ dài chia hết cho 8
    int pad_len = 8 - (plain_len % 8);
    int total_len = plain_len + pad_len;
    unsigned char prev_block[8], block[8], xored[8], cipher_block[8];

    for (int i = 0; i < 8; i++) prev_block[i] = iv[i];

    for (int offset = 0; offset < total_len; offset += 8) {
        for (int i = 0; i < 8; i++) {
            block[i] = (offset + i < plain_len) ? plaintext[offset + i] : (unsigned char)pad_len;
            xored[i] = block[i] ^ prev_block[i];
        }
        if (log_file) fprintf(log_file, "--- DES-CBC Encrypt Khoi %d ---\n", offset / 8 + 1);
        des_encrypt_block(xored, key, cipher_block, log_file);
        for (int i = 0; i < 8; i++) {
            out_cipher[offset + i] = cipher_block[i];
            prev_block[i] = cipher_block[i];
        }
    }
    return total_len;
}

int des_cbc_decrypt(const unsigned char *ciphertext, int cipher_len, const unsigned char key[8], const unsigned char iv[8], unsigned char *out_plain, FILE *log_file) {
    unsigned char prev_block[8], cipher_block[8], dec_block[8];
    for (int i = 0; i < 8; i++) prev_block[i] = iv[i];

    for (int offset = 0; offset < cipher_len; offset += 8) {
        for (int i = 0; i < 8; i++) cipher_block[i] = ciphertext[offset + i];
        if (log_file) fprintf(log_file, "--- DES-CBC Decrypt Khoi %d ---\n", offset / 8 + 1);
        des_decrypt_block(cipher_block, key, dec_block, log_file);
        for (int i = 0; i < 8; i++) {
            out_plain[offset + i] = dec_block[i] ^ prev_block[i];
            prev_block[i] = cipher_block[i];
        }
    }
    // Gỡ bỏ phần đệm PKCS#7
    int pad_len = out_plain[cipher_len - 1];
    int actual_len = cipher_len - pad_len;
    out_plain[actual_len] = '\0';
    return actual_len;
}
//2 . DES - CHẾ ĐỘ CTR
int des_ctr_encrypt(const unsigned char *plaintext, int plain_len, const unsigned char key[ 
8], const unsigned char iv[8], unsigned char *out_cipher, FILE *log_file) {
    unsigned char counter[8];
    for (int i = 0; i < 8; i++) counter[i] = iv[i];

    for (int offset = 0; offset < plain_len; offset += 8) {
        unsigned char block[8], cipher_block[8];
        int block_size = (plain_len - offset >= 8) ? 8 : (plain_len - offset);
        for (int i = 0; i < block_size; i++) block[i] = plaintext[offset + i];
        if (block_size < 8) for (int i = block_size; i < 8; i++) block[i] = 0;

        if (log_file) fprintf(log_file, "--- DES-CTR Encrypt Khoi %d ---\n", offset / 8 + 1);
        des_encrypt_block(counter, key, cipher_block, log_file);
        for (int i = 0; i < block_size; i++) out_cipher[offset + i] = block[i] ^ cipher_block[i];

        increment_counter64(counter);
    }
    return plain_len;
}   
int des_ctr_decrypt(const unsigned char *ciphertext, int cipher_len, const unsigned char key[8], const unsigned char iv[8], unsigned char *out_plain, FILE *log_file) {
    unsigned char counter[8];
    for (int i = 0; i < 8; i++) counter[i] = iv[i];

    for (int offset = 0; offset < cipher_len; offset += 8) {
        unsigned char block[8], cipher_block[8];
        int block_size = (cipher_len - offset >= 8) ? 8 : (cipher_len - offset);
        for (int i = 0; i < block_size; i++) ;
        if (block_size < 8) for (int i = block_size; i < 8; i++) block[i] = 0;

        if (log_file) fprintf(, "--- DES-CTR Decrypt Khoi %d ---\n", offset / 8 + 1);
        des_encrypt_block(counter, key, cipher_block,);
        for (int i = 0; i < block_size; i++) out_plain[offset + i] = block[i] ^ cipher_block[i];

        increment_counter64(counter);
    }
    return cipher_len;
} 