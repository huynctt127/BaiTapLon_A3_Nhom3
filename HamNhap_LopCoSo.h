#ifndef FILE_01_HAM_NHAP_LOP_COSO_H
#define FILE_01_HAM_NHAP_LOP_COSO_H

#ifndef QUANLYTOUR_COMMON_INCLUDES
#define QUANLYTOUR_COMMON_INCLUDES
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <memory>
using namespace std;
#endif

// ==================== CAC HAM NHAP DU LIEU ====================

// Nhap so nguyen, kiem tra du lieu dau vao
int nhapSoNguyen(string thongBao) {
    int n;
    while (true) {
        cout << thongBao;
        cin >> n;

        if (cin.fail()) {
            cout << "Vui long nhap so nguyen!\n";
            cin.clear();
            cin.ignore(1000, '\n');
        } else {
            cin.ignore(1000, '\n');
            return n;
        }
    }
}

// Nhap tien, khong cho phep gia tri am
double nhapTien(string thongBao) {
    double tien;
    while (true) {
        cout << thongBao;
        cin >> tien;

        if (cin.fail()) {
            cout << "Vui long nhap mot so!\n";
            cin.clear();
            cin.ignore(1000, '\n');
        } else {
            cin.ignore(1000, '\n');
            if (tien >= 0) return tien;
            cout << "Gia tien khong duoc am!\n";
        }
    }
}

// Nhap chuoi, khong de trong
string nhapChuoi(string thongBao) {
    string s;
    do {
        cout << thongBao;
        getline(cin, s);
        if (s.empty()) cout << "Thong tin khong duoc de trong!\n";
    } while (s.empty());

    return s;
}

// ==================== LOP THANH PHAN TOUR ====================

class ThanhPhanTour {
public:
    // Cac phuong thuc thuan ao deu la ham chi doc du lieu
    virtual double tinhGia() const = 0;
    virtual int thoiLuong() const = 0;
    virtual void moTa() const = 0;

    // Ham huy ao de huy dung doi tuong cua lop dan xuat
    virtual ~ThanhPhanTour() = default;
};

#endif // FILE_01_HAM_NHAP_LOP_COSO_H
