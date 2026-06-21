#ifndef DUAN_H
#define DUAN_H

/* duan.h
   Module quan ly du an: chuc nang 1 (Them moi du an) va chuc nang 5 (Chinh sua du an).
*/

// 1: Them moi du an
void themMoiDuAn();

// Hien thi danh sach cac du an
void danhSachDuAn();

/* Tinh phan tram hoan thanh cua du an dua tren ti le cong viec Done / tong cong viec.
   Tra ve 0.0 neu du an chua co cong viec nao. */
double tinhTienDoDuAn(const char *ID_DuAn);

// 5. Quan ly du an: sua hoac xoa
void quanLyDuAn();

#endif
