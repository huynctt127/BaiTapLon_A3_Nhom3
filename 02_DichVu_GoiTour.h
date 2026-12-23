#ifndef DICHVU_GOITOUR_H
#define DICHVU_GOITOUR_H

#include "01_ThanhPhanTour.h"
#include <string>
#include <vector>

class DichVu : public ThanhPhanTour {
protected:
    std::string ten;
public:
    DichVu(const std::string& ten);
    std::string getTen() const;
};

class DichVuVanChuyen : public DichVu {
protected:
    double giaVe;
    int soNgay;
public:
    DichVuVanChuyen(const std::string& ten, double gia, int ngay);
    double tinhGia() const override;
    int thoiLuong() const override;
    void moTa() const override;
};

class VeMayBay : public DichVuVanChuyen {
public:
    VeMayBay(const std::string& ten, double gia, int ngay);
    void moTa() const override;
};

class VeXeKhach : public DichVuVanChuyen {
public:
    VeXeKhach(const std::string& ten, double gia, int ngay);
    void moTa() const override;
};

class KhachSan : public DichVu {
private:
    double giaDem;
    int soDem;
public:
    KhachSan(const std::string& ten, double gia, int dem);
    double tinhGia() const override;
    int thoiLuong() const override;
    void moTa() const override;
};

class VeThamQuan : public DichVu {
private:
    double giaVe;
    int soLuong;
public:
    VeThamQuan(const std::string& ten, double gia, int sl);
    double tinhGia() const override;
    int thoiLuong() const override;
    void moTa() const override;
};

// Lop GoiTour - Composite Pattern
class GoiTour : public ThanhPhanTour {
private:
    std::string tenTour;
    // Con tro khong so huu; QuanLyTour quan ly bo nho
    std::vector<ThanhPhanTour*> danhSach;
public:
    explicit GoiTour(const std::string& ten);
    std::string getTenTour() const;
    void themThanhPhan(ThanhPhanTour* tp);
    int soThanhPhan() const;
    ThanhPhanTour* layThanhPhan(int viTri) const;
    bool coChua(const GoiTour* goiCanTim) const;
    double tinhGia() const override;
    int thoiLuong() const override;
    void moTa() const override;
    void inCay(int cap = 0) const;
    bool operator<(const GoiTour& goiKhac) const;
};

#endif
