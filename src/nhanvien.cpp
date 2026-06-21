#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nhanvien.h"

/* Khoi tao danh sach nhan vien co dinh.
  Ham nay duoc goi MOT LAN duy nhat dau main(), truoc docDuLieu().
  Nhan vien khong duoc luu xuong file moi lan chay chuong trinh
  danh sach nay duoc tai lai tu day. */
void danhSachNhanVien() {
    nv[0] = (nhanVien){1, "Vu Hoang Lan", "BA", 30000};
    nv[1] = (nhanVien){2, "Nguyen Minh Thang", "Dev", 40000};
    nv[2] = (nhanVien){3, "Tran Huu Hiep", "Test", 50000};
    nv[3] = (nhanVien){4, "Pham Duy Anh", "Dev", 45000};
    nv[4] = (nhanVien){5, "Pham Tuan Anh", "Test", 40000};
    nv[5] = (nhanVien){6, "Duong Quoc Huy", "BA", 60000};

    soNhanVien = 6;
}

// Tim kiem vi tri cua nhan vien
int timNhanVien(int ID_NhanVien) {
    for (int i = 0; i < soNhanVien; i++) {
        if (nv[i].maNhanVien == ID_NhanVien) return i; // Neu tim thay tra ve i
    }
    return -1; //Neu khong tim thay tra ve -1
}

// Tim kiem vi tri cua du an
int timDuAn(const char *ID_DuAn) {
    for (int i = 0; i < soDuAn; i++) {
        if (strcmp(da[i].maDuAn, ID_DuAn) == 0) return i;
    }
    return -1;
}

// Tim kiem vi tri cong viec
int timCongViec(const char *ID_CongViec) {
    for (int i = 0; i < soCongViec; i++) {
        if (strcmp(cv[i].maCongViec, ID_CongViec) == 0) return i;
    }
    return -1;
}

// Tim kiem vi tri timesheet
int timTimesheet(const char *ID_Timesheet) {
    for (int i = 0; i < soLichTrinh; i++) {
        if (strcmp(ts[i].maTimesheet, ID_Timesheet) == 0) return i;
    }
    return -1;
}

/* Kiem tra xem nhan vien co ma maNV da nam trong danh sach tham gia du an d chua.
   Dung de: tranh trung lap khi nhap, rang buoc khi phan cong cong viec. */
int nvDaTrongDuAn(duAn *d, int maNV) {
    for (int i = 0; i < d->soNVDuAn; i++) {
        if (d->danhSachNVDuAn[i] == maNV) return 1;
    }
    return 0;
}

// Ham hien thi danh sach nhan vien trong du an
void hienThiNVDuAn(duAn *d) {
    if (d->soNVDuAn == 0) {
        printf("  (Chua co nhan vien nao trong du an)\n");
        return;
    }
    for (int i = 0; i < d->soNVDuAn; i++) {
        int idx = timNhanVien(d->danhSachNVDuAn[i]);
        if (idx != -1) {
            printf(" Ma NV: %d | Ten: %s | Vai tro: %s | Don gia: %d VND/gio\n",
       nv[idx].maNhanVien,
       nv[idx].tenNhanVien, nv[idx].vaiTro, nv[idx].donGiaTheoGio);
        }
    }
}

// Ham nhap danh sach nhan vien cho du an
void nhapDanhSachNVDuAn(duAn *d) {
    printf("\nThem nhan vien vao du an\n");
    printf("Danh sach nhan vien he thong:\n");
    for (int i = 0; i < soNhanVien; i++) {
        printf("  Ma NV: %d | Ten: %s | Vai tro: %s | Don gia: %d VND/gio\n",
               nv[i].maNhanVien, nv[i].tenNhanVien,
               nv[i].vaiTro, nv[i].donGiaTheoGio);
    }
    printf("Nhap ma nhan vien de them (nhap 0 de ket thuc):\n");
    while (d->soNVDuAn < soNVTrongDuAnToiDa) {
        char buf[20];
        printf("  Ma NV: ");
        scanf(" %19s", buf);
        int maNV = atoi(buf);
        if (maNV == 0) break;
        if (timNhanVien(maNV) == -1) {
            printf("  Nhan vien ma %d khong ton tai trong he thong.\n", maNV);
            continue;
        }
        if (nvDaTrongDuAn(d, maNV)) {
            printf("  Nhan vien nay da co trong du an.\n");
            continue;
        }
        d->danhSachNVDuAn[d->soNVDuAn++] = maNV;
        int idx = timNhanVien(maNV);
        printf("  Da them: %s (%s)\n", nv[idx].tenNhanVien, nv[idx].vaiTro);
    }
    if (d->soNVDuAn >= soNVTrongDuAnToiDa)
        printf("Da dat so nhan vien toi da trong du an (%d nguoi).\n", soNVTrongDuAnToiDa);
}
