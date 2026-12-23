
#ifndef THANHPHANTOUR_H
#define THANHPHANTOUR_H

#include <iostream>
#include <string>

// Cac ham nhap du lieu
int nhapSoNguyen(std::string thongBao);
double nhapTien(std::string thongBao);
std::string nhapChuoi(std::string thongBao);

// Lop co so truu tuong ThanhPhanTour
class ThanhPhanTour {
public:
    // Cac phuong thuc thuan ao
    virtual double tinhGia() const = 0;
    virtual int thoiLuong() const = 0;
    virtual void moTa() const = 0;

    // Ham huy ao
    virtual ~ThanhPhanTour() = default;
};

#endif
