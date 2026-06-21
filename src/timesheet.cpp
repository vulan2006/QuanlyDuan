#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dungchung.h"
#include "ngaythang.h"
#include "nhapxuat.h"
#include "nhanvien.h"
#include "timesheet.h"

// Ghi nhan mot timesheet moi (duoc goi tu menu cua chuc nang 3)
void ghiNhanTimesheetMoi(){
    if(soCongViec == 0) {
        printf("Chua co cong viec nao duoc tao.\n");
        return;
    }
    if(soLichTrinh >= soLichTrinhToiDa){
        printf("Da dat so lich trinh toi da.\n");
        return;
    }
    timesheet t;

    // In danh sach cong viec

    for(int i = 0; i < soCongViec; i++){
        int IDNV = timNhanVien(cv[i].maNhanVien);
        printf("Ma cong viec: %s | Ten cong viec: %s | Loai cong viec: %s | Nguoi thuc hien: (%d) %s | Trang Thai: %s\n ",
        cv[i].maCongViec, cv[i].tenCongViec, cv[i].loaiCongViec, IDNV != -1 ? nv[IDNV].maNhanVien : 0,
        (IDNV != -1) ? nv[IDNV].tenNhanVien : "Chua ro",
        cv[i].trangThai ? "Done" : "In Progress");
    }
    nhapMaCode("Nhap ma cong viec can ghi nhan: ", t.maCongViec);

    int viTriCV = timCongViec(t.maCongViec);
    if(viTriCV == -1){
        printf("Cong viec khong ton tai.\n");
        return;
    }

    // Nhan vien cua timesheet lay tu cong viec
    t.maNhanVien = cv[viTriCV].maNhanVien;

    // Sinh ma timesheet tu dong: TS + so thu tu 3 chu so (TS001, TS002, ...).

    snprintf(t.maTimesheet, sizeof(t.maTimesheet), "TS%03d", soLichTrinh + 1);

/* Nhap ngay ghi nhan cong: phai nam trong khoang thoi gian thuc hien cong viec
   va khong duoc trung voi ngay da ghi nhan truoc do trong CUNG cong viec nay.*/
    while (1) {
        nhapNgayHopLe("Nhap ngay ghi nhan (DD/MM/YYYY): ", t.ngayGhiNhan);

        // soSanhNgay != -1 nghia la <= (truoc hoac bang)
        int hopLe = (soSanhNgay(cv[viTriCV].ngayBatDau, t.ngayGhiNhan) != -1) &&
                    (soSanhNgay(t.ngayGhiNhan, cv[viTriCV].ngayKetThuc) != -1);

        if (!hopLe) {
            printf("Loi: Ngay ghi nhan phai nam trong khoang thoi gian cong viec (%s -> %s).\n",
                   cv[viTriCV].ngayBatDau, cv[viTriCV].ngayKetThuc);
            continue;
        }

        /* Kiem tra trung ngay: cung mot cong viec (maCongViec) khong duoc co
           hai timesheet ghi nhan vao cung mot ngay.*/
        int bTrung = 0;
        for (int i = 0; i < soLichTrinh; i++) {
            if (strcmp(ts[i].maCongViec, t.maCongViec) == 0 &&
                soSanhNgay(ts[i].ngayGhiNhan, t.ngayGhiNhan) == 0) {
                bTrung = 1;
                break;
            }
        }
        if (bTrung) {
            printf("Loi: Ngay %s da duoc ghi nhan cho cong viec '%s' truoc do. Vui long chon ngay khac.\n",
                   t.ngayGhiNhan, t.maCongViec);
            continue;
        }

        break;
    }
    {
        char bufGio[50];
        int hopLe;
        do {
            hopLe = 1;
            printf("Nhap so gio lam thuc te (so nguyen, toi da 24): ");
            scanf(" %49s", bufGio);
            for (int k = 0; bufGio[k]; k++) {
                if (bufGio[k] < '0' || bufGio[k] > '9') { hopLe = 0; break; }
            }
            if (!hopLe) { printf("So gio phai la so nguyen. Vui long nhap lai.\n"); continue; }
            t.soGioLam = atoi(bufGio);
            if (t.soGioLam < 0) { printf("So gio lam phai >= 0. Vui long nhap lai.\n"); hopLe = 0; }
            else if (t.soGioLam > 24) { printf("So gio lam thuc te khong duoc vuot qua 24. Vui long nhap lai.\n"); hopLe = 0; }
        } while (!hopLe);
    }

    //Cap nhat trang thai cong viec
    int chonTrangThai;
    printf("Cap nhat trang thai cong viec (1: Done, 0: In Progess): ");
    scanf("%d", &chonTrangThai);
    cv[viTriCV].trangThai = (chonTrangThai == 1) ? 1 : 0;
    ts[soLichTrinh++] = t;
    printf("Ghi nhan Timesheet thanh cong\n");

}

// Sua mot timesheet da co (duoc goi tu menu cua chuc nang 3)
// Cho phep sua: ngay ghi nhan, so gio lam, va trang thai cong viec lien quan.
void suaTimesheet(){
    if (soLichTrinh == 0) {
        printf("Chua co timesheet nao.\n");
        return;
    }

    // Hien thi danh sach timesheet
    printf("DANH SACH TIMESHEET:\n");
    for (int i = 0; i < soLichTrinh; i++) {
        int idxNV = timNhanVien(ts[i].maNhanVien);
        printf("  Ma TS: %s | Ma CV: %s | NV: %s | Ngay: %s | Gio: %d\n",
               ts[i].maTimesheet, ts[i].maCongViec,
               (idxNV != -1) ? nv[idxNV].tenNhanVien : "?",
               ts[i].ngayGhiNhan, ts[i].soGioLam);
    }

    char ID_TS[20];
    nhapMaCode("\nNhap ma timesheet can sua: ", ID_TS);
    int viTri = timTimesheet(ID_TS);
    if (viTri == -1) {
        printf("Ma timesheet khong ton tai.\n");
        return;
    }

    int viTriCV = timCongViec(ts[viTri].maCongViec);
    if (viTriCV == -1) {
        printf("Cong viec lien quan khong con ton tai. Khong the sua.\n");
        return;
    }

    int chon;
    do {
        printf("\nSUA TIMESHEET (%s)\n", ts[viTri].maTimesheet);
        printf("  1. Ngay ghi nhan : %s\n", ts[viTri].ngayGhiNhan);
        printf("  2. So gio lam    : %d\n", ts[viTri].soGioLam);
        printf("  3. Trang thai cong viec lien quan (%s): %s\n",
               cv[viTriCV].maCongViec, cv[viTriCV].trangThai ? "Done" : "In Progress");
        printf("  0. Xong, thoat sua\n");
        printf("Chon thong tin muon sua: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1: {
                char ngayMoi[12];
                while (1) {
                    nhapNgayHopLe("Nhap ngay ghi nhan moi (DD/MM/YYYY): ", ngayMoi);

                    // Phai nam trong khoang thoi gian cong viec
                    int hopLe = (soSanhNgay(cv[viTriCV].ngayBatDau, ngayMoi) != -1) &&
                                (soSanhNgay(ngayMoi, cv[viTriCV].ngayKetThuc) != -1);
                    if (!hopLe) {
                        printf("Loi: Ngay ghi nhan phai nam trong khoang thoi gian cong viec (%s -> %s).\n",
                               cv[viTriCV].ngayBatDau, cv[viTriCV].ngayKetThuc);
                        continue;
                    }

                    // Khong duoc trung ngay voi timesheet KHAC trong CUNG cong viec
                    int bTrung = 0;
                    for (int i = 0; i < soLichTrinh; i++) {
                        if (i == viTri) continue;
                        if (strcmp(ts[i].maCongViec, ts[viTri].maCongViec) == 0 &&
                            soSanhNgay(ts[i].ngayGhiNhan, ngayMoi) == 0) {
                            bTrung = 1;
                            break;
                        }
                    }
                    if (bTrung) {
                        printf("Loi: Ngay %s da duoc ghi nhan cho cong viec '%s' truoc do. Vui long chon ngay khac.\n",
                               ngayMoi, ts[viTri].maCongViec);
                        continue;
                    }

                    break;
                }
                strcpy(ts[viTri].ngayGhiNhan, ngayMoi);
                printf("Da cap nhat ngay ghi nhan.\n");
                break;
            }
            case 2: {
                char bufGio[50];
                int hopLe, gioMoi;
                do {
                    hopLe = 1;
                    printf("Nhap so gio lam moi (so nguyen, toi da 24): ");
                    scanf(" %49s", bufGio);
                    for (int k = 0; bufGio[k]; k++) {
                        if (bufGio[k] < '0' || bufGio[k] > '9') { hopLe = 0; break; }
                    }
                    if (!hopLe) { printf("So gio phai la so nguyen. Vui long nhap lai.\n"); continue; }
                    gioMoi = atoi(bufGio);
                    if (gioMoi < 0) { printf("So gio lam phai >= 0. Vui long nhap lai.\n"); hopLe = 0; }
                    else if (gioMoi > 24) { printf("So gio lam thuc te khong duoc vuot qua 24. Vui long nhap lai.\n"); hopLe = 0; }
                } while (!hopLe);
                ts[viTri].soGioLam = gioMoi;
                printf("Da cap nhat so gio lam.\n");
                break;
            }
            case 3: {
                int chonTrangThai;
                printf("Cap nhat trang thai cong viec (1: Done, 0: In Progress): ");
                scanf("%d", &chonTrangThai);
                cv[viTriCV].trangThai = (chonTrangThai == 1) ? 1 : 0;
                printf("Da cap nhat trang thai cong viec: %s\n",
                       cv[viTriCV].trangThai ? "Done" : "In Progress");
                break;
            }
            case 0: break;
            default: printf("Lua chon khong hop le.\n");
        }
    } while (chon != 0);
    printf("Hoan tat sua timesheet.\n");
}

// Xoa mot timesheet (duoc goi tu menu cua chuc nang 3)
void xoaTimesheet(){
    if (soLichTrinh == 0) {
        printf("Chua co timesheet nao.\n");
        return;
    }

    // Hien thi danh sach timesheet
    printf("DANH SACH TIMESHEET:\n");
    for (int i = 0; i < soLichTrinh; i++) {
        int idxNV = timNhanVien(ts[i].maNhanVien);
        printf("  Ma TS: %s | Ma CV: %s | NV: %s | Ngay: %s | Gio: %d\n",
               ts[i].maTimesheet, ts[i].maCongViec,
               (idxNV != -1) ? nv[idxNV].tenNhanVien : "?",
               ts[i].ngayGhiNhan, ts[i].soGioLam);
    }

    char ID_TS[20];
    nhapMaCode("\nNhap ma timesheet can xoa: ", ID_TS);
    int viTri = timTimesheet(ID_TS);
    if (viTri == -1) {
        printf("Ma timesheet khong ton tai.\n");
        return;
    }

    printf("\nTimesheet: %s | Cong viec: %s | Ngay: %s | Gio: %d\n",
           ts[viTri].maTimesheet, ts[viTri].maCongViec,
           ts[viTri].ngayGhiNhan, ts[viTri].soGioLam);

    char xacNhan;
    printf("Ban co chac muon xoa timesheet '%s'? (Y de xac nhan): ", ID_TS);
    scanf(" %c", &xacNhan);
    if (xacNhan != 'y' && xacNhan != 'Y') {
        printf("Huy xoa timesheet.\n");
        return;
    }
    for (int j = viTri; j < soLichTrinh - 1; j++) ts[j] = ts[j + 1];
    soLichTrinh--;
    printf("Da xoa timesheet thanh cong.\n");
}

// 3. Ghi nhan timesheet: ghi nhan moi, sua, hoac xoa timesheet da co
void ghiNhanTimesheet(){
    int chon;
    printf("\nGHI NHAN / SUA / XOA TIMESHEET\n");
    printf("  1. Ghi nhan moi timesheet\n");
    printf("  2. Sua timesheet\n");
    printf("  3. Xoa timesheet\n");
    printf("  0. Huy\n");
    printf("Chon: ");
    scanf("%d", &chon);

    if (chon == 1) {
        ghiNhanTimesheetMoi();
    } else if (chon == 2) {
        suaTimesheet();
    } else if (chon == 3) {
        xoaTimesheet();
    } else if (chon != 0) {
        printf("Lua chon khong hop le.\n");
    }
}
