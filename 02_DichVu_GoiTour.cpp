#include "02_DichVu_GoiTour.h"
#include <iostream>
using namespace std;

// ==================== LOP DICH VU ====================
DichVu::DichVu(const string& ten) : ten(ten) {}

string DichVu::getTen() const {
    return ten;
}

// ==================== DICH VU VAN CHUYEN ====================
DichVuVanChuyen::DichVuVanChuyen(const string& ten, double gia, int ngay)
    : DichVu(ten), giaVe(gia), soNgay(ngay) {}

double DichVuVanChuyen::tinhGia() const {
    return giaVe;
}

int DichVuVanChuyen::thoiLuong() const {
    return soNgay;
}

void DichVuVanChuyen::moTa() const {
    cout << "Dich vu van chuyen: " << ten
         << " | Gia: " << giaVe
         << " | Thoi luong: " << soNgay << " ngay\n";
}

VeMayBay::VeMayBay(const string& ten, double gia, int ngay)
    : DichVuVanChuyen(ten, gia, ngay) {}

void VeMayBay::moTa() const {
    cout << "Ve may bay: " << ten
         << " | Gia: " << giaVe
         << " | Thoi luong: " << soNgay << " ngay\n";
}

VeXeKhach::VeXeKhach(const string& ten, double gia, int ngay)
    : DichVuVanChuyen(ten, gia, ngay) {}

void VeXeKhach::moTa() const {
    cout << "Ve xe khach: " << ten
         << " | Gia: " << giaVe
         << " | Thoi luong: " << soNgay << " ngay\n";
}

// ==================== DICH VU KHACH SAN ====================
KhachSan::KhachSan(const string& ten, double gia, int dem)
    : DichVu(ten), giaDem(gia), soDem(dem) {}

double KhachSan::tinhGia() const {
    return giaDem * soDem;
}

int KhachSan::thoiLuong() const {
    return soDem;
}

void KhachSan::moTa() const {
    cout << "Khach san: " << ten
         << " | Gia moi dem: " << giaDem
         << " | So dem: " << soDem
         << " | Thanh tien: " << tinhGia() << "\n";
}

// ==================== DICH VU VE THAM QUAN ====================
VeThamQuan::VeThamQuan(const string& ten, double gia, int sl)
    : DichVu(ten), giaVe(gia), soLuong(sl) {}

double VeThamQuan::tinhGia() const {
    return giaVe * soLuong;
}

int VeThamQuan::thoiLuong() const {
    return 0;
}

void VeThamQuan::moTa() const {
    cout << "Ve tham quan: " << ten
         << " | Gia mot ve: " << giaVe
         << " | So luong: " << soLuong
         << " | Thanh tien: " << tinhGia() << "\n";
}

// ==================== LOP GOI TOUR - COMPOSITE ====================
GoiTour::GoiTour(const string& ten) : tenTour(ten) {}

string GoiTour::getTenTour() const {
    return tenTour;
}

void GoiTour::themThanhPhan(ThanhPhanTour* tp) {
    if (tp != NULL) danhSach.push_back(tp);
}

int GoiTour::soThanhPhan() const {
    return static_cast<int>(danhSach.size());
}

ThanhPhanTour* GoiTour::layThanhPhan(int viTri) const {
    if (viTri < 0 || viTri >= static_cast<int>(danhSach.size()))
        return NULL;
    return danhSach[viTri];
}

bool GoiTour::coChua(const GoiTour* goiCanTim) const {
    if (this == goiCanTim) return true;

    for (int i = 0; i < static_cast<int>(danhSach.size()); i++) {
        const GoiTour* goiCon = dynamic_cast<const GoiTour*>(danhSach[i]);
        if (goiCon != NULL && goiCon->coChua(goiCanTim))
            return true;
    }
    return false;
}

double GoiTour::tinhGia() const {
    double tong = 0;
    for (int i = 0; i < static_cast<int>(danhSach.size()); i++)
        tong = tong + danhSach[i]->tinhGia();
    return tong;
}

int GoiTour::thoiLuong() const {
    int tongNgay = 0;
    for (int i = 0; i < static_cast<int>(danhSach.size()); i++) {
        int ngay = danhSach[i]->thoiLuong();
        if (ngay > tongNgay) tongNgay = ngay;
    }
    return tongNgay;
}

void GoiTour::moTa() const {
    cout << "Goi tour: " << tenTour
         << " | Tong gia: " << tinhGia()
         << " | Thoi luong: " << thoiLuong() << " ngay\n";
}

void GoiTour::inCay(int cap) const {
    for (int i = 0; i < cap; i++) cout << "    ";
    cout << "- Goi tour: " << tenTour << "\n";

    for (int i = 0; i < static_cast<int>(danhSach.size()); i++) {
        const GoiTour* goiCon = dynamic_cast<const GoiTour*>(danhSach[i]);
        if (goiCon != NULL) {
            goiCon->inCay(cap + 1);
        } else {
            for (int j = 0; j < cap + 1; j++) cout << "    ";
            danhSach[i]->moTa();
        }
    }
}

bool GoiTour::operator<(const GoiTour& goiKhac) const {
    return tinhGia() < goiKhac.tinhGia();
}
