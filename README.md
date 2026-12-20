# BAITAPLON-A3
Mỗi nhóm lập kế hoạch phân công từng thành viên thực hiện bài tập lớn A3, nhóm trưởng tạo reposity và quản lý hoạt động chung của nhóm trên github, trình bày kế hoạch và nộp file .pdf (có link reposity)
string getChucVu() const override {
    return "Truong nhom (" + ngonNguChinh + ")";
}

double tinhChiPhi(int soNgay) const override {
    return soNgay * (donGiaNgay + phuCapQuanLyNgay);
}

void hienThi() const override {
    cout << "[" << maNS << "] " << hoTen << " (" << getChucVu()
         << " - Don gia: " << fixed << setprecision(0) << donGiaNgay
         << " + Phu cap: " << phuCapQuanLyNgay << " VND/ngay)";
}
i dont understand anything, íts so hard
