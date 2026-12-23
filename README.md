# BÀI TẬP LỚN A3 – NHÓM 03

# ĐỀ TÀI: XÂY DỰNG CHƯƠNG TRÌNH QUẢN LÝ TOUR DU LỊCH

## 1. Giới thiệu đề tài

Dự án xây dựng chương trình quản lý tour du lịch bằng ngôn ngữ lập trình C++, vận dụng các kiến thức lập trình hướng đối tượng (OOP) để tổ chức và quản lý các đối tượng liên quan đến hoạt động du lịch.

Chương trình hỗ trợ quản lý các thành phần tour, dịch vụ, gói tour, khách hàng và hợp đồng tour. Đồng thời, dự án áp dụng các kỹ thuật thiết kế hướng đối tượng nhằm tổ chức mã nguồn rõ ràng, thuận tiện cho việc mở rộng và bảo trì.

## 2. Các chức năng chính

- Quản lý các thành phần của tour.
- Quản lý dịch vụ du lịch.
- Quản lý gói tour.
- Quản lý thông tin khách hàng.
- Quản lý hợp đồng tour.
- Tính toán chi phí và hiển thị thông tin tour.
- Thực hiện các chức năng thông qua menu điều khiển.

## 3. Công nghệ sử dụng

- Ngôn ngữ lập trình: C++.
- Chuẩn ngôn ngữ: C++11.
- Mô hình lập trình: Lập trình hướng đối tượng (OOP).
- Môi trường phát triển: Dev-C++.
- Trình biên dịch: GNU g++.
- Công cụ quản lý mã nguồn: Git và GitHub.

## 4. Cấu trúc dự án

Dự án được tổ chức thành các tệp mã nguồn riêng biệt:

| Tệp mã nguồn | Chức năng |
|---|---|
| `01_ThanhPhanTour.h/.cpp` | Khai báo và cài đặt lớp thành phần tour. |
| `02_DichVu_GoiTour.h/.cpp` | Khai báo và cài đặt các lớp dịch vụ, gói tour. |
| `03_ThanhPhanFactory_KhachHang.h/.cpp` | Khai báo và cài đặt các lớp liên quan đến Factory và khách hàng. |
| `04_HopDong_QuanLyTour.h/.cpp` | Khai báo và cài đặt các lớp hợp đồng, quản lý tour. |
| `05_Menu.h/.cpp` | Xây dựng và xử lý chức năng menu chương trình. |
| `main.cpp` | Tệp chương trình chính, chứa hàm `main()`. |

Các tệp hỗ trợ:

- `.gitignore`: Quy định các tệp không cần đưa vào GitHub.
- `.github/workflows/`: Chứa cấu hình GitHub Actions.
- `README.md`: Tài liệu giới thiệu và hướng dẫn sử dụng chương trình.

## 5. Hướng dẫn sử dụng

Chương trình được xây dựng theo dạng menu. Người dùng lựa chọn chức năng tương ứng và nhập dữ liệu theo yêu cầu hiển thị trên màn hình.

Chi tiết hướng dẫn biên dịch và chạy chương trình được trình bày tại Phụ lục A.

---

# PHỤ LỤC A. HƯỚNG DẪN BIÊN DỊCH VÀ CHẠY CHƯƠNG TRÌNH

## A.1. Sử dụng Dev-C++ trên Windows

1. Mở phần mềm Dev-C++.
2. Tạo hoặc mở dự án C++ và thêm các tệp mã nguồn `.cpp` cùng các tệp khai báo `.h` của chương trình.
3. Đảm bảo các tệp mã nguồn được đặt trong cùng thư mục dự án hoặc được thiết lập đúng đường dẫn.
4. Kiểm tra trình biên dịch và thiết lập chuẩn C++11 trong Compiler Options.
5. Nhấn **Compile & Run (F11)** để biên dịch và chạy chương trình.
6. Nếu chương trình biên dịch thành công, menu quản lý tour sẽ xuất hiện.

## A.2. Sử dụng g++ trên dòng lệnh

Mở Terminal hoặc Command Prompt tại thư mục chứa các tệp mã nguồn và thực hiện lệnh:

```bash
g++ -std=c++11 -Wall -Wextra *.cpp -o QuanLyTour
```

Sau khi biên dịch thành công, chạy chương trình:

- **Windows:** `QuanLyTour.exe`
- **Linux:** `./QuanLyTour`

## A.3. Điều khiển menu

- Chọn các số từ **1 đến 7** để thực hiện các chức năng quản lý tour.
- Chọn **0** để thoát chương trình.
- Nhập dữ liệu theo yêu cầu hiển thị trên màn hình.

---

# PHỤ LỤC B. DANH SÁCH TỆP MÃ NGUỒN

Các tệp chính của dự án bao gồm:

- `01_ThanhPhanTour.cpp`, `01_ThanhPhanTour.h`: Các lớp thành phần tour.
- `02_DichVu_GoiTour.cpp`, `02_DichVu_GoiTour.h`: Các lớp dịch vụ và gói tour.
- `03_ThanhPhanFactory_KhachHang.cpp`, `03_ThanhPhanFactory_KhachHang.h`: Các lớp liên quan đến Factory và khách hàng.
- `04_HopDong_QuanLyTour.cpp`, `04_HopDong_QuanLyTour.h`: Các lớp hợp đồng và quản lý tour.
- `05_Menu.cpp`, `05_Menu.h`: Các chức năng menu.
- `main.cpp`: Tệp chương trình chính, chứa hàm `main()`.
