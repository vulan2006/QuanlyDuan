#ifndef NHANVIEN_H
#define NHANVIEN_H

#include "dungchung.h"

/* nhanvien.h
   Module nhan vien: khoi tao danh sach nhan vien co dinh,
   va nhom ham tim kiem vi tri (dung chung cho nhieu module khac).
*/

// Khoi tao danh sach nhan vien co dinh (goi 1 lan duy nhat dau main())
void danhSachNhanVien();

// Tim kiem vi tri cua nhan vien theo ma. Tra ve -1 neu khong tim thay.
int timNhanVien(int ID_NhanVien);

// Tim kiem vi tri cua du an theo ma. Tra ve -1 neu khong tim thay.
int timDuAn(const char *ID_DuAn);

// Tim kiem vi tri cong viec theo ma. Tra ve -1 neu khong tim thay.
int timCongViec(const char *ID_CongViec);

// Tim kiem vi tri timesheet theo ma. Tra ve -1 neu khong tim thay.
int timTimesheet(const char *ID_Timesheet);

/* Kiem tra xem nhan vien co ma maNV da nam trong danh sach tham gia du an d chua. */
int nvDaTrongDuAn(duAn *d, int maNV);

// Hien thi danh sach nhan vien trong mot du an
void hienThiNVDuAn(duAn *d);

// Nhap danh sach nhan vien cho mot du an (dung khi tao du an moi)
void nhapDanhSachNVDuAn(duAn *d);

#endif
