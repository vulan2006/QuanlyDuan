#ifndef NGAYTHANG_H
#define NGAYTHANG_H

/* ngaythang.h
   Nhom ham xu ly ngay thang.
   Tat ca ngay duoc luu va nhap theo dinh dang DD/MM/YYYY (chuoi 10 ky tu).
*/

// Kiem tra nam nhuan
int laNamNhuan(int nam);

// Lay so ngay trong thang
int soNgayTrongThang(int thang, int nam);

// Kiem tra ngay hop le, dinh dang DD/MM/YYYY
// Tra ve 1 neu hop le, 0 neu khong hop le
int kiemTraNgay(const char *ngay);

// Doi ngay DD/MM/YYYY thanh so ngay tuyet doi (tinh tu ngay 1/1/1)
// De so sanh va tinh khoang cach giua 2 ngay
long ngayThanhSo(const char *ngay);

/*
  So sanh hai ngay.
  Tra ve  1 neu ngay1 TRUOC ngay2  (ngay1 < ngay2)
           0 neu hai ngay BANG NHAU
          -1 neu ngay1 SAU  ngay2  (ngay1 > ngay2)
 */
int soSanhNgay(const char *ngay1, const char *ngay2);

// Tinh so ngay cua khoang [ngayBD, ngayKT], tinh ca hai dau (cong them 1).
int tinhThoiLuong(const char *ngayBD, const char *ngayKT);

// Ham nhap ngay hop le, yeu cau nhap lai neu sai dinh dang
void nhapNgayHopLe(const char *thongBao, char *ngay);

// Ham dieu kien ngay bat dau < ngay ket thuc
void nhapCapNgay(const char *thongBaoBD, const char *thongBaoKT,
                 char *ngayBD, char *ngayKT);

#endif
