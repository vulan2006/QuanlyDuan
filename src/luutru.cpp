#include <stdio.h>
#include "dungchung.h"
#include "luutru.h"

/* Ghi toan bo du lieu tu RAM xuong file "data.txt".
   Dinh dang: moi section bat dau bang so luong ban ghi, tiep theo la tung truong
   moi truong tren mot dong (de doc lai bang fscanf %[^\n]).
   Ham nay duoc goi duy nhat khi nguoi dung chon thoat (case 0 trong main). */
void luuDuLieu() {
    FILE *f = fopen("data.txt", "w");
    if (f == NULL) {
        printf("Khong the mo file.\n");
        return;
    }

    // Luu danh sach Du An
    fprintf(f, "%d\n", soDuAn);
    for (int i = 0; i < soDuAn; i++) {
        fprintf(f, "%s\n",  da[i].maDuAn);
        fprintf(f, "%s\n",  da[i].tenDuAn);
        fprintf(f, "%s\n",  da[i].tenKhachHang);
        fprintf(f, "%lld\n",  da[i].nganSach);
        fprintf(f, "%s\n",  da[i].ngayBatDau);
        fprintf(f, "%s\n",  da[i].ngayKetThuc);
        fprintf(f, "%d\n",  da[i].soNVDuAn);
        for (int j = 0; j < da[i].soNVDuAn; j++) {
            fprintf(f, "%d\n", da[i].danhSachNVDuAn[j]);
        }
    }

    // Luu danh sach Cong Viec
    fprintf(f, "%d\n", soCongViec);
    for (int i = 0; i < soCongViec; i++) {
        fprintf(f, "%s\n",  cv[i].maCongViec);
        fprintf(f, "%s\n",  cv[i].maDuAn);
        fprintf(f, "%d\n",  cv[i].maNhanVien);
        fprintf(f, "%s\n",  cv[i].tenCongViec);
        fprintf(f, "%s\n",  cv[i].loaiCongViec);
        fprintf(f, "%d\n",  cv[i].thoiLuong);
        fprintf(f, "%d\n",  cv[i].trangThai);
        fprintf(f, "%s\n",  cv[i].ngayBatDau);
        fprintf(f, "%s\n",  cv[i].ngayKetThuc);
    }

    // Luu danh sach Timesheet
    fprintf(f, "%d\n", soLichTrinh);
    for (int i = 0; i < soLichTrinh; i++) {
        fprintf(f, "%s\n",    ts[i].maTimesheet);
        fprintf(f, "%s\n",    ts[i].maCongViec);
        fprintf(f, "%d\n",    ts[i].maNhanVien);
        fprintf(f, "%s\n",    ts[i].ngayGhiNhan);
        fprintf(f, "%d\n",    ts[i].soGioLam);
    }

    fclose(f);
}

/* Doc du lieu tu file "data.txt" vao cac mang toan cuc.
  Neu file chua ton tai, ham ket thuc im lang khong bao loi.
  Thu tu doc phai khop chinh xac voi thu tu ghi trong luuDuLieu(). */
void docDuLieu() {
    FILE *f = fopen("data.txt", "r");
    if (f == NULL) {
        // File chua ton tai (lan dau chay chuong trinh) tiep tuc voi du lieu rong
        return;
    }

    // Doc danh sach Du An
    if (fscanf(f, "%d\n", &soDuAn) == 1) {
        for (int i = 0; i < soDuAn; i++) {
            fscanf(f, " %[^\n]\n", da[i].maDuAn);
            fscanf(f, " %[^\n]\n", da[i].tenDuAn);
            fscanf(f, " %[^\n]\n", da[i].tenKhachHang);
            fscanf(f, "%lld\n", &da[i].nganSach);
            fscanf(f, " %[^\n]\n", da[i].ngayBatDau);
            fscanf(f, " %[^\n]\n", da[i].ngayKetThuc);
            fscanf(f, "%d\n", &da[i].soNVDuAn);
            for (int j = 0; j < da[i].soNVDuAn; j++) {
                fscanf(f, "%d\n", &da[i].danhSachNVDuAn[j]);
            }
        }
    }

    // Doc danh sach Cong Viec
    if (fscanf(f, "%d\n", &soCongViec) == 1) {
        for (int i = 0; i < soCongViec; i++) {
            fscanf(f, " %[^\n]\n", cv[i].maCongViec);
            fscanf(f, " %[^\n]\n", cv[i].maDuAn);
            fscanf(f, "%d\n", &cv[i].maNhanVien);
            fscanf(f, " %[^\n]\n", cv[i].tenCongViec);
            fscanf(f, " %[^\n]\n", cv[i].loaiCongViec);
            fscanf(f, "%d\n", &cv[i].thoiLuong);
            fscanf(f, "%d\n", &cv[i].trangThai);
            fscanf(f, " %[^\n]\n", cv[i].ngayBatDau);
            fscanf(f, " %[^\n]\n", cv[i].ngayKetThuc);
        }
    }

    // Doc danh sach Timesheet
    if (fscanf(f, "%d\n", &soLichTrinh) == 1) {
        for (int i = 0; i < soLichTrinh; i++) {
            fscanf(f, " %[^\n]\n", ts[i].maTimesheet);
            fscanf(f, " %[^\n]\n", ts[i].maCongViec);
            fscanf(f, "%d\n", &ts[i].maNhanVien);
            fscanf(f, " %[^\n]\n", ts[i].ngayGhiNhan);
            fscanf(f, "%d\n",  &ts[i].soGioLam);
        }
    }
    fclose(f);
    printf("Da tai du lieu cu tu file data.txt thanh cong.\n\n");
}
