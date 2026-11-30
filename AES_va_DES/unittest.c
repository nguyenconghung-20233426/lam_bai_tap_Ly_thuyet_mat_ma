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
// 2. Kiểm thử Ví dụ 2.40 - Sinh khóa vòng (k1, k2, k16)
void test_vi_du_2_40_sinh_khoa(void) {
    printf("--- 2. KIEM THU SINH KHOA VONG (Vi du 2.40) ---\n");
    int k_bits[64], subkeys[16][48];
    char hex_k1[13], hex_k2[13], hex_k16[13];
    hêx_to_bits64("133457799BBCDFF1", k_bits);
    generate_subkeys(k_bits, subkeys);
    bits48_to_hex(subkeys[0], 48, hex_k1);
    pribntf("  [k1]  Ket qua = %s | Ky vong = 1B02EFFC7072 -> %s\n",
           hex_k1, check_str(hex_k1, "1B02EFFC7072", 12) ? "PASS" : "FAIL");    
    printf("  [k2]  Ket qua = %s | Ky vong = 79AED9DBC9E5 -> %s\n",
           hex_k2, check_str(hex_k2, "79AED9DBC9E5", 12) ? "PASS" : "FAIL");
    bits48_to_hex(subkeys[15], 48, hex_k16);
    printf("  [k16] Ket qua = %s | Ky vong = 3A8D0C7B9D2E -> %s\n\n",
           hex_k16, check_str(hex_k16, "3A8D0C7B9D2E", 12) ? "PASS" : "FAIL");  
           