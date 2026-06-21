/* HE THONG QUAN LY CONG VIEC DU AN
   Du lieu duoc luu/doc tu file "data.txt" (dinh dang text, moi truong mot dong).
   Nhan vien duoc khoi tao co dinh trong ham danhSachNhanVien().
   Cac mang toan cuc luu du lieu trong RAM; goi luuDuLieu() khi thoat de ghi xuong file.

   CAU TRUC MODULE (xem file tuong ung trong thu muc src/):
     dungchung.h         - hang so, struct, khai bao extern bien toan cuc
     ngaythang.h/.cpp    - xu ly va kiem tra ngay thang
     nhapxuat.h/.cpp     - nhap lieu dung chung (so nguyen, ma code...)
     luutru.h/.cpp       - doc/ghi file data.txt
     nhanvien.h/.cpp     - khoi tao nhan vien + cac ham tim kiem dung chung
     duan.h/.cpp         - chuc nang 1 & 5 (them moi / sua / xoa du an)
     congviec.h/.cpp     - chuc nang 2 & 6 (tao / sua / xoa cong viec)
     timesheet.h/.cpp    - chuc nang 3 (ghi nhan / sua / xoa timesheet)
     baocao.h/.cpp       - chuc nang 4 (bao cao tien do va chi phi)
     main.cpp            - bien toan cuc + vong lap menu chinh (file nay)
*/

#include <stdio.h>
#include "dungchung.h"
#include "luutru.h"
#include "nhanvien.h"
#include "duan.h"
#include "congviec.h"
#include "timesheet.h"
#include "baocao.h"

// BIEN TOAN CUC (dinh nghia thuc te - duy nhat mot noi trong toan chuong trinh)
nhanVien nv[soNhanVienToiDa];
int soNhanVien = 0;

duAn da[soDuAnToiDa];
int soDuAn = 0;

congViec cv[soCongViecToiDa];
int soCongViec = 0;

timesheet ts[soLichTrinhToiDa];
int soLichTrinh = 0;

int main(){
    /* Thu tu khoi dong quan trong:
      1. danhSachNhanVien(): khoi tao mang nv[] truoc
      2. docDuLieu(): doc file, cac du an/cong viec co the tham chieu den nv[]
      Neu dao nguoc thu tu, timNhanVien() co the tra ve -1 sai khi doc file. */
    danhSachNhanVien();
    docDuLieu();
    char chonCT;
    do {
        printf(" \n HE THONG QUAN LY CONG VIEC DU AN\n");
        printf("  0. Thoat chuong trinh\n");
        printf("  1. Them moi du an\n");
        printf("  2. Tao & Giao cong viec\n");
        printf("  3. Chinh sua & ghi nhan timesheet\n");
        printf("  4. Bao cao tien do va chi phi\n");
        printf("  5. Chinh sua du an\n");
        printf("  6. Chinh sua cong viec\n");
        printf("Chon chuc nang: ");
        scanf("%s", &chonCT);
        switch (chonCT) {
            case '0':
                luuDuLieu();
                printf("Du lieu da duoc luu vao file data.txt.\n");
                printf("Da thoat chuong trinh.\n");
                break;
            case '1':
                themMoiDuAn();
                break;
            case '2':
                taoCongViec();
                break;
            case '3':
                ghiNhanTimesheet();
                break;
            case '4':
                baoCaoDuAn();
                break;
            case '5':
                quanLyDuAn();
                break;
            case '6':
                quanLyCongViec();
                break;
            default:
                printf("Lua chon khong hop le. Vui long chon lai (0-6).\n");
                break;
        }
    } while (chonCT != '0');
    return 0;
}
