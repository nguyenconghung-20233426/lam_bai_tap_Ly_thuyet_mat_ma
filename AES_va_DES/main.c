#include <stdio.h>
#include "des.h"
#include "modes.h"

// Chuyển chuỗi 16 ký tự Hex nhập từ bàn phím thành mảng 8 bytes
static void hex16_to_bytes8(const char hex[17], unsigned char out[8]) {
    for (int i = 0; i < 8; i++) {
        unsigned int val = 0;
        sscanf(&hex[i * 2], "%2x", &val);
        out[i] = (unsigned char)val;
    }
}

// In mảng byte dưới dạng Hex ra cả màn hình và file log
static void print_hex_both(FILE *f, const unsigned char *data, int len) {
    for (int i = 0; i < len; i++) {
        printf("%02X", data[i]);
        if (f) fprintf(f, "%02X", data[i]);
    }
}

// Tính độ dài chuỗi không cần <string.h>
static int get_str_len(const char *str) {
    int len = 0;
    while (str[len] != '\0') len++;
    return len;
}

// Đọc cả dòng văn bản có chứa dấu cách từ bàn phím
static void read_line(char *buf, int max_len) {
    int i = 0;
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (i < max_len - 1) {
            buf[i++] = (char)c;
        }
    }
    buf[i] = '\0';
}

// Hàm chạy cả quá trình Mã hóa -> Giải mã 1 khối 64-bit và in từng vòng
static void run_single_block_trace(const char pt_hex[17], const char key_hex[17], FILE *log_file) {
    unsigned char pt[8], key[8], ct[8], dec[8];
    hex16_to_bytes8(pt_hex, pt);
    hex16_to_bytes8(key_hex, key);

    printf("\n=================================================================\n");
    printf("QUA TRINH 1: MA HOA DES (16 VONG)\n");
    printf("Ban ro (Plaintext) : %s\n", pt_hex);
    printf("Khoa   (Key)       : %s\n", key_hex);
    printf("=================================================================\n");
    // Truyền stdout để in trực tiếp từng vòng ra màn hình
    des_encrypt_block(pt, key, ct, stdout);

    if (log_file) {
        fprintf(log_file, "=== MA HOA DES (PT=%s, KEY=%s) ===\n", pt_hex, key_hex);
        des_encrypt_block(pt, key, ct, log_file);
    }

    printf("=================================================================\n");
    printf("QUA TRINH 2: GIAI MA DES (CHAY NGUOC KHOA K16 -> K1)\n");
    printf("=================================================================\n");
    des_decrypt_block(ct, key, dec, stdout);

    if (log_file) {
        fprintf(log_file, "=== GIAI MA DES (KEY=%s) ===\n", key_hex);
        des_decrypt_block(ct, key, dec, log_file);
    }

    printf(">> TONG KET KHOI 64-BIT:\n");
    printf("   - Ban ro ban dau : %s\n", pt_hex);
    printf("   - Ban ma thu duoc: "); print_hex_both(NULL, ct, 8); printf("\n");
    printf("   - Giai ma lai    : "); print_hex_both(NULL, dec, 8); printf("\n\n");
}

int main(void) {
    FILE *log_file = fopen("output_ket_qua.txt", "w");
    int choice = 0;

    while (1) {
        printf("\n================ MENU KIEM THU THUAT TOAN DES ================\n");
        printf("1. Nhap thu cong 1 khoi 64-bit (Hex) -> In 16 vong Ma hoa & Giai ma\n");
        printf("2. Nhap chuoi Text do dai bat ky -> Chay che do CBC va CTR\n");
        printf("3. Chay Test Vector chuan NIST (PT=0123456789ABCDEF, KEY=133457799BBCDFF1)\n");
        printf("0. Thoat va luu file output_ket_qua.txt\n");
        printf("Chon chuc nang (0-3): ");

        if (scanf("%d", &choice) != 1) break;
        getchar(); // Xóa ký tự Enter còn sót trong bộ đệm

        if (choice == 0) {
            break;
        }
    }