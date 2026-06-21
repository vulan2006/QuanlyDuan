#include <stdio.h>
#include <string.h>
#include "dungchung.h"
#include "nhapxuat.h"
#include "nhanvien.h"
#include "duan.h"
#include "baocao.h"

// 4. Bao cao tien do & chi phi
void  baoCaoDuAn() {
    if(soDuAn == 0) {
        printf("Chua co du an nao\n");
        return;
    }
    danhSachDuAn();
    char ID_DuAn[20];
    nhapMaCode("Nhap ma du an ban muon xem bao cao: ", ID_DuAn);
    if(timDuAn(ID_DuAn) == -1){
        printf("Du an khong ton tai.\n");
        return;
    }
    // Tinh tien do cong viec
    int tongSoCV = 0;
    int soCVHoanThanh = 0;
    for (int i = 0; i < soCongViec; i++ ){
        if(strcmp(cv[i].maDuAn, ID_DuAn) == 0){
            tongSoCV++;
            if(cv[i].trangThai == 1){
                soCVHoanThanh++;
            }
        }
    }
    double tienDo = 0.0;
    if(tongSoCV > 0) {
        tienDo = ((double)soCVHoanThanh/tongSoCV)*100;
    }
    /* Tinh tong chi phi nhan cong: duyet tung timesheet, loc theo du an,
      roi lay so gio lam * don gia/gio cua nhan vien tuong ung.
      Don gia phan loai theo vai tro (BA/Dev/Test) lay tu struct nhanVien. */
    double tongChiPhi = 0.0;
    for(int i = 0; i < soLichTrinh; i++ ){
        int maCV = timCongViec(ts[i].maCongViec);
        if(maCV != -1 && strcmp(cv[maCV].maDuAn, ID_DuAn) == 0){
            int maNV = timNhanVien(ts[i].maNhanVien);
            if(maNV != -1){
                double chiPhi = (double)ts[i].soGioLam * nv[maNV].donGiaTheoGio;
                tongChiPhi += chiPhi;
            }
        }

    }
    // In ra man hinh bao cao
    int viTri = timDuAn(ID_DuAn);
    printf("DU AN: %s\n", da[viTri].tenDuAn);
    printf("KHACH HANG: %s\n", da[viTri].tenKhachHang);
    printf("NGAN SACH: %lld\n", da[viTri].nganSach);
    printf("NGAY BAT DAU: %s\n", da[viTri].ngayBatDau);
    printf("NGAY KET THUC: %s\n\n", da[viTri].ngayKetThuc);
    printf("1. TIEN DO: \n");
    printf(" -Tong so cong viec: %d\n", tongSoCV);
    printf(" -Cong viec da hoan thanh: %d\n", soCVHoanThanh);
    printf(" -Tien do (%%): %.1f\n\n", tienDo);
    printf("2. CHI PHI NGUON LUC:\n");
    printf(" -Ngan sach du kien: %lld VND\n", da[viTri].nganSach);
    printf(" -Tong chi phi nhan cong hien tai: %.0f VND\n\n", tongChiPhi);
}
