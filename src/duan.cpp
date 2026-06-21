#include <stdio.h>
#include <string.h>
#include "dungchung.h"
#include "ngaythang.h"
#include "nhapxuat.h"
#include "nhanvien.h"
#include "duan.h"

// 1: Them moi du an
void themMoiDuAn() {
    if (soDuAn >= soDuAnToiDa) {
        printf("Da dat so luong du an toi da.\n");
        return;
    }

    duAn d;
    nhapMaCode("Nhap ma du an: ", d.maDuAn);

    if (timDuAn(d.maDuAn) != -1) {
        printf("Ma du an da ton tai.\n");
        return;
    }
    //Nhap cac thuoc tinh cua du an
    printf("Nhap ten du an: ");
    scanf(" %[^\n]", d.tenDuAn);
    printf("Nhap ten khach hang: ");
    scanf(" %[^\n]", d.tenKhachHang);
    d.nganSach = nhapSoNguyenKhongAm("Nhap ngan sach du an (VND): ");
    nhapCapNgay("Nhap ngay bat dau (DD/MM/YYYY): ",
                "Nhap ngay ket thuc (DD/MM/YYYY): ",
                d.ngayBatDau, d.ngayKetThuc);

    // Nhap danh sach nhan vien tham gia du an
    d.soNVDuAn = 0;
    nhapDanhSachNVDuAn(&d);

    da[soDuAn++] = d;
    printf("Them du an thanh cong.\n");
}

//Hien thi danh sach cac du an
void danhSachDuAn(){
    if(soDuAn == 0) {
        printf("Chua them du an nao.\n");
        return;
    }
    for (int i = 0; i < soDuAn; i++){
        printf("DU AN %d\n", i+1);
        printf(" Ma du an: %s\n", da[i].maDuAn);
        printf(" Ten du an: %s\n", da[i].tenDuAn);
        printf(" Ten khach hang: %s\n", da[i].tenKhachHang);
        printf(" Ngan sach: %lld\n", da[i].nganSach);
        printf(" Ngay bat dau: %s\n", da[i].ngayBatDau);
        printf(" Ngay ket thuc: %s\n", da[i].ngayKetThuc);
        printf(" Nhan vien tham gia (%d nguoi):\n", da[i].soNVDuAn);
        hienThiNVDuAn(&da[i]);
    }
}

/* Tinh phan tram hoan thanh cua du an dua tren ti le cong viec Done / tong cong viec.
  Tra ve 0.0 neu du an chua co cong viec nao.
  Duoc dung trong: man hinh danh sach du an (quanLyDuAn) va kiem tra truoc khi xoa. */
double tinhTienDoDuAn(const char *ID_DuAn) {
    int tongSoCV = 0, soCVHoanThanh = 0;
    for (int i = 0; i < soCongViec; i++) {
        if (strcmp(cv[i].maDuAn, ID_DuAn) == 0) {
            tongSoCV++;
            if (cv[i].trangThai == 1) soCVHoanThanh++;
        }
    }
    if (tongSoCV == 0) return 0.0;
    return ((double)soCVHoanThanh / tongSoCV) * 100.0;
}

// 5. Quan ly du an: sua hoac xoa
void quanLyDuAn() {
    if (soDuAn == 0) {
        printf("Chua co du an nao.\n");
        return;
    }

    // Hien thi danh sach du an kem tien do
    printf("DANH SACH DU AN:\n");
    for (int i = 0; i < soDuAn; i++) {
        double tienDo = tinhTienDoDuAn(da[i].maDuAn);
        printf("  Ma: %s | Ten: %s | Tien do: %.1f%%\n",
               da[i].maDuAn, da[i].tenDuAn, tienDo);
    }

    char ID_DuAn[20];
    nhapMaCode("\nNhap ma du an can quan ly: ", ID_DuAn);
    int viTri = timDuAn(ID_DuAn);
    if (viTri == -1) {
        printf("Du an khong ton tai.\n");
        return;
    }

    printf("\nDu an: %s - %s\n", da[viTri].maDuAn, da[viTri].tenDuAn);
    printf("  1. Sua thong tin du an\n");
    printf("  2. Xoa du an\n");
    printf("  0. Huy\n");
    printf("Chon: ");
    int chonHanhDong;
    scanf("%d", &chonHanhDong);

    if (chonHanhDong == 0) return;

    // Xoa du an
    if (chonHanhDong == 2) {
        double tienDo = tinhTienDoDuAn(ID_DuAn);
        if (tienDo < 100.0) {
            printf("\nCANH BAO: Du an '%s' chua hoan thanh (tien do %.1f%%).\n",
                   da[viTri].tenDuAn, tienDo);
            printf("Toan bo cong viec va timesheet thuoc du an nay se bi xoa vinh vien.\n");
        } else {
            printf("\nDu an '%s' da hoan thanh 100%%.\n", da[viTri].tenDuAn);
        }
        char xacNhan;
        printf("Ban co chac muon xoa du an nay? (Y de xac nhan): ");
        scanf(" %c", &xacNhan);
        if (xacNhan != 'y' && xacNhan != 'Y') {
            printf("Huy xoa du an.\n");
            return;
        }
        /* Xoa tang tu trong ra ngoai de dam bao toan ven du lieu:
          1) Xoa timesheet thuoc cac cong viec cua du an
          2) Xoa cac cong viec cua du an
          3) Xoa ban than du an
          Dung vong while thay vi for vi chi so mang thay doi sau moi lan xoa. */
        int i = 0;
        while (i < soLichTrinh) {
            int maCV = timCongViec(ts[i].maCongViec);
            if (maCV != -1 && strcmp(cv[maCV].maDuAn, ID_DuAn) == 0) {
                for (int j = i; j < soLichTrinh - 1; j++) ts[j] = ts[j + 1];
                soLichTrinh--;
            } else { i++; }
        }
        i = 0;
        while (i < soCongViec) {
            if (strcmp(cv[i].maDuAn, ID_DuAn) == 0) {
                for (int j = i; j < soCongViec - 1; j++) cv[j] = cv[j + 1];
                soCongViec--;
            } else { i++; }
        }
        for (int j = viTri; j < soDuAn - 1; j++) da[j] = da[j + 1];
        soDuAn--;
        printf("Da xoa du an thanh cong.\n");
        return;
    }

    if (chonHanhDong == 1) {
        int chon;
        do {
            printf("\nSUA DU AN (%s)\n", da[viTri].maDuAn);
            printf("  1. Ten du an          : %s\n", da[viTri].tenDuAn);
            printf("  2. Ten khach hang     : %s\n", da[viTri].tenKhachHang);
            printf("  3. Ngan sach          : %lld VND\n", da[viTri].nganSach);
            printf("  4. Ngay bat dau/ket thuc: %s -> %s\n",
                   da[viTri].ngayBatDau, da[viTri].ngayKetThuc);
            printf("  5. Danh sach nhan vien (%d nguoi)\n", da[viTri].soNVDuAn);
            printf("  0. Xong, thoat sua\n");
            printf("Chon thong tin muon sua: ");
            scanf("%d", &chon);
            switch (chon) {
                case 1:
                    printf("Nhap ten du an moi: ");
                    scanf(" %[^\n]", da[viTri].tenDuAn);
                    printf("Da cap nhat ten du an.\n");
                    break;
                case 2:
                    printf("Nhap ten khach hang moi: ");
                    scanf(" %[^\n]", da[viTri].tenKhachHang);
                    printf("Da cap nhat ten khach hang.\n");
                    break;
                case 3:
                    da[viTri].nganSach = nhapSoNguyenKhongAm("Nhap ngan sach moi (VND): ");
                    printf("Da cap nhat ngan sach.\n");
                    break;
                case 4: {
                    char ngayBDMoi[12], ngayKTMoi[12];
                    nhapCapNgay("Nhap ngay bat dau moi (DD/MM/YYYY): ",
                                "Nhap ngay ket thuc moi (DD/MM/YYYY): ",
                                ngayBDMoi, ngayKTMoi);
                    /* Truoc khi cap nhat, kiem tra xem tat ca cong viec cua du an con
                     nam trong khoang ngay moi khong. Neu co cong viec nao bi lo ra ngoai,
                     tu choi cap nhat va bao ten cong viec gay xung dot. */
                    int conflict = -1;
                    for (int i = 0; i < soCongViec; i++) {
                        if (strcmp(cv[i].maDuAn, ID_DuAn) == 0) {
                            // Cong viec hop le khi: ngayBDMoi <= BD_cv  va  BD_cv < KT_moi  va  KT_cv <= KT_moi
                            int hopLe = (soSanhNgay(ngayBDMoi, cv[i].ngayBatDau) != -1) &&
                                        (soSanhNgay(cv[i].ngayBatDau, ngayKTMoi) == 1) &&
                                        (soSanhNgay(cv[i].ngayKetThuc, ngayKTMoi) != -1);
                            if (!hopLe) { conflict = i; break; }
                        }
                    }
                    if (conflict != -1) {
                        printf("Khong the cap nhat: cong viec '%s' (%s -> %s) se nam ngoai khoang ngay moi.\n",
                               cv[conflict].maCongViec, cv[conflict].ngayBatDau, cv[conflict].ngayKetThuc);
                    } else {
                        strcpy(da[viTri].ngayBatDau, ngayBDMoi);
                        strcpy(da[viTri].ngayKetThuc, ngayKTMoi);
                        printf("Da cap nhat ngay bat dau/ket thuc du an.\n");
                    }
                    break;
                }
                case 5: {
                    // Quan ly danh sach nhan vien trong du an
                    int chonNV;
                    do {
                        printf("\nQUAN LY NHAN VIEN DU AN '%s' \n", da[viTri].maDuAn);
                        printf("Danh sach nhan vien hien tai (%d nguoi):\n", da[viTri].soNVDuAn);
                        hienThiNVDuAn(&da[viTri]);
                        printf("  1. Them nhan vien vao du an\n");
                        printf("  2. Xoa nhan vien khoi du an\n");
                        printf("  0. Quay lai\n");
                        printf("Chon: ");
                        scanf("%d", &chonNV);

                        if (chonNV == 1) {
                            // Them nhan vien
                            if (da[viTri].soNVDuAn >= soNVTrongDuAnToiDa) {
                                printf("Da dat so nhan vien toi da (%d nguoi).\n", soNVTrongDuAnToiDa);
                            } else {
                                printf("Danh sach nhan vien he thong:\n");
                                for (int i = 0; i < soNhanVien; i++) {
                                    int daCo = nvDaTrongDuAn(&da[viTri], nv[i].maNhanVien);
                                    printf("  Ma NV: %d | Ten: %s | Vai tro: %s | Don gia: %d VND/gio%s\n",
                                           nv[i].maNhanVien, nv[i].tenNhanVien,
                                           nv[i].vaiTro, nv[i].donGiaTheoGio,
                                           daCo ? " DA CO TRONG DU AN" : "");
                                }
                                int maNVThem = nhapSoNguyenDuong("Nhap ma nhan vien muon them: ");
                                if (timNhanVien(maNVThem) == -1) {
                                    printf("Nhan vien ma %d khong ton tai.\n", maNVThem);
                                } else if (nvDaTrongDuAn(&da[viTri], maNVThem)) {
                                    printf("Nhan vien nay da co trong du an roi.\n");
                                } else {
                                    da[viTri].danhSachNVDuAn[da[viTri].soNVDuAn++] = maNVThem;
                                    int idx = timNhanVien(maNVThem);
                                    printf("Da them nhan vien '%s' vao du an.\n", nv[idx].tenNhanVien);
                                }
                            }
                        } else if (chonNV == 2) {
                            // Xoa nhan vien
                            if (da[viTri].soNVDuAn == 0) {
                                printf("Du an chua co nhan vien nao de xoa.\n");
                            } else {
                                int maNVXoa = nhapSoNguyenDuong("Nhap ma nhan vien can xoa khoi du an: ");
                                /* Khong cho xoa nhan vien neu ho dang duoc phan cong
                                   cho it nhat mot cong viec con ton tai trong du an. */
                                int dangDuocPhanCong = 0;
                                for (int i = 0; i < soCongViec; i++) {
                                    if (strcmp(cv[i].maDuAn, da[viTri].maDuAn) == 0 &&
                                        cv[i].maNhanVien == maNVXoa) {
                                        dangDuocPhanCong = 1;
                                        break;
                                    }
                                }
                                if (dangDuocPhanCong) {
                                    printf("Khong the xoa: nhan vien nay dang duoc phan cong cong viec trong du an.\n");
                                } else {
                                    // Tim va xoa khoi mang
                                    int viTriNV = -1;
                                    for (int i = 0; i < da[viTri].soNVDuAn; i++) {
                                        if (da[viTri].danhSachNVDuAn[i] == maNVXoa) {
                                            viTriNV = i; break;
                                        }
                                    }
                                    if (viTriNV == -1) {
                                        printf("Nhan vien nay khong co trong du an.\n");
                                    } else {
                                        for (int i = viTriNV; i < da[viTri].soNVDuAn - 1; i++)
                                            da[viTri].danhSachNVDuAn[i] = da[viTri].danhSachNVDuAn[i + 1];
                                        da[viTri].soNVDuAn--;
                                        int idx = timNhanVien(maNVXoa);
                                        printf("Da xoa nhan vien '%s' khoi du an.\n",
                                               (idx != -1) ? nv[idx].tenNhanVien : "");
                                    }
                                }
                            }
                        } else if (chonNV != 0) {
                            printf("Lua chon khong hop le.\n");
                        }
                    } while (chonNV != 0);
                    break;
                }
                case 0: break;
                default: printf("Lua chon khong hop le.\n");
            }
        } while (chon != 0);
        printf("Hoan tat sua thong tin du an.\n");
        return;
    }

    printf("Lua chon khong hop le.\n");
}
