#ifndef DUNGCHUNG_H
#define DUNGCHUNG_H

/* dungchung.h
   File dung chung cho toan bo chuong trinh:
   - Hang so gioi han kich thuoc cac mang tinh
   - Cac struct du lieu: duAn, nhanVien, congViec, timesheet
   - Khai bao extern cho cac bien toan cuc (dinh nghia thuc te dat trong main.cpp)
*/

// Gioi han kich thuoc cac mang tinh
#define soDuAnToiDa 20
#define soNhanVienToiDa 10
#define soNVTrongDuAnToiDa 10   // So nhan vien toi da trong mot du an
#define soCongViecToiDa 50
#define soLichTrinhToiDa 100

// CAU TRUC DU LIEU

// Thong tin mot du an.
/* danhSachNVDuAn: mang luu ma cac nhan vien tham gia (chi nhan vien trong mang nay
    moi duoc phan cong cong viec thuoc du an).
   soNVDuAn: so phan tu hien dung trong danhSachNVDuAn. */
typedef struct {
    char maDuAn[20];
    char tenDuAn[50];
    char tenKhachHang[20];
    long long nganSach;
    char ngayBatDau[12];
    char ngayKetThuc[12];
    int danhSachNVDuAn[soNVTrongDuAnToiDa];
    int soNVDuAn;
} duAn;

/* Thong tin nhan vien. donGiaTheoGio dung de tinh chi phi trong bao cao. */
typedef struct {
    int maNhanVien;
    char tenNhanVien[50];
    char vaiTro[20];        // BA / Dev / Test
    int donGiaTheoGio;      // Don gia (VND/gio)
} nhanVien;

/* Mot cong viec trong du an.
 thoiLuong: so ngay du kien (tinh tu ngayBatDau den ngayKetThuc).
 trangThai: 0 = In Progress, 1 = Done. */
typedef struct {
    char tenCongViec[50];
    char maCongViec[20];
    char maDuAn[20];
    int maNhanVien;
    char loaiCongViec[20];  // BA / DESIGN / CODE / TEST
    int trangThai;
    char ngayBatDau[12];
    char ngayKetThuc[12];
    int thoiLuong;
} congViec;

/* Mot ban ghi timesheet: mot nhan vien lam bao nhieu gio cho mot cong viec.
   maTimesheet duoc sinh tu dong theo format "TS<so thu tu 3 chu so>" (vi du: TS001). */
typedef struct {
    char maTimesheet[20];
    char maCongViec[20];
    int maNhanVien;
    char ngayGhiNhan[12];
    int soGioLam;
} timesheet;

// BIEN TOAN CUC (khai bao extern, dinh nghia trong main.cpp)
extern nhanVien nv[soNhanVienToiDa];
extern int soNhanVien;

extern duAn da[soDuAnToiDa];
extern int soDuAn;

extern congViec cv[soCongViecToiDa];
extern int soCongViec;

extern timesheet ts[soLichTrinhToiDa];
extern int soLichTrinh;

#endif
