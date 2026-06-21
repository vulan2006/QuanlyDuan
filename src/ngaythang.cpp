#include <stdio.h>
#include <string.h>
#include "ngaythang.h"

// Kiem tra nam nhuan
int laNamNhuan(int nam) {
    return (nam % 4 == 0 && nam % 100 != 0) || (nam % 400 == 0);
}

// Lay so ngay trong thang
int soNgayTrongThang(int thang, int nam) {
    int soNgay[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (thang == 2 && laNamNhuan(nam)) return 29;
    return soNgay[thang - 1];
}

// Kiem tra ngay hop le, dinh dang DD/MM/YYYY
// Tra ve 1 neu hop le, 0 neu khong hop le
int kiemTraNgay(const char *ngay) {
    if (strlen(ngay) != 10) return 0;
    if (ngay[2] != '/' || ngay[5] != '/') return 0;

    // Kiem tra toan bo la chu so (tru dau "/")
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (ngay[i] < '0' || ngay[i] > '9') return 0;
    }

    int dd = (ngay[0]-'0')*10 + (ngay[1]-'0');
    int mm = (ngay[3]-'0')*10 + (ngay[4]-'0');
    int yyyy = (ngay[6]-'0')*1000 + (ngay[7]-'0')*100 + (ngay[8]-'0')*10 + (ngay[9]-'0');

    if (mm < 1 || mm > 12) return 0;
    if (yyyy < 1900 || yyyy > 2200) return 0;
    if (dd < 1 || dd > soNgayTrongThang(mm, yyyy)) return 0;

    return 1;
}

/*Doi ngay DD/MM/YYYY thanh so ngay tuyet doi (tinh tu ngay 1/1/1)
De so sanh va tinh khoang cach giua 2 ngay*/
long ngayThanhSo(const char *ngay) {
    int dd = (ngay[0]-'0')*10 + (ngay[1]-'0');
    int mm = (ngay[3]-'0')*10 + (ngay[4]-'0');
    int yyyy = (ngay[6]-'0')*1000 + (ngay[7]-'0')*100 + (ngay[8]-'0')*10 + (ngay[9]-'0');

    // Cong thuc Gregorian de tinh so ngay tuyet doi
    long tongNgay = 0;
    for (int y = 1; y < yyyy; y++) {
        tongNgay += laNamNhuan(y) ? 366 : 365;
    }
    for (int m = 1; m < mm; m++) {
        tongNgay += soNgayTrongThang(m, yyyy);
    }
    tongNgay += dd;
    return tongNgay;
}

/*
  So sanh hai ngay.
  Tra ve  1 neu ngay1 TRUOC ngay2  (ngay1 < ngay2)
           0 neu hai ngay BANG NHAU
          -1 neu ngay1 SAU  ngay2  (ngay1 > ngay2)
 */
int soSanhNgay(const char *ngay1, const char *ngay2) {
    long s1 = ngayThanhSo(ngay1);
    long s2 = ngayThanhSo(ngay2);
    if (s1 < s2) return  1;
    if (s1 == s2) return 0;
    return -1;
}

// Tinh so ngay cua khoang [ngayBD, ngayKT], tinh ca hai dau (cong them 1).
int tinhThoiLuong(const char *ngayBD, const char *ngayKT) {
    return (int)(ngayThanhSo(ngayKT) - ngayThanhSo(ngayBD)) + 1;
}

// Ham nhap ngay hop le, yeu cau nhap lai neu sai dinh dang
void nhapNgayHopLe(const char *thongBao, char *ngay) {
    while (1) {
        printf("%s", thongBao);
        scanf(" %[^\n]", ngay);
        if (kiemTraNgay(ngay)) break;
        printf("Ngay khong hop le. Vui long nhap dung dinh dang (DD/MM/YYYY).\n");
    }
}

// Ham dieu kien ngay bat dau < ngay ket thuc
void nhapCapNgay(const char *thongBaoBD, const char *thongBaoKT,
                 char *ngayBD, char *ngayKT) {
    nhapNgayHopLe(thongBaoBD, ngayBD);
    while (1) {
        nhapNgayHopLe(thongBaoKT, ngayKT);
        if (soSanhNgay(ngayBD, ngayKT) == 1) break;
        printf("Ngay ket thuc phai sau ngay bat dau. Vui long nhap lai.\n");
    }
}
