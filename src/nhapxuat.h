#ifndef NHAPXUAT_H
#define NHAPXUAT_H

/* nhapxuat.h
   Nhom ham nhap lieu dung chung, co kiem tra hop le, dung lai o nhieu module.
*/

// Ham nhap so nguyen duong
int nhapSoNguyenDuong(const char *thongBao);

// Ham nhap so nguyen khong am, dung cho ngan sach du an
long long nhapSoNguyenKhongAm(const char *thongBao);

/* Ham nhap ma, cho phep so nguyen, chu, hoac ket hop ca chu va so. Khong duoc de trong,
   khong chua khoang trang hay ky tu dac biet. */
void nhapMaCode(const char *thongBao, char *ma);

#endif
