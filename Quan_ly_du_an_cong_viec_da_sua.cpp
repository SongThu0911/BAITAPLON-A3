#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <utility>

using namespace std;

// ============================================================================
// TIỆN ÍCH KIỂM TRA DỮ LIỆU NHẬP (CHỐNG LỖI NHẬP CHỮ, RỖNG, NGOÀI PHẠM VI)
// ============================================================================
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

string nhapChuoiKhongRong(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            cin.clear();
            continue;
        }
        line = trim(line);
        if (!line.empty()) return line;
        cout << "  [!] Khong duoc de trong. Vui long nhap lai.\n";
    }
}

int nhapSoNguyen(const string& prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            cin.clear();
            continue;
        }
        line = trim(line);
        if (line.empty()) {
            cout << "  [!] Khong duoc de trong. Vui long nhap so.\n";
            continue;
        }
        stringstream ss(line);
        int val;
        char extra;
        if ((ss >> val) && !(ss >> extra)) {
            if (val >= minVal && val <= maxVal) {
                return val;
            }
            cout << "  [!] Gia tri phai nam trong khoang [" << minVal << " - " << maxVal << "].\n";
        } else {
            cout << "  [!] Du lieu khong hop le (yeu cau so nguyen). Vui long nhap lai.\n";
        }
    }
}

double nhapSoThuc(const string& prompt, double minVal, double maxVal) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            cin.clear();
            continue;
        }
        line = trim(line);
        if (line.empty()) {
            cout << "  [!] Khong duoc de trong. Vui long nhap so.\n";
            continue;
        }
        stringstream ss(line);
        double val;
        char extra;
        if ((ss >> val) && !(ss >> extra)) {
            if (val >= minVal && val <= maxVal) {
                return val;
            }
            cout << "  [!] Gia tri phai nam trong khoang [" << minVal << " - " << maxVal << "].\n";
        } else {
            cout << "  [!] Du lieu khong hop le (yeu cau so thuc). Vui long nhap lai.\n";
        }
    }
}

// ============================================================================
// PHÂN CẤP NHÂN SỰ: NhanSu -> LapTrinhVien -> LapTrinhVienTruong
// ============================================================================
class NhanSu {
protected:
    string maNS;
    string hoTen;
    double donGiaNgay;

public:
    NhanSu(string ma, string ten, double donGia)
        : maNS(move(ma)), hoTen(move(ten)), donGiaNgay(donGia) {}
    virtual ~NhanSu() = default;

    string getMa() const { return maNS; }
    string getHoTen() const { return hoTen; }
    double getDonGiaNgay() const { return donGiaNgay; }

    virtual string getChucVu() const { return "Nhan su"; }
    virtual double tinhChiPhi(int soNgay) const {
        return soNgay * donGiaNgay;
    }

    virtual void hienThi() const {
        cout << "[" << maNS << "] " << hoTen << " (" << getChucVu()
             << " - Don gia: " << fixed << setprecision(0) << donGiaNgay << " VND/ngay)";
    }
};

class LapTrinhVien : public NhanSu {
protected:
    string ngonNguChinh;

public:
    LapTrinhVien(string ma, string ten, double donGia, string ngonNgu)
        : NhanSu(move(ma), move(ten), donGia), ngonNguChinh(move(ngonNgu)) {}

    string getChucVu() const override {
        return "Lap trinh vien (" + ngonNguChinh + ")";
    }
};

class LapTrinhVienTruong : public LapTrinhVien {
private:
    double phuCapQuanLyNgay;

public:
    LapTrinhVienTruong(string ma, string ten, double donGia, string ngonNgu, double phuCapNgay)
        : LapTrinhVien(move(ma), move(ten), donGia, move(ngonNgu)),
          phuCapQuanLyNgay(phuCapNgay) {}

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
};

// ============================================================================
// PHÂN CẤP CÔNG VIỆC (COMPOSITE PATTERN)
// CongViec (TT) -> CongViecDon -> CongViecLapTrinh, CongViecKiemThu
//               -> NhomCongViec
// ============================================================================
class CongViec {
protected:
    string maCV;
    string tenCV;
    bool daCoNhomCha;

public:
    CongViec(string ma, string ten)
        : maCV(move(ma)), tenCV(move(ten)), daCoNhomCha(false) {}
    virtual ~CongViec() = default;

    string getMa() const { return maCV; }
    string getTen() const { return tenCV; }
    bool getDaCoNhomCha() const { return daCoNhomCha; }
    void setDaCoNhomCha(bool val) { daCoNhomCha = val; }

    // Các phương thức ảo thuần túy (Đa hình)
    virtual double tienDo() const = 0;
    virtual double chiPhi() const = 0;
    virtual int soNgay() const = 0;
    virtual string getLoai() const = 0;
    virtual void inCay(int muc = 0) const = 0;

    // Kiểm tra đệ quy xem công việc hiện tại có chứa mã targetMa không (dùng chặn vòng lặp)
    virtual bool chuaCongViec(const string& targetMa) const {
        return maCV == targetMa;
    }
};

class CongViecDon : public CongViec {
protected:
    int soNgayThucHien;
    double phanTramHoanThanh;
    shared_ptr<NhanSu> nguoiPhuTrach;

public:
    CongViecDon(string ma, string ten, int ngay)
        : CongViec(move(ma), move(ten)),
          soNgayThucHien(ngay),
          phanTramHoanThanh(0.0),
          nguoiPhuTrach(nullptr) {}

    void phanCong(const shared_ptr<NhanSu>& ns) {
        nguoiPhuTrach = ns;
    }

    void capNhatTienDo(double tienDoMoi) {
        phanTramHoanThanh = tienDoMoi;
    }

    int soNgay() const override {
        return soNgayThucHien;
    }

    double tienDo() const override {
        return phanTramHoanThanh;
    }

    double chiPhi() const override {
        if (!nguoiPhuTrach) return 0.0;
        return nguoiPhuTrach->tinhChiPhi(soNgayThucHien);
    }

    string getLoai() const override {
        return "Cong viec don";
    }

    void inCay(int muc = 0) const override {
        string indent(muc * 4, ' ');
        cout << indent << "- [" << maCV << "] " << tenCV
             << " <" << getLoai() << "> | "
             << "So ngay: " << soNgay() << " | "
             << "Tien do: " << fixed << setprecision(1) << tienDo() << "% | "
             << "Chi phi: " << setprecision(0) << chiPhi() << " VND | "
             << "Phu trach: " << (nguoiPhuTrach ? nguoiPhuTrach->getHoTen() : "Chua phan cong")
             << "\n";
    }
};

class CongViecLapTrinh : public CongViecDon {
private:
    string congNghe;

public:
    CongViecLapTrinh(string ma, string ten, int ngay, string cn)
        : CongViecDon(move(ma), move(ten), ngay), congNghe(move(cn)) {}

    string getLoai() const override {
        return "Lap trinh - " + congNghe;
    }
};

class CongViecKiemThu : public CongViecDon {
private:
    string loaiKiemThu;
    double chiPhiMoiTruong;

public:
    CongViecKiemThu(string ma, string ten, int ngay, string loaiTest, double cpMoiTruong)
        : CongViecDon(move(ma), move(ten), ngay),
          loaiKiemThu(move(loaiTest)),
          chiPhiMoiTruong(cpMoiTruong) {}

    double chiPhi() const override {
        return CongViecDon::chiPhi() + chiPhiMoiTruong;
    }

    string getLoai() const override {
        return "Kiem thu - " + loaiKiemThu;
    }
};

class NhomCongViec : public CongViec {
private:
    vector<shared_ptr<CongViec>> danhSachCon;

public:
    NhomCongViec(string ma, string ten)
        : CongViec(move(ma), move(ten)) {}

    string getLoai() const override {
        return "Nhom cong viec";
    }

    // Kiểm tra đệ quy xem nhóm này có chứa targetMa hay không
    bool chuaCongViec(const string& targetMa) const override {
        if (maCV == targetMa) return true;
        for (const auto& con : danhSachCon) {
            if (con->chuaCongViec(targetMa)) {
                return true;
            }
        }
        return false;
    }

    // Thêm công việc con kèm kiểm tra chặn tạo vòng lặp
    bool themCongViec(const shared_ptr<CongViec>& cv, string& thongBaoLoi) {
        if (!cv) {
            thongBaoLoi = "Cong viec khong ton tai.";
            return false;
        }
        // 1. Chặn tự thêm chính nó vào nó
        if (cv->getMa() == this->maCV) {
            thongBaoLoi = "Khong the them nhom '" + maCV + "' vao chinh no (tao vong lap truc tiep).";
            return false;
        }
        // 2. Chặn thêm tổ tiên vào hậu duệ (nếu cv đã chứa nhóm hiện tại)
        if (cv->chuaCongViec(this->maCV)) {
            thongBaoLoi = "Khong the them '" + cv->getMa() + "' vao '" + this->maCV +
                          "' vi se tao thanh chu trinh (vong lap) trong cay cong viec.";
            return false;
        }
        // 3. Chặn trùng lặp hoặc công việc đã thuộc nhóm khác
        if (cv->getDaCoNhomCha()) {
            thongBaoLoi = "Cong viec '" + cv->getMa() + "' da thuoc ve mot nhom khac.";
            return false;
        }

        danhSachCon.push_back(cv);
        cv->setDaCoNhomCha(true);
        return true;
    }

    // Cộng dồn đệ quy tổng số ngày
    int soNgay() const override {
        int tongNgay = 0;
        for (const auto& con : danhSachCon) {
            tongNgay += con->soNgay();
        }
        return tongNgay;
    }

    // Cộng dồn đệ quy tổng chi phí
    double chiPhi() const override {
        double tongChiPhi = 0.0;
        for (const auto& con : danhSachCon) {
            tongChiPhi += con->chiPhi();
        }
        return tongChiPhi;
    }

    // Trung bình có trọng số (theo số ngày) của các thành phần con
    double tienDo() const override {
        int tongNgay = 0;
        double tongTrongSo = 0.0;
        for (const auto& con : danhSachCon) {
            int ngayCon = con->soNgay();
            tongNgay += ngayCon;
            tongTrongSo += con->tienDo() * ngayCon;
        }
        if (tongNgay == 0) return 0.0;
        return tongTrongSo / tongNgay;
    }

    void inCay(int muc = 0) const override {
        string indent(muc * 4, ' ');
        cout << indent << "+ [" << maCV << "] " << tenCV
             << " <NHOM> | "
             << "Tong ngay: " << soNgay() << " | "
             << "Tien do TB: " << fixed << setprecision(1) << tienDo() << "% | "
             << "Tong chi phi: " << setprecision(0) << chiPhi() << " VND\n";

        if (danhSachCon.empty()) {
            cout << indent << "    (Nhom trong)\n";
        } else {
            for (const auto& con : danhSachCon) {
                con->inCay(muc + 1);
            }
        }
    }
};

// ============================================================================
// FACTORY PATTERN: CongViecFactory
// ============================================================================
class CongViecFactory {
public:
    static shared_ptr<NhomCongViec> taoNhom(const string& ma, const string& ten) {
        return make_shared<NhomCongViec>(ma, ten);
    }

    static shared_ptr<CongViecLapTrinh> taoCongViecLapTrinh(
        const string& ma, const string& ten, int soNgay, const string& congNghe) {
        return make_shared<CongViecLapTrinh>(ma, ten, soNgay, congNghe);
    }

    static shared_ptr<CongViecKiemThu> taoCongViecKiemThu(
        const string& ma, const string& ten, int soNgay, const string& loaiTest, double cpMoiTruong) {
        return make_shared<CongViecKiemThu>(ma, ten, soNgay, loaiTest, cpMoiTruong);
    }
};

// ============================================================================
// LỚP QUẢN LÝ DỰ ÁN: DuAn
// ============================================================================
class DuAn {
private:
    string tenDuAn;
    vector<shared_ptr<CongViec>> tatCaCongViec;
    vector<shared_ptr<NhanSu>> danhSachNhanSu;

public:
    explicit DuAn(string ten) : tenDuAn(move(ten)) {
        // Khởi tạo sẵn một số nhân sự mẫu để thuận tiện kiểm thử chức năng phân công
        danhSachNhanSu.push_back(make_shared<LapTrinhVienTruong>("NS01", "Nguyen Van An", 1500000, "C++/System", 500000));
        danhSachNhanSu.push_back(make_shared<LapTrinhVien>("NS02", "Tran Thi Binh", 1000000, "Backend Java"));
        danhSachNhanSu.push_back(make_shared<LapTrinhVien>("NS03", "Le Hoang Cuong", 900000, "QA / Automation"));
    }

    string getTenDuAn() const { return tenDuAn; }

    shared_ptr<CongViec> timCongViec(const string& ma) const {
        for (const auto& cv : tatCaCongViec) {
            if (cv->getMa() == ma) return cv;
        }
        return nullptr;
    }

    shared_ptr<NhanSu> timNhanSu(const string& ma) const {
        for (const auto& ns : danhSachNhanSu) {
            if (ns->getMa() == ma) return ns;
        }
        return nullptr;
    }

    bool themCongViecMoi(const shared_ptr<CongViec>& cv) {
        if (timCongViec(cv->getMa()) != nullptr) {
            return false;
        }
        tatCaCongViec.push_back(cv);
        return true;
    }

    void themNhanSu(const shared_ptr<NhanSu>& ns) {
        danhSachNhanSu.push_back(ns);
    }

    const vector<shared_ptr<CongViec>>& getTatCaCongViec() const {
        return tatCaCongViec;
    }

    const vector<shared_ptr<NhanSu>>& getDanhSachNhanSu() const {
        return danhSachNhanSu;
    }

    // Lấy danh sách các nút gốc cấp cao nhất của dự án (không bị lồng trong nhóm khác)
    vector<shared_ptr<CongViec>> getCacCongViecGoc() const {
        vector<shared_ptr<CongViec>> roots;
        for (const auto& cv : tatCaCongViec) {
            if (!cv->getDaCoNhomCha()) {
                roots.push_back(cv);
            }
        }
        return roots;
    }

    int tongSoNgayDuAn() const {
        int tong = 0;
        for (const auto& root : getCacCongViecGoc()) {
            tong += root->soNgay();
        }
        return tong;
    }

    double tongChiPhiDuAn() const {
        double tong = 0.0;
        for (const auto& root : getCacCongViecGoc()) {
            tong += root->chiPhi();
        }
        return tong;
    }

    double tienDoTongTheDuAn() const {
        int tongNgay = 0;
        double tongTrongSo = 0.0;
        for (const auto& root : getCacCongViecGoc()) {
            int ngay = root->soNgay();
            tongNgay += ngay;
            tongTrongSo += root->tienDo() * ngay;
        }
        if (tongNgay == 0) return 0.0;
        return tongTrongSo / tongNgay;
    }
};

// ============================================================================
// LỚP BÁO CÁO: BaoCao
// ============================================================================
class BaoCao {
public:
    static void inCayCongViec(const DuAn& duAn) {
        cout << "\n================ CAY CONG VIEC DU AN: " << duAn.getTenDuAn() << " ================\n";
        auto roots = duAn.getCacCongViecGoc();
        if (roots.empty()) {
            cout << "  (Du an chua co cong viec hoac nhom cong viec nao)\n";
        } else {
            for (const auto& root : roots) {
                root->inCay(0);
            }
        }
        cout << "=========================================================================\n";
    }

    static void inBaoCaoChiPhiVaTienDo(const DuAn& duAn) {
        cout << "\n================ BAO CAO CHI PHI & TIEN DO DU AN ================\n";
        cout << "Ten du an          : " << duAn.getTenDuAn() << "\n";
        cout << "Tong so hang muc   : " << duAn.getTatCaCongViec().size() << "\n";
        cout << "Tong so ngay cong  : " << duAn.tongSoNgayDuAn() << " ngay\n";
        cout << "Tien do tong the   : " << fixed << setprecision(2) << duAn.tienDoTongTheDuAn() << "%\n";
        cout << "Tong chi phi du an : " << fixed << setprecision(0) << duAn.tongChiPhiDuAn() << " VND\n";
        cout << "-----------------------------------------------------------------\n";
        cout << "Chi tiet cac hang muc cap cao nhat:\n";
        auto roots = duAn.getCacCongViecGoc();
        if (roots.empty()) {
            cout << "  (Chua co du lieu)\n";
        } else {
            for (const auto& r : roots) {
                cout << "  * [" << r->getMa() << "] " << r->getTen()
                     << " | Ngay: " << r->soNgay()
                     << " | Tien do: " << fixed << setprecision(1) << r->tienDo() << "%"
                     << " | Chi phi: " << setprecision(0) << r->chiPhi() << " VND\n";
            }
        }
        cout << "=================================================================\n";
    }
};

// ============================================================================
// CÁC HÀM CHỨC NĂNG TÁCH RỜI CHO MENU
// ============================================================================
void chucNangTaoNhomHoacCongViec(DuAn& duAn) {
    cout << "\n--- TAO NHOM / CONG VIEC MOI ---\n";
    cout << "1. Nhom cong viec (Composite)\n";
    cout << "2. Cong viec Lap trinh\n";
    cout << "3. Cong viec Kiem thu\n";
    int loai = nhapSoNguyen("Chon loai muon tao (1-3): ", 1, 3);

    string ma = nhapChuoiKhongRong("Nhap ma cong viec/nhom (VD: G1, CV1): ");

    if (duAn.timCongViec(ma) != nullptr) {
        cout << "  [LOI] Ma cong viec/nhom da ton tai.\n";
        return;
    }

    string ten = nhapChuoiKhongRong("Nhap ten cong viec/nhom: ");
    shared_ptr<CongViec> cv;

    if (loai == 1) {
        cv = CongViecFactory::taoNhom(ma, ten);
    } else {
        int ngay = nhapSoNguyen("Nhap so ngay thuc hien (1-3650): ", 1, 3650);
        if (loai == 2) {
            string congNghe = nhapChuoiKhongRong("Nhap cong nghe lap trinh: ");
            cv = CongViecFactory::taoCongViecLapTrinh(ma, ten, ngay, congNghe);
        } else {
            string loaiTest = nhapChuoiKhongRong("Nhap loai kiem thu: ");
            double cpMoiTruong = nhapSoThuc("Nhap chi phi moi truong (VND): ", 0, 1e12);
            cv = CongViecFactory::taoCongViecKiemThu(ma, ten, ngay, loaiTest, cpMoiTruong);
        }
    }

    if (duAn.themCongViecMoi(cv))
        cout << "  [THANH CONG] Da tao cong viec/nhom.\n";
    else
        cout << "  [LOI] Khong the tao cong viec.\n";
}

void chucNangThemCongViecVaoNhom(DuAn& duAn) {
    cout << "\n--- THEM CONG VIEC VAO NHOM ---\n";
    if (duAn.getTatCaCongViec().empty()) {
        cout << "  Du an chua co cong viec nao.\n";
        return;
    }

    string maNhom = nhapChuoiKhongRong("Nhap ma nhom cha: ");
    auto nhom = dynamic_pointer_cast<NhomCongViec>(duAn.timCongViec(maNhom));
    if (!nhom) {
        cout << "  [LOI] Khong tim thay nhom cong viec co ma nay.\n";
        return;
    }

    string maCon = nhapChuoiKhongRong("Nhap ma cong viec/nhom can them: ");
    auto cvCon = duAn.timCongViec(maCon);
    if (!cvCon) {
        cout << "  [LOI] Khong tim thay cong viec/nhom can them.\n";
        return;
    }

    string thongBao;
    if (nhom->themCongViec(cvCon, thongBao))
        cout << "  [THANH CONG] Da them '" << maCon << "' vao nhom '" << maNhom << "'.\n";
    else
        cout << "  [LOI NGHIEP VU] " << thongBao << "\n";
}

void chucNangPhanCongNhanSu(DuAn& duAn) {
    cout << "\n--- PHAN CONG NHAN SU ---\n";
    cout << "Danh sach nhan su:\n";
    for (const auto& ns : duAn.getDanhSachNhanSu()) {
        ns->hienThi();
        cout << "\n";
    }

    string maCV = nhapChuoiKhongRong("Nhap ma cong viec don can phan cong: ");
    auto cv = dynamic_pointer_cast<CongViecDon>(duAn.timCongViec(maCV));
    if (!cv) {
        cout << "  [LOI] Khong tim thay cong viec don. Khong the phan cong truc tiep cho nhom.\n";
        return;
    }

    string maNS = nhapChuoiKhongRong("Nhap ma nhan su: ");
    auto ns = duAn.timNhanSu(maNS);
    if (!ns) {
        cout << "  [LOI] Khong tim thay nhan su.\n";
        return;
    }

    cv->phanCong(ns);
    cout << "  [THANH CONG] Da phan cong " << ns->getHoTen()
         << " vao cong viec " << cv->getTen() << ".\n";
}

void chucNangCapNhatTienDo(DuAn& duAn) {
    cout << "\n--- CAP NHAT TIEN DO ---\n";
    string ma = nhapChuoiKhongRong("Nhap ma cong viec don: ");
    auto cv = dynamic_pointer_cast<CongViecDon>(duAn.timCongViec(ma));
    if (!cv) {
        cout << "  [LOI] Khong tim thay cong viec don.\n";
        return;
    }

    double tienDoMoi = nhapSoThuc("Nhap tien do moi (0-100): ", 0, 100);
    cv->capNhatTienDo(tienDoMoi);
    cout << "  [THANH CONG] Da cap nhat tien do.\n";
}

void chucNangInCayCongViec(const DuAn& duAn) {
    BaoCao::inCayCongViec(duAn);
}

void chucNangBaoCao(const DuAn& duAn) {
    BaoCao::inBaoCaoChiPhiVaTienDo(duAn);
}

void hienThiMenu() {
    cout << "\n\n========== QUAN LY DU AN VA CONG VIEC ==========\n";
    cout << "1. Tao nhom / cong viec\n";
    cout << "2. Them cong viec vao nhom\n";
    cout << "3. Phan cong nhan su\n";
    cout << "4. Cap nhat tien do\n";
    cout << "5. In cay cong viec\n";
    cout << "6. Bao cao chi phi va tien do\n";
    cout << "0. Thoat\n";
    cout << "================================================\n";
}

int main() {
    cout << "CHUONG TRINH QUAN LY DU AN VA CONG VIEC\n";
    string tenDuAn = nhapChuoiKhongRong("Nhap ten du an: ");
    DuAn duAn(tenDuAn);

    while (true) {
        hienThiMenu();
        int chon = nhapSoNguyen("Nhap lua chon: ", 0, 6);

        switch (chon) {
            case 1:
                chucNangTaoNhomHoacCongViec(duAn);
                break;
            case 2:
                chucNangThemCongViecVaoNhom(duAn);
                break;
            case 3:
                chucNangPhanCongNhanSu(duAn);
                break;
            case 4:
                chucNangCapNhatTienDo(duAn);
                break;
            case 5:
                chucNangInCayCongViec(duAn);
                break;
            case 6:
                chucNangBaoCao(duAn);
                break;
            case 0:
                cout << "\nDa thoat chuong trinh. Tam biet!\n";
                return 0;
        }
    }
}
