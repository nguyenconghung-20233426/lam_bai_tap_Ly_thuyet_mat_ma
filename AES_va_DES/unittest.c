#include <stdio.h>
#include "des.h"
#include "modes.h"

// Hàm tiện ích so sánh 2 chuỗi ký tự
static int check_str(const char *actual, const char *expected, int len) {
    for (int i = 0; i < len; i++) {
        if (actual[i] != expected[i]) return 0;
    }
    return 1;
}

// 1. Kiểm thử Ví dụ 2.35 - Bước Hoán vị đầu (IP) và Hoán vị cuối (IP^-1 / FP)
void test_vi_du_2_35_hoan_vi(void) {
    printf("--- 1. KIEM THU HOAN VI IP & IP^-1 (Vi du 2.35) ---\n");
    int m_bits[64], ip_bits[64], L0[32], R0[32], fp_bits[64];
    char hex_ip[17], hex_L0[9], hex_R0[9], hex_fp[17];

    // m = 0123456789ABCDEF -> IP(m) = CC00CCFFF0AAF0AA
    hex_to_bits64("0123456789ABCDEF", m_bits);
    initial_permutation(m_bits, ip_bits);
    bits64_to_hex(ip_bits, 64, hex_ip);
    printf("  [IP(m)]   Ket qua = %s | Ky vong = CC00CCFFF0AAF0AA -> %s\n",
           hex_ip, check_str(hex_ip, "CC00CCFFF0AAF0AA", 16) ? "PASS" : "FAIL");

    // Chia đôi: L0 = CC00CCFF, R0 = F0AAF0AA
    split_64_to_32(ip_bits, L0, R0);
    bits64_to_hex(L0, 32, hex_L0);
    bits64_to_hex(R0, 32, hex_R0);
    printf("  [L0, R0]  L0 = %s (CC00CCFF), R0 = %s (F0AAF0AA) -> %s\n",
           hex_L0, hex_R0,
           (check_str(hex_L0, "CC00CCFF", 8) && check_str(hex_R0, "F0AAF0AA", 8)) ? "PASS" : "FAIL");

    // Kiểm tra IP^-1(IP(m)) = m
    final_permutation(ip_bits, fp_bits);
    bits64_to_hex(fp_bits, 64, hex_fp);
    printf("  [IP^-1]   IP^-1(IP(m)) = %s | Ky vong = 0123456789ABCDEF -> %s\n",
           hex_fp, check_str(hex_fp, "0123456789ABCDEF", 16) ? "PASS" : "FAIL");

    // Kiểm tra bước cuối trước IP^-1: (R16, L16) = 0A4CD99543423234 -> c = 85E813540F0AB405
    int pre_fp[64], c_bits[64];
    char hex_c[17];
    hex_to_bits64("0A4CD99543423234", pre_fp);
    final_permutation(pre_fp, c_bits);
    bits64_to_hex(c_bits, 64, hex_c);
    printf("  [IP^-1 c] Input = 0A4CD99543423234 -> c = %s (85E813540F0AB405) -> %s\n\n",
           hex_c, check_str(hex_c, "85E813540F0AB405", 16) ? "PASS" : "FAIL");
/// 2. Kiểm thử Ví dụ 2.40 - Sinh khóa vòng (k1, k2, k16)
void test_vi_du_2_40_sinh_khoa(void) {
    printf("--- 2. KIEM THU SINH KHOA VONG (Vi du 2.40) ---\n");
    int k_bits[64], subkeys[16][48];
    char hex_k1[13], hex_k2[13], hex_k16[13];

    // k = 133457799BBCDFF1
    hex_to_bits64("133457799BBCDFF1", k_bits);
    generate_subkeys(k_bits, subkeys);

    bits64_to_hex(subkeys[0], 48, hex_k1);
    bits64_to_hex(subkeys[1], 48, hex_k2);
    bits64_to_hex(subkeys[15], 48, hex_k16);

    printf("  [k1 ] Ket qua = %s | Ky vong = 1B02EFFC7072 -> %s\n",
           hex_k1, check_str(hex_k1, "1B02EFFC7072", 12) ? "PASS" : "FAIL");
    printf("  [k2 ] Ket qua = %s | Ky vong = 79AED9DBC9E5 -> %s\n",
           hex_k2, check_str(hex_k2, "79AED9DBC9E5", 12) ? "PASS" : "FAIL");
    printf("  [k16] Ket qua = %s | Ky vong = CB3D8B0E17F5 -> %s\n\n",
           hex_k16, check_str(hex_k16, "CB3D8B0E17F5", 12) ? "PASS" : "FAIL");
}

// 3. Kiểm thử chi tiết Vòng 1 của Ví dụ 2.35 (EP, XOR, S-Box, Hoán vị P, Hàm f, L1, R1)
void test_vi_du_2_35_vong_1(void) {
    printf("--- 3. KIEM THU CHI TIET VONG 1 (Vi du 2.35) ---\n");
    int tmp64[64], L0[32], R0[32], k1[48];
    int ep_R0[48], xored[48], sbox_out[32], p_out[32], f_out[32], R1[32];
    char hex_ep[13], hex_xor[13], hex_sbox[9], hex_p[9], hex_f[9], hex_L1[9], hex_R1[9];

    hex_to_bits64("CC00CCFF00000000", tmp64);
    for (int i = 0; i < 32; i++) L0[i] = tmp64[i];

    hex_to_bits64("F0AAF0AA00000000", tmp64);
    for (int i = 0; i < 32; i++) R0[i] = tmp64[i];

    hex_to_bits64("1B02EFFC70720000", tmp64);
    for (int i = 0; i < 48; i++) k1[i] = tmp64[i];

    // Bước 3.1: Phép mở rộng EP(R0) = 7A15557A1555
    expand_32_to_48(R0, ep_R0);
    bits64_to_hex(ep_R0, 48, hex_ep);
    printf("  [EP(R0)]      Ket qua = %s | Ky vong = 7A15557A1555 -> %s\n",
           hex_ep, check_str(hex_ep, "7A15557A1555", 12) ? "PASS" : "FAIL");

    // Bước 3.2: Cộng khóa EP(R0) XOR k1 = 6117BA866527
    for (int i = 0; i < 48; i++) xored[i] = ep_R0[i] ^ k1[i];
    bits64_to_hex(xored, 48, hex_xor);
    printf("  [EP XOR k1]   Ket qua = %s | Ky vong = 6117BA866527 -> %s\n",
           hex_xor, check_str(hex_xor, "6117BA866527", 12) ? "PASS" : "FAIL");

    // Bước 3.3: Qua 8 hộp thế S-Box -> 5C82B597
    sbox_substitution(xored, sbox_out);
    bits64_to_hex(sbox_out, 32, hex_sbox);
    printf("  [S-Box]       Ket qua = %s     | Ky vong = 5C82B597     -> %s\n",
           hex_sbox, check_str(hex_sbox, "5C82B597", 8) ? "PASS" : "FAIL");

    // Bước 3.4: Hoán vị P(5C82B597) -> 234AA9BB
    p_box_permutation(sbox_out, p_out);
    bits64_to_hex(p_out, 32, hex_p);
    printf("  [Hoan vi P]   Ket qua = %s     | Ky vong = 234AA9BB     -> %s\n",
           hex_p, check_str(hex_p, "234AA9BB", 8) ? "PASS" : "FAIL");

    // Bước 3.5: Hàm Feistel f(k1, R0) -> 234AA9BB
    feistel_function(R0, k1, f_out);
    bits64_to_hex(f_out, 32, hex_f);
    printf("  [f(k1, R0)]   Ket qua = %s     | Ky vong = 234AA9BB     -> %s\n",
           hex_f, check_str(hex_f, "234AA9BB", 8) ? "PASS" : "FAIL");

    // Bước 3.6: Cập nhật L1 = R0 = F0AAF0AA, R1 = L0 XOR f(k1, R0) = EF4A6544
    for (int i = 0; i < 32; i++) R1[i] = L0[i] ^ f_out[i];
    bits64_to_hex(R0, 32, hex_L1);
    bits64_to_hex(R1, 32, hex_R1);
    printf("  [Vong 1 L1,R1] L1=%s (F0AAF0AA), R1=%s (EF4A6544) -> %s\n\n",
           hex_L1, hex_R1,
           (check_str(hex_L1, "F0AAF0AA", 8) && check_str(hex_R1, "EF4A6544", 8)) ? "PASS" : "FAIL");
}

// 4. Kiểm thử toàn trình 16 vòng Mã hóa & Giải mã (m -> c -> m)
void test_vi_du_2_35_toan_trinh(void) {
    printf("--- 4. KIEM THU TOAN TRINH 16 VONG (Vi du 2.35) ---\n");
    unsigned char m[8]   = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
    unsigned char k[8]   = {0x13, 0x34, 0x57, 0x79, 0x9B, 0xBC, 0xDF, 0xF1};
    unsigned char c[8], m_dec[8];
    int bits[64];
    char hex_c[17], hex_dec[17];

    des_encrypt_block(m, k, c, NULL);
    bytes8_to_bits64(c, bits);
    bits64_to_hex(bits, 64, hex_c);
    printf("  [Ma hoa 16 vong]  c = %s | Ky vong = 85E813540F0AB405 -> %s\n",
           hex_c, check_str(hex_c, "85E813540F0AB405", 16) ? "PASS" : "FAIL");

    des_decrypt_block(c, k, m_dec, NULL);
    bytes8_to_bits64(m_dec, bits);
    bits64_to_hex(bits, 64, hex_dec);
    printf("  [Giai ma 16 vong] m = %s | Ky vong = 0123456789ABCDEF -> %s\n\n",
           hex_dec, check_str(hex_dec, "0123456789ABCDEF", 16) ? "PASS" : "FAIL");
}

int main(void) {
    printf("================ UNIT TEST VI DU 2.35 & 2.40 (DES) ================\n\n");
    test_vi_du_2_35_hoan_vi();
    test_vi_du_2_40_sinh_khoa();
    test_vi_du_2_35_vong_1();
    test_vi_du_2_35_toan_trinh();
    printf("================ HOAN TAT KIEM TRA ================\n");
    return 0;
}
}
void test_che_do_cbc_ctr(void) {
    printf("--- 6. KIEM THU CHE DO CBC & CTR (modes.c) ---\n");
    unsigned char k[8]  = {0x13, 0x34, 0x57, 0x79, 0x9B, 0xBC, 0xDF, 0xF1};
    unsigned char iv[8] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
    const unsigned char msg[] = "Kiem thu DES CBC va CTR"; // 23 bytes
    int len = 23;
    unsigned char ct[64], pt[64];

    int cbc_len = des_cbc_encrypt(msg, len, k, iv, ct, NULL);
    int p_cbc = des_cbc_decrypt(ct, cbc_len, k, iv, pt, NULL);
    int ok_cbc = (p_cbc == len);
    for (int i = 0; i < len; i++) if (msg[i] != pt[i]) ok_cbc = 0;
    printf("  [DES-CBC] Pad len=%d -> Giai ma khop 100%% -> %s\n", cbc_len, ok_cbc ? "PASS" : "FAIL");

    int ctr_len = des_ctr_encrypt(msg, len, k, iv, ct, NULL);
    int p_ctr = des_ctr_decrypt(ct, ctr_len, k, iv, pt, NULL);
    int ok_ctr = (p_ctr == len);
    for (int i = 0; i < len; i++) if (msg[i] != pt[i]) ok_ctr = 0;
    printf("  [DES-CTR] Out len=%d -> Giai ma khop 100%% -> %s\n\n", ctr_len, ok_ctr ? "PASS" : "FAIL");
int main(void) {
    printf("================ UNIT TEST VI DU 2.35 & 2.40 (DES) ================\n\n");
    test_vi_du_2_35_hoan_vi();
    test_vi_du_2_35_vong_1();
    test_vi_du_2_35_toan_trinh();
    printf("================ HOAN TAT KIEM TRA ================\n");
    return 0;