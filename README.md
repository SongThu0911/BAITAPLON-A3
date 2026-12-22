# BAITAPLON-A3
Mỗi nhóm lập kế hoạch phân công từng thành viên thực hiện bài tập lớn A3, nhóm trưởng tạo reposity và quản lý hoạt động chung của nhóm trên github, trình bày kế hoạch và nộp file .pdf (có link reposity)

## Cấu trúc dự án

```text
BAITAPLON-A3/
├── LTHDT A3.dev
├── Thu (1)/
│   ├── CongViec.h
│   ├── NhanSu.h / NhanSu.cpp
│   ├── LapTrinhVien.h / LapTrinhVien.cpp
│   └── LapTrinhVienTruong.h / LapTrinhVienTruong.cpp
├── Tuyet Anh (2)/
│   ├── CongViecDon.h / CongViecDon.cpp
│   ├── CongViecLapTrinh.h / CongViecLapTrinh.cpp
│   └── CongViecKiemThu.h / CongViecKiemThu.cpp
├── Linh (3)/
│   └── NhomCongViec.h / NhomCongViec.cpp
├── Thanh (4)/
│   ├── CongViecFactory.h / CongViecFactory.cpp
│   ├── DuAn.h / DuAn.cpp
│   └── BaoCao.h / BaoCao.cpp
└── My (5)/
    ├── Input.h / Input.cpp
    ├── Menu.h / Menu.cpp
    └── main.cpp
```
# QUẢN LÝ DỰ ÁN & CÔNG VIỆC (A3 - LTHĐT)

Chương trình console viết bằng **C++ (tương thích chuẩn C++98 trở lên)** phục vụ quản lý dự án theo cấu trúc cây công việc nhiều tầng, phân công nhân sự, theo dõi tiến độ và thống kê chi phí.

---

## 1. Tính năng chính

1. **Tạo nhóm / công việc:** hỗ trợ nhóm công việc, công việc lập trình và công việc kiểm thử (có tính thêm chi phí môi trường).
2. **Thêm công việc vào nhóm:** hỗ trợ lồng nhiều cấp theo mẫu **Composite**; tự động chặn thêm nhóm vào chính nó, chặn tạo vòng lặp và chặn một công việc thuộc nhiều nhóm.
3. **Phân công nhân sự:** gán nhân sự cho từng công việc đơn theo danh sách đánh số, có tùy chọn quay lại (`0`).
4. **Cập nhật tiến độ:** nhập phần trăm hoàn thành (`0–100%`) cho từng công việc đơn.
5. **In cây công việc:** hiển thị trực quan cấu trúc phân cấp, số ngày, tiến độ trung bình, chi phí và người phụ trách.
6. **Báo cáo chi phí & tiến độ:** tổng hợp từ các hạng mục gốc (không cộng trùng), tính tiến độ chung theo trọng số số ngày công.

---

## 2. Thiết kế & dữ liệu mẫu

- **Mẫu thiết kế áp dụng:**
  - *Composite:* `NhomCongViec` kế thừa `CongViec`, chứa `vector<CongViec*>` để quản lý cả công việc đơn lẫn nhóm con.
  - *Factory:* `CongViecFactory` tập trung việc khởi tạo các loại công việc (`taoNhom`, `taoLapTrinh`, `taoKiemThu`).
- **Kế thừa & đa hình:**
  - Công việc: `CongViec` → `CongViecDon` → `CongViecLapTrinh` → `CongViecKiemThu` (cộng thêm chi phí môi trường).
  - Nhân sự: `NhanSu` → `LapTrinhVien` → `LapTrinhVienTruong` (cộng thêm phụ cấp quản lý mỗi ngày).
- **An toàn bộ nhớ & nhập liệu:** khóa sao chép ở `DuAn` (tránh `double-free`), dùng `friend class NhomCongViec` để bảo vệ cờ `daCoCha`, kiểm tra định dạng/biên/EOF tập trung ở `Input`.
- **Nhân sự khởi tạo sẵn trong `DuAn`:**
  - `NS01` — Nguyen Van An — Trưởng nhóm (`C++`) — `1.500.000` + phụ cấp `500.000` = `2.000.000 VND/ngày`
  - `NS02` — Tran Thi Binh — Lập trình viên (`Java`) — `1.000.000 VND/ngày`
  - `NS03` — Le Hoang Cuong — Lập trình viên (`QA/Test`) — `900.000 VND/ngày`

---

## 3. Cấu trúc mã nguồn (27 file)

| Thành viên | File phụ trách | Vai trò |
| --- | --- | --- |
| Thu | `CongViec.h`, `NhanSu.h/.cpp`, `LapTrinhVien.h/.cpp`, `LapTrinhVienTruong.h/.cpp` | Lớp cơ sở `CongViec` và hệ thống phân cấp `NhanSu` |
| Tuyết Anh | `CongViecDon.h/.cpp`, `CongViecLapTrinh.h/.cpp`, `CongViecKiemThu.h/.cpp` | Các lớp công việc đơn và tính chi phí kiểm thử |
| Linh | `NhomCongViec.h/.cpp` | Lớp nhóm công việc (Composite), chặn vòng lặp, đệ quy tổng hợp |
| Thanh | `CongViecFactory.h/.cpp`, `DuAn.h/.cpp`, `BaoCao.h/.cpp` | Khởi tạo công việc, quản lý dự án & xuất báo cáo |
| My | `Input.h/.cpp`, `Menu.h/.cpp`, `main.cpp` | Kiểm tra nhập liệu, giao diện menu và hàm `main` |
| Chung | `A3_LTHDT.dev` | File project Dev-C++ |

---

## 4. Hướng dẫn biên dịch và chạy

> **Lưu ý:** Nên đặt thư mục dự án ở đường dẫn **không chứa dấu tiếng Việt** trước khi mở hoặc biên dịch.

### Cách 1: Chạy bằng Dev-C++ (khuyên dùng)
1. Tải toàn bộ mã nguồn về máy (hoặc `git clone https://github.com/SongThu0911/BAITAPLON-A3.git`).
2. Mở file **`A3_LTHDT.dev`** bằng Dev-C++.
3. Nhấn **`F11`** (Compile & Run) để biên dịch và chạy chương trình.

### Cách 2: Biên dịch bằng dòng lệnh (`g++`)
Mở Terminal / Git Bash tại thư mục chứa mã nguồn (đảm bảo không để lẫn file `.cpp` thừa ngoài 13 file nguồn của dự án), rồi chạy:

```bash
g++ -std=c++98 -Wall -Wextra *.cpp -o quan_ly_du_an
```

Chạy chương trình:
- **Windows (PowerShell / CMD):** `.\quan_ly_du_an.exe`
- **Git Bash / Linux / macOS:** `./quan_ly_du_an`

*(Mã nguồn cũng biên dịch sạch 0 cảnh báo với `-std=c++11` và `-std=c++17`.)*

---

## 5. Kịch bản kiểm thử nhanh

Sau khi nhập tên dự án (ví dụ: `He thong QL`), thử tạo dữ liệu sau:
1. Chọn mục `1` tạo lần lượt:
   - Nhóm `G1` — `Giai doan 1`
   - Nhóm `G2` — `Backend`
   - Công việc lập trình `CV1` — `API Auth` — `5` ngày — công nghệ `C++`
   - Công việc kiểm thử `CV2` — `Test API` — `3` ngày — công nghệ `C++` — loại `Integration` — phí môi trường `200000`
2. Chọn mục `2` ghép cây: thêm `G2` vào `G1`, sau đó thêm `CV1` và `CV2` vào `G2`.
3. Chọn mục `3` phân công: gán `CV1` cho `NS01` (`Nguyen Van An`) và `CV2` cho `NS03` (`Le Hoang Cuong`).
4. Chọn mục `4` cập nhật tiến độ: `CV1` = `100`, `CV2` = `50`.
5. Chọn mục `6` xem báo cáo.

**Kết quả kỳ vọng:**
- Tổng số mục: `4`
- Tổng ngày công: `8 ngay` (`5 + 3`)
- Tiến độ chung: `81.25%` (`(100×5 + 50×3) / 8`)
- Tổng chi phí: `12900000 VND` (`10.000.000` cho `CV1` + `2.900.000` cho `CV2`)
