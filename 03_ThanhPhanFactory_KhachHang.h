#ifndef THANHPHANFACTORY_KHACHHANG_H
#define THANHPHANFACTORY_KHACHHANG_H

#include "01_ThanhPhanTour.h"
#include <memory>
#include <string>

class ThanhPhanFactory {
public:
    static std::unique_ptr<ThanhPhanTour> taoDichVu();
};

class KhachHang {
private:
    std::string hoTen;
    std::string soDienThoai;
public:
    KhachHang(const std::string& ten, const std::string& sdt);
    void hienThi() const;
};

#endif
