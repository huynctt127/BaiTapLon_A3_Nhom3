// ==================== LOP HOP DONG TOUR ====================

class HopDongTour {
private:
    string maHopDong;

    // Hai con tro nay chi tham chieu den doi tuong do QuanLyTour quan ly
    KhachHang* khachHang;
    GoiTour* goiTour;

    int soKhach;
    double tongTien;

public:
    HopDongTour(const string& ma, KhachHang* kh, GoiTour* goi, int soLuong)
        : maHopDong(ma), khachHang(kh), goiTour(goi),
          soKhach(soLuong),
          tongTien(goi->tinhGia() * soLuong) {
        if (soKhach >= 10) tongTien = tongTien * 0.95;
    }

    void hienThi() const {
        cout << "\n========== THONG TIN HOP DONG ==========\n";
        cout << "Ma hop dong: " << maHopDong << "\n";
        khachHang->hienThi();
        cout << "Ten tour: " << goiTour->getTenTour() << "\n";
        cout << "So khach: " << soKhach << "\n";
        cout << "Gia mot khach: " << goiTour->tinhGia() << "\n";

        if (soKhach >= 10) cout << "Giam gia: 5%\n";
        else cout << "Giam gia: 0%\n";

        cout << "Tong tien: " << tongTien << "\n";
        cout << "========================================\n";
    }
};

// ==================== LOP QUAN LY TOUR ====================

class QuanLyTour {
private:
    // unique_ptr la chu so huu, tu dong huy doi tuong khi QuanLyTour ket thuc
    vector<unique_ptr<ThanhPhanTour> > danhSachDichVu;
    vector<unique_ptr<GoiTour> > danhSachGoiTour;
    vector<unique_ptr<KhachHang> > danhSachKhachHang;
    vector<unique_ptr<HopDongTour> > danhSachHopDong;

public:
    // Khong can tu viet vong lap delete vi unique_ptr tu giai phong bo nho
    ~QuanLyTour() = default;

    void taoDichVu() {
        unique_ptr<ThanhPhanTour> dv = ThanhPhanFactory::taoDichVu();
        danhSachDichVu.push_back(move(dv));
        cout << "Tao dich vu thanh cong!\n";
    }

    void taoGoiTour() {
        string ten = nhapChuoi("Nhap ten goi tour: ");
        unique_ptr<GoiTour> goi(new GoiTour(ten));
        danhSachGoiTour.push_back(move(goi));
        cout << "Tao goi tour thanh cong!\n";
    }

    void themThanhPhanVaoGoi() {
        if (danhSachGoiTour.size() == 0) {
            cout << "Chua co goi tour nao! Hay tao goi tour truoc.\n";
            return;
        }

        cout << "\n===== DANH SACH GOI TOUR =====\n";
        for (int i = 0; i < static_cast<int>(danhSachGoiTour.size()); i++) {
            cout << i + 1 << ". " << danhSachGoiTour[i]->getTenTour() << "\n";
        }

        int chonGoi;
        do {
            chonGoi = nhapSoNguyen("Chon goi tour can them thanh phan: ");
            if (chonGoi < 1 || chonGoi > static_cast<int>(danhSachGoiTour.size()))
                cout << "Vi tri goi tour khong hop le!\n";
        } while (chonGoi < 1 || chonGoi > static_cast<int>(danhSachGoiTour.size()));

        GoiTour* goiDuocChon = danhSachGoiTour[chonGoi - 1].get();

        cout << "\n1. Them dich vu\n";
        cout << "2. Them mot goi tour con\n";

        int loai;
        do {
            loai = nhapSoNguyen("Chon loai thanh phan: ");
            if (loai < 1 || loai > 2) cout << "Lua chon khong hop le!\n";
        } while (loai < 1 || loai > 2);

        if (loai == 1) {
            if (danhSachDichVu.size() == 0) {
                cout << "Chua co dich vu nao! Hay tao dich vu truoc.\n";
                return;
            }

            cout << "\n===== DANH SACH DICH VU =====\n";
            for (int i = 0; i < static_cast<int>(danhSachDichVu.size()); i++) {
                cout << i + 1 << ". ";
                danhSachDichVu[i]->moTa();
            }

            int chonDV;
            do {
                chonDV = nhapSoNguyen("Chon dich vu can them: ");
                if (chonDV < 1 || chonDV > static_cast<int>(danhSachDichVu.size()))
                    cout << "Vi tri dich vu khong hop le!\n";
            } while (chonDV < 1 || chonDV > static_cast<int>(danhSachDichVu.size()));

            goiDuocChon->themThanhPhan(danhSachDichVu[chonDV - 1].get());
            cout << "Them dich vu vao goi tour thanh cong!\n";
        } else {
            if (danhSachGoiTour.size() < 2) {
                cout << "Can co it nhat hai goi tour de tao goi con!\n";
                return;
            }

            cout << "\n===== DANH SACH GOI TOUR =====\n";
            for (int i = 0; i < static_cast<int>(danhSachGoiTour.size()); i++) {
                cout << i + 1 << ". " << danhSachGoiTour[i]->getTenTour() << "\n";
            }

            int chonCon;
            do {
                chonCon = nhapSoNguyen("Chon goi tour con: ");
                if (chonCon < 1 || chonCon > static_cast<int>(danhSachGoiTour.size()))
                    cout << "Vi tri goi tour khong hop le!\n";
            } while (chonCon < 1 || chonCon > static_cast<int>(danhSachGoiTour.size()));

            GoiTour* goiCon = danhSachGoiTour[chonCon - 1].get();

            if (goiCon == goiDuocChon || goiCon->coChua(goiDuocChon)) {
                cout << "Khong the them! Viec nay se tao vong lap goi tour.\n";
                return;
            }

            goiDuocChon->themThanhPhan(goiCon);
            cout << "Them goi tour con thanh cong!\n";
        }
    }

    void inDanhSachGoiTour() const {
        if (danhSachGoiTour.size() == 0) {
            cout << "Chua co goi tour nao!\n";
            return;
        }

        cout << "\n========== CAY GOI TOUR ==========\n";
        for (int i = 0; i < static_cast<int>(danhSachGoiTour.size()); i++) {
            danhSachGoiTour[i]->inCay();
            cout << "----------------------------------\n";
        }
    }

    void tinhGiaTour() const {
        if (danhSachGoiTour.size() == 0) {
            cout << "Chua co goi tour nao!\n";
            return;
        }

        cout << "\n===== DANH SACH GOI TOUR =====\n";
        for (int i = 0; i < static_cast<int>(danhSachGoiTour.size()); i++) {
            cout << i + 1 << ". " << danhSachGoiTour[i]->getTenTour() << "\n";
        }

        int chon;
        do {
            chon = nhapSoNguyen("Chon goi tour can tinh gia: ");
            if (chon < 1 || chon > static_cast<int>(danhSachGoiTour.size()))
                cout << "Lua chon khong hop le!\n";
        } while (chon < 1 || chon > static_cast<int>(danhSachGoiTour.size()));

        int soKhach;
        do {
            soKhach = nhapSoNguyen("Nhap so luong khach: ");
            if (soKhach <= 0) cout << "So khach phai lon hon 0!\n";
        } while (soKhach <= 0);

        GoiTour* goi = danhSachGoiTour[chon - 1].get();
        double giaMotKhach = goi->tinhGia();
        double tongTien = giaMotKhach * soKhach;

        cout << "Gia mot khach: " << giaMotKhach << "\n";
        cout << "So khach: " << soKhach << "\n";

        if (soKhach >= 10) {
            tongTien = tongTien * 0.95;
            cout << "Duoc giam 5% vi co tu 10 khach tro len.\n";
        } else {
            cout << "Chua du dieu kien giam gia.\n";
        }

        cout << "Tong tien can thanh toan: " << tongTien << "\n";
    }

    void lapHopDong() {
        if (danhSachGoiTour.size() == 0) {
            cout << "Chua co goi tour nao!\n";
            return;
        }

        cout << "\n===== DANH SACH GOI TOUR =====\n";
        for (int i = 0; i < static_cast<int>(danhSachGoiTour.size()); i++) {
            cout << i + 1 << ". " << danhSachGoiTour[i]->getTenTour() << "\n";
        }

        int chon;
        do {
            chon = nhapSoNguyen("Chon goi tour lap hop dong: ");
            if (chon < 1 || chon > static_cast<int>(danhSachGoiTour.size()))
                cout << "Lua chon khong hop le!\n";
        } while (chon < 1 || chon > static_cast<int>(danhSachGoiTour.size()));

        string ten = nhapChuoi("Nhap ho ten khach hang: ");
        string sdt = nhapChuoi("Nhap so dien thoai: ");

        int soKhach;
        do {
            soKhach = nhapSoNguyen("Nhap so luong khach: ");
            if (soKhach <= 0) cout << "So khach phai lon hon 0!\n";
        } while (soKhach <= 0);

        string ma = nhapChuoi("Nhap ma hop dong: ");

        unique_ptr<KhachHang> kh(new KhachHang(ten, sdt));
        KhachHang* khachHangHopDong = kh.get();
        danhSachKhachHang.push_back(move(kh));

        unique_ptr<HopDongTour> hd(
            new HopDongTour(ma, khachHangHopDong,
                            danhSachGoiTour[chon - 1].get(), soKhach)
        );

        danhSachHopDong.push_back(move(hd));
        danhSachHopDong.back()->hienThi();
        cout << "Lap hop dong thanh cong!\n";
    }

    void inDanhSachDichVu() const {
        if (danhSachDichVu.size() == 0) {
            cout << "Chua co dich vu nao!\n";
            return;
        }

        cout << "\n===== DANH SACH DICH VU =====\n";
        for (int i = 0; i < static_cast<int>(danhSachDichVu.size()); i++) {
            cout << i + 1 << ". ";
            danhSachDichVu[i]->moTa();
        }
    }
};
