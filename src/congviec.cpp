#include <stdio.h>
#include <string.h>
#include "dungchung.h"
#include "ngaythang.h"
#include "nhapxuat.h"
#include "nhanvien.h"
#include "duan.h"
#include "congviec.h"

//2. Tao cong viec
void taoCongViec(){
    if (soDuAn == 0) {
        printf("Chua tao du an.\n");
        return;
    }
    if(soCongViec >= soCongViecToiDa){
        printf("Da dat so luong cong viec toi da.\n");
        return;
    }

    congViec c;
    danhSachDuAn();
    nhapMaCode("\nNhap ma du an cho cong viec nay: ", c.maDuAn);
    if(timDuAn(c.maDuAn) == -1){
        printf("Khong tim thay du an.\n");
        return;
    }
    nhapMaCode("Nhap ma cong viec: ", c.maCongViec);
    if(timCongViec(c.maCongViec) != -1){
        printf("Ma cong viec da ton tai.\n");
        return;
    }
    printf("Nhap ten cong viec: ");
    scanf(" %[^\n]", c.tenCongViec);
    {
        char loaiBuf[20];
        int hopLe;
        do {
            hopLe = 0;
            printf("Nhap loai cong viec (BA/DESIGN/CODE/TEST): ");
            scanf(" %19[^\n]", loaiBuf);
            // Chuyen sang chu hoa de so sanh
            char loaiHoa[20];
            for (int k = 0; loaiBuf[k]; k++)
                loaiHoa[k] = (loaiBuf[k] >= 'a' && loaiBuf[k] <= 'z')
                    ? loaiBuf[k] - 32 : loaiBuf[k];
            loaiHoa[strlen(loaiBuf)] = '\0';
            if (strcmp(loaiHoa, "BA")     == 0 ||
                strcmp(loaiHoa, "DESIGN") == 0 ||
                strcmp(loaiHoa, "CODE")   == 0 ||
                strcmp(loaiHoa, "TEST")   == 0) {
                hopLe = 1;
                strcpy(c.loaiCongViec, loaiHoa); // Luu dang chu hoa
            } else {
                printf("Loai cong viec khong hop le.\n");
            }
        } while (!hopLe);
    }

    //Hien thi danh sach nhan vien cua du an
    int viTriDACV = timDuAn(c.maDuAn);
    printf("Nhan vien tham gia du an '%s' (%d nguoi):\n", c.maDuAn, da[viTriDACV].soNVDuAn);
    if (da[viTriDACV].soNVDuAn == 0) {
        printf("Du an nay chua co nhan vien nao. Vui long them nhan vien vao du an truoc.\n");
        return;
    }

    hienThiNVDuAn(&da[viTriDACV]);

    c.maNhanVien = nhapSoNguyenDuong("Chon nguoi thuc hien cong viec (ma NV): ");
    if(timNhanVien(c.maNhanVien) == -1){
        printf("Khong tim thay nhan vien.\n ");
        return;
    }
    if (!nvDaTrongDuAn(&da[viTriDACV], c.maNhanVien)) {
        printf("Nhan vien nay khong thuoc danh sach tham gia du an '%s'.\n", c.maDuAn);
        return;
    }

    /* Lay khoang ngay cua du an de rang buoc ngay cong viec:
      ngayBatDau(CV) >= ngayBatDau(DA)  va  ngayBatDau(CV) < ngayKetThuc(DA)
      ngayKetThuc(CV) > ngayBatDau(CV)  va  ngayKetThuc(CV) <= ngayKetThuc(DA) */
    char *ngayBDDuAn = da[viTriDACV].ngayBatDau;
    char *ngayKTDuAn = da[viTriDACV].ngayKetThuc;

    // Nhap ngay bat dau cong viec: >= ngay bat dau du an VA < ngay ket thuc du an
    while (1) {
        nhapNgayHopLe("Nhap ngay bat dau cong viec (DD/MM/YYYY): ", c.ngayBatDau);
        if (soSanhNgay(ngayBDDuAn, c.ngayBatDau) < 0) {
            printf("Ngay bat dau cong viec phai sau hoac bang ngay bat dau du an (%s).\n", ngayBDDuAn);
            continue;
        }
        if (soSanhNgay(c.ngayBatDau, ngayKTDuAn) != 1) {
            printf("Ngay bat dau cong viec phai truoc ngay ket thuc du an (%s).\n", ngayKTDuAn);
            continue;
        }
        break;
    }

    // Nhap ngay ket thuc cong viec: > ngay bat dau cv VA <= ngay ket thuc du an
    while (1) {
        nhapNgayHopLe("Nhap ngay ket thuc cong viec (DD/MM/YYYY): ", c.ngayKetThuc);
        if (soSanhNgay(c.ngayBatDau, c.ngayKetThuc) != 1) {
            printf("Ngay ket thuc phai sau ngay bat dau cong viec (%s).\n", c.ngayBatDau);
            continue;
        }
        if (soSanhNgay(c.ngayKetThuc, ngayKTDuAn) >= 0)
            break;
        printf("Ngay ket thuc cong viec phai truoc hoac bang ngay ket thuc du an (%s).\n", ngayKTDuAn);
    }

    c.thoiLuong = tinhThoiLuong(c.ngayBatDau, c.ngayKetThuc);
    printf("Thoi luong du kien: %d ngay\n", c.thoiLuong);
    c.trangThai = 0;
    cv[soCongViec++] = c;
    printf("Giao viec thanh cong.\n");
}

// 6. Quan ly cong viec: sua hoac xoa
void quanLyCongViec() {
    if (soCongViec == 0) {
        printf("Chua co cong viec nao.\n");
        return;
    }

    // Hien thi danh sach cong viec
    printf("DANH SACH CONG VIEC:\n");
    for (int i = 0; i < soCongViec; i++) {
        int idxNV = timNhanVien(cv[i].maNhanVien);
        printf("  Ma: %s | Ten: %s | Du an: %s | NV: %s | TT: %s\n",
               cv[i].maCongViec, cv[i].tenCongViec, cv[i].maDuAn,
               (idxNV != -1) ? nv[idxNV].tenNhanVien : "?",
               cv[i].trangThai ? "Done" : "In Progress");
    }

    char ID_CV[20];
    nhapMaCode("\nNhap ma cong viec can quan ly: ", ID_CV);
    int viTri = timCongViec(ID_CV);
    if (viTri == -1) {
        printf("Cong viec khong ton tai.\n");
        return;
    }

    printf("\nCong viec: %s - %s\n", cv[viTri].maCongViec, cv[viTri].tenCongViec);
    printf("  1. Sua thong tin cong viec\n");
    printf("  2. Xoa cong viec\n");
    printf("  0. Huy\n");
    printf("Chon: ");
    int chonHanhDong;
    scanf("%d", &chonHanhDong);

    if (chonHanhDong == 0) return;

    // Xoa cong viec
    if (chonHanhDong == 2) {
        printf("\nCANH BAO: Toan bo timesheet thuoc cong viec '%s' cung se bi xoa.\n",
               cv[viTri].maCongViec);
        char xacNhan;
        printf("Ban co chac muon xoa? (Y de xac nhan): ");
        scanf(" %c", &xacNhan);
        if (xacNhan != 'y' && xacNhan != 'Y') {
            printf("Huy xoa cong viec.\n");
            return;
        }
        /* Xoa timesheet truoc, sau do moi xoa cong viec.
         Dung while de xu ly dung chi so mang khi phan tu bi dich trai sau moi lan xoa. */
        int i = 0;
        while (i < soLichTrinh) {
            if (strcmp(ts[i].maCongViec, ID_CV) == 0) {
                for (int j = i; j < soLichTrinh - 1; j++) ts[j] = ts[j + 1];
                soLichTrinh--;
            } else { i++; }
        }
        // Dich cac phan tu phia sau ve truoc de ly thua vi tri da xoa
        for (int j = viTri; j < soCongViec - 1; j++) cv[j] = cv[j + 1];
        soCongViec--;
        printf("Da xoa cong viec thanh cong.\n");
        return;
    }

    // Sua cong viec
    if (chonHanhDong == 1) {
        int viTriDA = timDuAn(cv[viTri].maDuAn);
        int chon;
        do {
            printf("\nSUA CONG VIEC (%s)\n", cv[viTri].maCongViec);
            printf("  1. Ten cong viec  : %s\n", cv[viTri].tenCongViec);
            printf("  2. Loai cong viec : %s\n", cv[viTri].loaiCongViec);
            printf("  3. Nhan vien thuc hien: %d\n", cv[viTri].maNhanVien);
            printf("  4. Ngay bat dau/ket thuc: %s -> %s\n",
                   cv[viTri].ngayBatDau, cv[viTri].ngayKetThuc);
            printf("  5. Trang thai     : %s\n",
                   cv[viTri].trangThai ? "Done" : "In Progress");
            printf("  0. Xong, thoat sua\n");
            printf("Chon thong tin muon sua: ");
            scanf("%d", &chon);
            switch (chon) {
                case 1:
                    printf("Nhap ten cong viec moi: ");
                    scanf(" %[^\n]", cv[viTri].tenCongViec);
                    printf("Da cap nhat ten cong viec.\n");
                    break;
                case 2: {
                    char loaiBuf[20], loaiHoa[20];
                    int hopLe;
                    do {
                        hopLe = 0;
                        printf("Nhap loai cong viec (BA/DESIGN/CODE/TEST): ");
                        scanf(" %19[^\n]", loaiBuf);
                        for (int k = 0; loaiBuf[k]; k++)
                            loaiHoa[k] = (loaiBuf[k] >= 'a' && loaiBuf[k] <= 'z')
                                         ? loaiBuf[k] - 32 : loaiBuf[k];
                        loaiHoa[strlen(loaiBuf)] = '\0';
                        if (strcmp(loaiHoa, "BA") == 0 || strcmp(loaiHoa, "DESIGN") == 0 ||
                            strcmp(loaiHoa, "CODE") == 0 || strcmp(loaiHoa, "TEST") == 0) {
                            hopLe = 1;
                            strcpy(cv[viTri].loaiCongViec, loaiHoa);
                        } else { printf("Loai cong viec khong hop le.\n"); }
                    } while (!hopLe);
                    printf("Da cap nhat loai cong viec.\n");
                    break;
                }
                case 3:
                    for (int i = 0; i < soNhanVien; i++)
                        printf("  Ma NV: %d | Ten: %s | Vai tro: %s\n",
                               nv[i].maNhanVien, nv[i].tenNhanVien, nv[i].vaiTro);
                    {
                        int maNVMoi = nhapSoNguyenDuong("Nhap ma nhan vien moi: ");
                        if (timNhanVien(maNVMoi) == -1) {
                            printf("Nhan vien khong ton tai.\n");
                        } else {
                            cv[viTri].maNhanVien = maNVMoi;
                            printf("Da cap nhat nhan vien.\n");
                        }
                    }
                    break;
                case 4: {
                    if (viTriDA == -1) { printf("Du an cua cong viec nay khong con ton tai.\n"); break; }
                    char *ngayBDDA = da[viTriDA].ngayBatDau;
                    char *ngayKTDA = da[viTriDA].ngayKetThuc;
                    char ngayBDMoi[12], ngayKTMoi[12];
                    // Nhap ngay bat dau moi
                    while (1) {
                        nhapNgayHopLe("Nhap ngay bat dau moi (DD/MM/YYYY): ", ngayBDMoi);
                        if (soSanhNgay(ngayBDDA, ngayBDMoi) < 0) {
                            printf("Ngay bat dau phai >= ngay bat dau du an (%s).\n", ngayBDDA); continue;
                        }
                        if (soSanhNgay(ngayBDMoi, ngayKTDA) != 1) {
                            printf("Ngay bat dau phai truoc ngay ket thuc du an (%s).\n", ngayKTDA); continue;
                        }
                        break;
                    }
                    // Nhap ngay ket thuc moi
                    while (1) {
                        nhapNgayHopLe("Nhap ngay ket thuc moi (DD/MM/YYYY): ", ngayKTMoi);
                        if (soSanhNgay(ngayBDMoi, ngayKTMoi) != 1) {
                            printf("Ngay ket thuc phai sau ngay bat dau.\n"); continue;
                        }
                        if (soSanhNgay(ngayKTMoi, ngayKTDA) >= 0) break;
                        printf("Ngay ket thuc phai <= ngay ket thuc du an (%s).\n", ngayKTDA);
                    }
                    strcpy(cv[viTri].ngayBatDau, ngayBDMoi);
                    strcpy(cv[viTri].ngayKetThuc, ngayKTMoi);
                    cv[viTri].thoiLuong = tinhThoiLuong(ngayBDMoi, ngayKTMoi);
                    printf("Da cap nhat ngay cong viec. Thoi luong moi: %d ngay.\n", cv[viTri].thoiLuong);
                    break;
                }
                case 5:
                    printf("Trang thai moi (1: Done, 0: In Progress): ");
                    scanf("%d", &cv[viTri].trangThai);
                    cv[viTri].trangThai = (cv[viTri].trangThai == 1) ? 1 : 0;
                    printf("Da cap nhat trang thai: %s\n", cv[viTri].trangThai ? "Done" : "In Progress");
                    break;
                case 0: break;
                default: printf("Lua chon khong hop le.\n");
            }
        } while (chon != 0);
        printf("Hoan tat sua cong viec.\n");
        return;
    }

    printf("Lua chon khong hop le.\n");
}
