#include "01_ThanhPhanTour.h"
#include <limits>
using namespace std;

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
