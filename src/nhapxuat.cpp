#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nhapxuat.h"

// Ham nhap so nguyen duong
int nhapSoNguyenDuong(const char *thongBao) {
    char buf[50];
    int ket_qua, hopLe;
    do {
        hopLe = 1;
        printf("%s", thongBao);
        scanf(" %49s", buf);
        for (int k = 0; buf[k]; k++) {
            if (buf[k] < '0' || buf[k] > '9') { hopLe = 0; break; }
        }
        if (!hopLe) { printf("Phai la so nguyen duong. Vui long nhap lai.\n"); continue; }
        ket_qua = atoi(buf);
        if (ket_qua <= 0) { printf("Phai la so nguyen duong. Vui long nhap lai.\n"); hopLe = 0; }
    } while (!hopLe);
    return ket_qua;
}

// Ham nhap so nguyen khong am, dung cho ngan sach du an
long long nhapSoNguyenKhongAm(const char *thongBao) {
    char buf[50];
    long long ket_qua;
    int hopLe;
    do {
        hopLe = 1;
        printf("%s", thongBao);
        scanf(" %49s", buf);
        for (int k = 0; buf[k]; k++) {
            if (buf[k] < '0' || buf[k] > '9') { hopLe = 0; break; }
        }
        if (!hopLe) { printf("Phai la so nguyen >= 0. Vui long nhap lai.\n"); continue; }
        ket_qua = atoll(buf);
    } while (!hopLe);
    return ket_qua;
}

/*Ham nhap ma, cho phep so nguyen, chu, hoac ket hop ca chu va so. Khong duoc de trong,
khong chua khoang trang hay ky tu dac biet.*/
void nhapMaCode(const char *thongBao, char *ma) {
    int hopLe;
    do {
        hopLe = 1;
        printf("%s", thongBao);
        scanf(" %19[^\n]", ma);
        if (strlen(ma) == 0) {
            hopLe = 0;
        } else {
            for (int k = 0; ma[k]; k++) {
                if (!((ma[k] >= '0' && ma[k] <= '9') ||
                      (ma[k] >= 'A' && ma[k] <= 'Z') ||
                      (ma[k] >= 'a' && ma[k] <= 'z'))) {
                    hopLe = 0;
                    break;
                }
            }
        }
        if (!hopLe) {
            printf("Ma khong hop le.\n");
        }
    } while (!hopLe);
}
