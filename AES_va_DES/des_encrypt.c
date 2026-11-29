
    #include "des.h"

void des_encrypt_block(const unsigned char in_block[8], const unsigned char key[8], unsigned char out_block[8], FILE *log_file) {
    int bits[64], ip_bits[64], key_bits[64], subkeys[16][48];
    int L[32], R[32], new_R[32], f_res[32], pre_fp[64], cipher_bits[64];
    char hex_L[9], hex_R[9], hex_K[13], hex_out[17];

    bytes8_to_bits64(in_block, bits);
    initial_permutation(bits, ip_bits);
    split_64_to_32(ip_bits, L, R);

    bytes8_to_bits64(key, key_bits);
    generate_subkeys(key_bits, subkeys);

    if (log_file) {
        bits64_to_hex(L, 32, hex_L);
        bits64_to_hex(R, 32, hex_R);
        fprintf(log_file, "  [DES Encrypt] Sau IP: L0=%s | R0=%s\n", hex_L, hex_R);
    }

    for (int r = 0; r < 16; r++) {
        feistel_function(R, subkeys[r], f_res);
        for (int i = 0; i < 32; i++) {
            new_R[i] = L[i] ^ f_res[i];
            L[i] = R[i];
            R[i] = new_R[i];
        }
        if (log_file) {
            bits64_to_hex(subkeys[r], 48, hex_K);
            bits64_to_hex(L, 32, hex_L);
            bits64_to_hex(R, 32, hex_R);
            fprintf(log_file, "  Vong %02d | K%02d=%s | L=%s | R=%s\n", r + 1, r + 1, hex_K, hex_L, hex_R);
        }
    }

    join_32_to_64(R, L, pre_fp);
    final_permutation(pre_fp, cipher_bits);
    bits64_to_bytes8(cipher_bits, out_block);

    if (log_file) {
        bits64_to_hex(cipher_bits, 64, hex_out);
        fprintf(log_file, "  => Ban ma khoi (Sau FP): %s\n\n", hex_out);
    }
}
