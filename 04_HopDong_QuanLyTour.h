#ifndef HOPDONG_QUANLYTOUR_H
#define HOPDONG_QUANLYTOUR_H

#include "02_DichVu_GoiTour.h"
#include "03_ThanhPhanFactory_KhachHang.h"
#include <memory>
#include <vector>
#include <string>

class HopDongTour {
private:
    std::string maHopDong;
    KhachHang* khachHang;
    GoiTour* goiTour;
    int soKhach;
    double tongTien;
public:
    HopDongTour(const std::string& ma, KhachHang* kh, GoiTour* goi,
                int soLuong);
    void hienThi() const;
};

class QuanLyTour {
private:
    std::vector<std::unique_ptr<ThanhPhanTour> > danhSachDichVu;
    std::vector<std::unique_ptr<GoiTour> > danhSachGoiTour;
    std::vector<std::unique_ptr<KhachHang> > danhSachKhachHang;
    std::vector<std::unique_ptr<HopDongTour> > danhSachHopDong;

public:
    ~QuanLyTour() = default;

    void taoDichVu();
    void taoGoiTour();
    void themThanhPhanVaoGoi();
    void inDanhSachGoiTour() const;
    void tinhGiaTour() const;
    void lapHopDong();
    void inDanhSachDichVu() const;
};

#endif
