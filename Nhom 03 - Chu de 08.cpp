#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <memory>
using namespace std;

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

// ==================== HAM MAIN ====================

int main() {
    QuanLyTour quanLy;
    int chon;

    do {
        cout << "\n========== QUAN LY TOUR DU LICH ==========\n";
        cout << "1. Tao dich vu\n";
        cout << "2. Tao goi tour\n";
        cout << "3. Them thanh phan vao goi tour\n";
        cout << "4. In cay goi tour\n";
        cout << "5. Tinh gia tour theo so luong khach\n";
        cout << "6. Lap hop dong tour\n";
        cout << "7. In danh sach dich vu\n";
        cout << "0. Thoat\n";

        chon = nhapSoNguyen("Nhap lua chon: ");

        switch (chon) {
            case 1:
                quanLy.taoDichVu();
                break;
            case 2:
                quanLy.taoGoiTour();
                break;
            case 3:
                quanLy.themThanhPhanVaoGoi();
                break;
            case 4:
                quanLy.inDanhSachGoiTour();
                break;
            case 5:
                quanLy.tinhGiaTour();
                break;
            case 6:
                quanLy.lapHopDong();
                break;
            case 7:
                quanLy.inDanhSachDichVu();
                break;
            case 0:
                cout << "Cam on ban da su dung chuong trinh!\n";
                break;
            default:
                cout << "Lua chon khong hop le! Vui long chon lai.\n";
        }
    } while (chon != 0);

    return 0;
}
