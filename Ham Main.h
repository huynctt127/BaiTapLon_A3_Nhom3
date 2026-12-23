#ifndef FILE_05_MAIN_MENU_H
#define FILE_05_MAIN_MENU_H
#include "04_HopDong_QuanLyTour.h"

// ==================== HAM MAIN ====================

int main() {
    QuanLyTour quanLy;
    int chon;

    do {
        cout << "\n========== QUAN LY TOUR DU LICH ==========\n";
        cout << "1. Tao dich vu\n";
        cout << "2. Tao goi tour\n";
        cout << "3. Them thanh phan vao goi tour\n";
        cout << "4. In cay goi tour\n";
        cout << "5. Tinh gia tour theo so luong khach\n";
        cout << "6. Lap hop dong tour\n";
        cout << "7. In danh sach dich vu\n";
        cout << "0. Thoat\n";

        chon = nhapSoNguyen("Nhap lua chon: ");

        switch (chon) {
            case 1:
                quanLy.taoDichVu();
                break;
            case 2:
                quanLy.taoGoiTour();
                break;
            case 3:
                quanLy.themThanhPhanVaoGoi();
                break;
            case 4:
                quanLy.inDanhSachGoiTour();
                break;
            case 5:
                quanLy.tinhGiaTour();
                break;
            case 6:
                quanLy.lapHopDong();
                break;
            case 7:
                quanLy.inDanhSachDichVu();
                break;
            case 0:
                cout << "Cam on ban da su dung chuong trinh!\n";
                break;
            default:
                cout << "Lua chon khong hop le! Vui long chon lai.\n";
        }
    } while (chon != 0);

    return 0;
}

#endif // FILE_05_MAIN_MENU_H
