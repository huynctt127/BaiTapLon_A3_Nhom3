// ==================== LOP DICH VU ====================

class DichVu : public ThanhPhanTour {
protected:
    string ten;

public:
    // Khoi tao ten bang danh sach khoi tao
    DichVu(const string& ten) : ten(ten) {}

    // Getter chi doc du lieu nen co const
    string getTen() const {
        return ten;
    }
};

// ==================== DICH VU VAN CHUYEN ====================

class DichVuVanChuyen : public DichVu {
protected:
    double giaVe;
    int soNgay;

public:
    // Khoi tao tat ca thuoc tinh bang danh sach khoi tao
    DichVuVanChuyen(const string& ten, double gia, int ngay)
        : DichVu(ten), giaVe(gia), soNgay(ngay) {}

    double tinhGia() const override {
        return giaVe;
    }

    int thoiLuong() const override {
        return soNgay;
    }

    void moTa() const override {
        cout << "Dich vu van chuyen: " << ten
             << " | Gia: " << giaVe
             << " | Thoi luong: " << soNgay << " ngay\n";
    }
};

class VeMayBay : public DichVuVanChuyen {
public:
    VeMayBay(const string& ten, double gia, int ngay)
        : DichVuVanChuyen(ten, gia, ngay) {}

    void moTa() const override {
        cout << "Ve may bay: " << ten
             << " | Gia: " << giaVe
             << " | Thoi luong: " << soNgay << " ngay\n";
    }
};

class VeXeKhach : public DichVuVanChuyen {
public:
    VeXeKhach(const string& ten, double gia, int ngay)
        : DichVuVanChuyen(ten, gia, ngay) {}

    void moTa() const override {
        cout << "Ve xe khach: " << ten
             << " | Gia: " << giaVe
             << " | Thoi luong: " << soNgay << " ngay\n";
    }
};

// ==================== DICH VU KHACH SAN ====================

class KhachSan : public DichVu {
private:
    double giaDem;
    int soDem;

public:
    KhachSan(const string& ten, double gia, int dem)
        : DichVu(ten), giaDem(gia), soDem(dem) {}

    double tinhGia() const override {
        return giaDem * soDem;
    }

    int thoiLuong() const override {
        return soDem;
    }

    void moTa() const override {
        cout << "Khach san: " << ten
             << " | Gia moi dem: " << giaDem
             << " | So dem: " << soDem
             << " | Thanh tien: " << tinhGia() << "\n";
    }
};

// ==================== DICH VU VE THAM QUAN ====================

class VeThamQuan : public DichVu {
private:
    double giaVe;
    int soLuong;

public:
    VeThamQuan(const string& ten, double gia, int sl)
        : DichVu(ten), giaVe(gia), soLuong(sl) {}

    double tinhGia() const override {
        return giaVe * soLuong;
    }

    int thoiLuong() const override {
        return 0;
    }

    void moTa() const override {
        cout << "Ve tham quan: " << ten
             << " | Gia mot ve: " << giaVe
             << " | So luong: " << soLuong
             << " | Thanh tien: " << tinhGia() << "\n";
    }
};

// ==================== LOP GOI TOUR - COMPOSITE ====================

class GoiTour : public ThanhPhanTour {
private:
    string tenTour;

    // Cac con tro trong danhSach la con tro khong so huu.
    // QuanLyTour quan ly va giai phong cac doi tuong bang unique_ptr.
    vector<ThanhPhanTour*> danhSach;

public:
    explicit GoiTour(const string& ten) : tenTour(ten) {}

    string getTenTour() const {
        return tenTour;
    }

    // Them thanh phan vao goi tour
    void themThanhPhan(ThanhPhanTour* tp) {
        if (tp != NULL) {
            danhSach.push_back(tp);
        }
    }

    int soThanhPhan() const {
        return static_cast<int>(danhSach.size());
    }

    ThanhPhanTour* layThanhPhan(int viTri) const {
        if (viTri < 0 || viTri >= static_cast<int>(danhSach.size())) {
            return NULL;
        }
        return danhSach[viTri];
    }

    // Kiem tra goi con co chua goi can tim hay khong
    bool coChua(const GoiTour* goiCanTim) const {
        if (this == goiCanTim) return true;

        for (int i = 0; i < static_cast<int>(danhSach.size()); i++) {
            const GoiTour* goiCon =
                dynamic_cast<const GoiTour*>(danhSach[i]);

            if (goiCon != NULL && goiCon->coChua(goiCanTim)) {
                return true;
            }
        }
        return false;
    }

    double tinhGia() const override {
        double tong = 0;
        for (int i = 0; i < static_cast<int>(danhSach.size()); i++) {
            tong = tong + danhSach[i]->tinhGia();
        }
        return tong;
    }

    int thoiLuong() const override {
        int tongNgay = 0;
        for (int i = 0; i < static_cast<int>(danhSach.size()); i++) {
            int ngay = danhSach[i]->thoiLuong();
            if (ngay > tongNgay) tongNgay = ngay;
        }
        return tongNgay;
    }

    void moTa() const override {
        cout << "Goi tour: " << tenTour
             << " | Tong gia: " << tinhGia()
             << " | Thoi luong: " << thoiLuong() << " ngay\n";
    }

    // In cay goi tour, ham chi doc du lieu
    void inCay(int cap = 0) const {
        for (int i = 0; i < cap; i++) cout << "    ";
        cout << "- Goi tour: " << tenTour << "\n";

        for (int i = 0; i < static_cast<int>(danhSach.size()); i++) {
            const GoiTour* goiCon =
                dynamic_cast<const GoiTour*>(danhSach[i]);

            if (goiCon != NULL) {
                goiCon->inCay(cap + 1);
            } else {
                for (int j = 0; j < cap + 1; j++) cout << "    ";
                danhSach[i]->moTa();
            }
        }
    }

    // Toan tu < so sanh hai goi tour theo tong gia
    bool operator<(const GoiTour& goiKhac) const {
        return tinhGia() < goiKhac.tinhGia();
    }
};
// Cap nhat
