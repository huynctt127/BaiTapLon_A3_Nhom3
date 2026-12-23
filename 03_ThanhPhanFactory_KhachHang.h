#ifndef FILE_03_FACTORY_KHACHHANG_H
#define FILE_03_FACTORY_KHACHHANG_H
#include "02_DichVu_GoiTour.h"

// ==================== FACTORY TAO DICH VU ====================

class ThanhPhanFactory {
public:
    // Factory tra ve unique_ptr de quan ly bo nho tu dong
    static unique_ptr<ThanhPhanTour> taoDichVu() {
        cout << "\n===== CHON LOAI DICH VU =====\n";
        cout << "1. Ve may bay\n";
        cout << "2. Ve xe khach\n";
        cout << "3. Khach san\n";
        cout << "4. Ve tham quan\n";

        int chon;
        do {
            chon = nhapSoNguyen("Nhap lua chon: ");
            if (chon < 1 || chon > 4) cout << "Lua chon khong hop le!\n";
        } while (chon < 1 || chon > 4);

        string ten = nhapChuoi("Nhap ten dich vu: ");

        if (chon == 1) {
            double gia = nhapTien("Nhap gia ve may bay: ");
            int ngay;
            do {
                ngay = nhapSoNguyen("Nhap thoi luong (ngay): ");
                if (ngay < 0) cout << "So ngay khong duoc am!\n";
            } while (ngay < 0);
            return unique_ptr<ThanhPhanTour>(new VeMayBay(ten, gia, ngay));
        }

        if (chon == 2) {
            double gia = nhapTien("Nhap gia ve xe khach: ");
            int ngay;
            do {
                ngay = nhapSoNguyen("Nhap thoi luong (ngay): ");
                if (ngay < 0) cout << "So ngay khong duoc am!\n";
            } while (ngay < 0);
            return unique_ptr<ThanhPhanTour>(new VeXeKhach(ten, gia, ngay));
        }

        if (chon == 3) {
            double gia = nhapTien("Nhap gia phong moi dem: ");
            int dem;
            do {
                dem = nhapSoNguyen("Nhap so dem: ");
                if (dem <= 0) cout << "So dem phai lon hon 0!\n";
            } while (dem <= 0);
            return unique_ptr<ThanhPhanTour>(new KhachSan(ten, gia, dem));
        }

        double gia = nhapTien("Nhap gia mot ve tham quan: ");
        int sl;
        do {
            sl = nhapSoNguyen("Nhap so luong ve: ");
            if (sl <= 0) cout << "So luong phai lon hon 0!\n";
        } while (sl <= 0);
        return unique_ptr<ThanhPhanTour>(new VeThamQuan(ten, gia, sl));
    }
};

// ==================== LOP KHACH HANG ====================

class KhachHang {
private:
    string hoTen;
    string soDienThoai;

public:
    KhachHang(const string& ten, const string& sdt)
        : hoTen(ten), soDienThoai(sdt) {}

    void hienThi() const {
        cout << "Ho ten khach hang: " << hoTen << "\n";
        cout << "So dien thoai: " << soDienThoai << "\n";
    }
};
#endif // FILE_03_FACTORY_KHACHHANG_H
