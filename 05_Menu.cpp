
#include <iostream>
#include "01_ThanhPhanTour.h"
#include "04_HopDong_QuanLyTour.h"

using namespace std;

int main() {
    QuanLyTour quanLy;
    int chon;

    do {
        cout << "\n========== QUAN LY TOUR DU LICH ==========\n";
        cout << "1. Tao dich vu\n";
        cout << "2. Tao goi tour\n";
        cout << "3. Them thanh phan vao goi tour\n";
        cout << "4. In danh sach goi tour\n";
        cout << "5. Tinh gia tour\n";
        cout << "6. Lap hop dong\n";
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
                cout << "Ket thuc chuong trinh!\n";
                break;

            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);

    return 0;
}
