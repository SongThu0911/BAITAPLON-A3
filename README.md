# BAITAPLON-A3
Mỗi nhóm lập kế hoạch phân công từng thành viên thực hiện bài tập lớn A3, nhóm trưởng tạo reposity và quản lý hoạt động chung của nhóm trên github, trình bày kế hoạch và nộp file .pdf (có link reposity)
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <sstream>
#include <iomanip>
#include <utility>

using namespace std;

// ============================================================
// 1. NHAN SU: NhanSu -> LapTrinhVien -> LapTrinhVienTruong
// ============================================================

class NhanSu {
protected:
    int ma;
    string ten;
    double donGiaNgay;

public:
    NhanSu(int ma, const string& ten, double donGiaNgay)
        : ma(ma), ten(ten), donGiaNgay(donGiaNgay) {}

    virtual ~NhanSu() {}

    int getMa() const { return ma; }
    string getTen() const { return ten; }
    double getDonGiaNgay() const { return donGiaNgay; }

    virtual string loaiNhanSu() const = 0;

    virtual void hienThi() const {
        cout << "Ma: " << ma
             << " | Ten: " << ten
             << " | Chuc vu: " << loaiNhanSu()
             << " | Don gia/ngay: " << fixed << setprecision(0)
             << donGiaNgay << '\n';
    }
};

class LapTrinhVien : public NhanSu {
public:
    LapTrinhVien(int ma, const string& ten, double donGiaNgay)
        : NhanSu(ma, ten, donGiaNgay) {}

    virtual string loaiNhanSu() const {
        return "Lap trinh vien";
    }
};

class LapTrinhVienTruong : public LapTrinhVien {
public:
    LapTrinhVienTruong(int ma, const string& ten, double donGiaNgay)
        : LapTrinhVien(ma, ten, donGiaNgay) {}

    string loaiNhanSu() const {
        return "Lap trinh vien truong";
    }
};

// ============================================================
// 2. CONG VIEC: Lop truu tuong
// CongViec -> CongViecDon -> CongViecLapTrinh -> CongViecKiemThu
// ============================================================

class CongViec {
protected:
    int ma;
    string ten;
    int ngay;
    double phanTramHoanThanh;
    NhanSu* nguoiPhuTrach; // Du an quan ly vong doi cua nhan su

public:
    CongViec(const string& ten, int ngay, double tienDo)
        : ma(0), ten(ten), ngay(ngay),
          phanTramHoanThanh(tienDo), nguoiPhuTrach(NULL) {}

    virtual ~CongViec() {}

    void setMa(int maMoi) { ma = maMoi; }
    int getMa() const { return ma; }
    string getTen() const { return ten; }

    void ganNhanSu(NhanSu* ns) {
        nguoiPhuTrach = ns;
    }

    NhanSu* getNguoiPhuTrach() const {
        return nguoiPhuTrach;
    }

    virtual bool capNhatTienDo(double phanTram) {
        if (phanTram < 0 || phanTram > 100)
            return false;

        phanTramHoanThanh = phanTram;
        return true;
    }

    // Ba ham ao theo yeu cau de bai
    virtual double tienDo() const = 0;
    virtual double chiPhi() const = 0;
    virtual int soNgay() const = 0;

    virtual string loaiCongViec() const = 0;
    virtual void inCay(int muc = 0) const = 0;

    // Kiem tra mot cay cong viec co chua doi tuong cv hay khong.
    virtual bool chua(const CongViec* cv) const {
        return this == cv;
    }
};

// ============================================================
// 3. CAC LOP CONG VIEC DON - DUNG DUNG THU TU KE THUA DE BAI
// ============================================================

class CongViecDon : public CongViec {
public:
    CongViecDon(const string& ten, int ngay, double tienDo)
        : CongViec(ten, ngay, tienDo) {}

    double tienDo() const {
        return phanTramHoanThanh;
    }

    double chiPhi() const {
        if (nguoiPhuTrach == NULL)
            return 0;

        return ngay * nguoiPhuTrach->getDonGiaNgay();
    }

    int soNgay() const {
        return ngay;
    }

    string loaiCongViec() const {
        return "Cong viec don";
    }

    void inCay(int muc = 0) const {
        cout << string(muc * 4, ' ')
             << "[CV " << ma << "] " << ten
             << " | " << loaiCongViec()
             << " | So ngay: " << ngay
             << " | Tien do: " << fixed << setprecision(2)
             << tienDo() << "%"
             << " | Chi phi: " << fixed << setprecision(0)
             << chiPhi();

        if (nguoiPhuTrach != NULL)
            cout << " | Phu trach: " << nguoiPhuTrach->getTen();
        else
            cout << " | Chua phan cong";

        cout << '\n';
    }
};

class CongViecLapTrinh : public CongViecDon {
public:
    CongViecLapTrinh(const string& ten, int ngay, double tienDo)
        : CongViecDon(ten, ngay, tienDo) {}

    string loaiCongViec() const {
        return "Cong viec lap trinh";
    }
};

class CongViecKiemThu : public CongViecLapTrinh {
public:
    CongViecKiemThu(const string& ten, int ngay, double tienDo)
        : CongViecLapTrinh(ten, ngay, tienDo) {}

    string loaiCongViec() const {
        return "Cong viec kiem thu";
    }
};

// ============================================================
// 4. NHOM CONG VIEC: COMPOSITE, KE THUA CONG VIEC
// ============================================================

class NhomCongViec : public CongViec {
private:
    vector<unique_ptr<CongViec> > danhSach;

public:
    explicit NhomCongViec(const string& ten)
        : CongViec(ten, 0, 0) {}

    // Nhom so huu cac cong viec con.
    bool themCongViec(unique_ptr<CongViec> cv) {
        if (!cv.get())
            return false;

        // Chan them chinh no hoac them mot cay dang chua nhom hien tai.
        if (cv.get() == this || cv->chua(this))
            return false;

        danhSach.push_back(std::move(cv));
        return true;
    }

    bool chua(const CongViec* cv) const {
        if (this == cv)
            return true;

        for (size_t i = 0; i < danhSach.size(); ++i) {
            if (danhSach[i]->chua(cv))
                return true;
        }
        return false;
    }

    // Tien do trung binh co trong so theo so ngay.
    double tienDo() const {
        int tongNgay = soNgay();
        if (tongNgay == 0)
            return 0;

        double tongTienDoTrongSo = 0;
        for (size_t i = 0; i < danhSach.size(); ++i) {
            tongTienDoTrongSo += danhSach[i]->tienDo()
                               * danhSach[i]->soNgay();
        }

        return tongTienDoTrongSo / tongNgay;
    }

    // Chi phi nhom la tong chi phi cac thanh phan, cong don de quy.
    double chiPhi() const {
        double tong = 0;
        for (size_t i = 0; i < danhSach.size(); ++i)
            tong += danhSach[i]->chiPhi();

        return tong;
    }

    // Tong so ngay cua cac thanh phan.
    int soNgay() const {
        int tong = 0;
        for (size_t i = 0; i < danhSach.size(); ++i)
            tong += danhSach[i]->soNgay();

        return tong;
    }

    string loaiCongViec() const {
        return "Nhom cong viec";
    }

    // Khong nhap tien do truc tiep cho nhom.
    bool capNhatTienDo(double) {
        return false;
    }

    void inCay(int muc = 0) const {
        cout << string(muc * 4, ' ')
             << "[NHOM " << ma << "] " << ten
             << " | So ngay: " << soNgay()
             << " | Tien do: " << fixed << setprecision(2)
             << tienDo() << "%"
             << " | Chi phi: " << fixed << setprecision(0)
             << chiPhi() << '\n';

        for (size_t i = 0; i < danhSach.size(); ++i)
            danhSach[i]->inCay(muc + 1);
    }

    CongViec* timCongViec(int maCanTim) {
        if (ma == maCanTim)
            return this;

        for (size_t i = 0; i < danhSach.size(); ++i) {
            if (danhSach[i]->getMa() == maCanTim)
                return danhSach[i].get();

            NhomCongViec* nhom =
                dynamic_cast<NhomCongViec*>(danhSach[i].get());

            if (nhom != NULL) {
                CongViec* kq = nhom->timCongViec(maCanTim);
                if (kq != NULL)
                    return kq;
            }
        }
        return NULL;
    }

    NhomCongViec* timNhom(int maCanTim) {
        if (ma == maCanTim)
            return this;

        for (size_t i = 0; i < danhSach.size(); ++i) {
            NhomCongViec* nhom =
                dynamic_cast<NhomCongViec*>(danhSach[i].get());

            if (nhom != NULL) {
                NhomCongViec* kq = nhom->timNhom(maCanTim);
                if (kq != NULL)
                    return kq;
            }
        }
        return NULL;
    }
};

// ============================================================
// 5. CONG VIEC FACTORY
// ============================================================

class CongViecFactory {
public:
    static unique_ptr<CongViec> taoCongViec(
        int loai, const string& ten, int ngay, double tienDo) {

        switch (loai) {
            case 1:
                return unique_ptr<CongViec>(
                    new CongViecDon(ten, ngay, tienDo));
            case 2:
                return unique_ptr<CongViec>(
                    new CongViecLapTrinh(ten, ngay, tienDo));
            case 3:
                return unique_ptr<CongViec>(
                    new CongViecKiemThu(ten, ngay, tienDo));
            default:
                return unique_ptr<CongViec>();
        }
    }
};

// ============================================================
// 6. DU AN
// ============================================================

class DuAn {
private:
    string tenDuAn;
    unique_ptr<NhomCongViec> nhomGoc;
    vector<unique_ptr<NhanSu> > danhSachNhanSu;
    int maTiepTheo;

public:
    explicit DuAn(const string& ten)
        : tenDuAn(ten),
          nhomGoc(new NhomCongViec("Tat ca cong viec")),
          maTiepTheo(1) {
        nhomGoc->setMa(maTiepTheo++);
    }

    string getTen() const {
        return tenDuAn;
    }

    NhomCongViec* getNhomGoc() const {
        return nhomGoc.get();
    }

    int taoMaMoi() {
        return maTiepTheo++;
    }

    void themNhanSu(unique_ptr<NhanSu> ns) {
        if (ns.get() != NULL)
            danhSachNhanSu.push_back(std::move(ns));
    }

    NhanSu* timNhanSu(int maCanTim) const {
        for (size_t i = 0; i < danhSachNhanSu.size(); ++i) {
            if (danhSachNhanSu[i]->getMa() == maCanTim)
                return danhSachNhanSu[i].get();
        }
        return NULL;
    }

    void inDanhSachNhanSu() const {
        cout << "\n========== DANH SACH NHAN SU ==========\n";
        if (danhSachNhanSu.empty()) {
            cout << "Chua co nhan su.\n";
            return;
        }

        for (size_t i = 0; i < danhSachNhanSu.size(); ++i)
            danhSachNhanSu[i]->hienThi();
    }
};

// ============================================================
// 7. BAO CAO
// ============================================================

class BaoCao {
public:
    void xuatBaoCao(const DuAn& duAn) const {
        const NhomCongViec* goc = duAn.getNhomGoc();

        cout << "\n========== BAO CAO DU AN ==========\n";
        cout << "Ten du an: " << duAn.getTen() << '\n';
        cout << "Tong so ngay: " << goc->soNgay() << '\n';
        cout << "Tong chi phi: " << fixed << setprecision(0)
             << goc->chiPhi() << '\n';
        cout << "Tien do chung: " << fixed << setprecision(2)
             << goc->tienDo() << "%\n";
        cout << "===================================\n";
    }
};

// ============================================================
// 8. CAC HAM NHAP DU LIEU
// Dung getline + stringstream de tranh loi cin.fail va vong lap.
// ============================================================

string nhapChuoi(const string& thongBao) {
    string s;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        if (!s.empty())
            return s;

        cout << "Khong duoc de trong. Vui long nhap lai.\n";
    }
}

int nhapSoNguyen(const string& thongBao, int minValue, int maxValue) {
    string dong;

    while (true) {
        cout << thongBao;
        getline(cin, dong);

        stringstream ss(dong);
        int x;
        char kyTuThua;

        if ((ss >> x) && !(ss >> kyTuThua)
            && x >= minValue && x <= maxValue)
            return x;

        cout << "Du lieu khong hop le. Vui long nhap so tu "
             << minValue << " den " << maxValue << ".\n";
    }
}

double nhapSoThuc(const string& thongBao,
                  double minValue, double maxValue) {
    string dong;

    while (true) {
        cout << thongBao;
        getline(cin, dong);

        stringstream ss(dong);
        double x;
        char kyTuThua;

        if ((ss >> x) && !(ss >> kyTuThua)
            && x >= minValue && x <= maxValue)
            return x;

        cout << "Du lieu khong hop le. Vui long nhap lai.\n";
    }
}

// ============================================================
// 9. CAC CHUC NANG MENU
// ============================================================

void taoNhomCongViec(DuAn& duAn) {
    cout << "\n--- TAO NHOM CONG VIEC ---\n";
    duAn.getNhomGoc()->inCay();

    int maCha = nhapSoNguyen("Nhap ma nhom cha: ", 1, 1000000);
    NhomCongViec* nhomCha = duAn.getNhomGoc()->timNhom(maCha);

    if (nhomCha == NULL) {
        cout << "Khong tim thay nhom cha. Quay lai menu.\n";
        return;
    }

    string ten = nhapChuoi("Nhap ten nhom moi: ");
    unique_ptr<NhomCongViec> nhomMoi(new NhomCongViec(ten));
    nhomMoi->setMa(duAn.taoMaMoi());

    if (nhomCha->themCongViec(unique_ptr<CongViec>(nhomMoi.release())))
        cout << "Tao nhom cong viec thanh cong.\n";
    else
        cout << "Khong the tao nhom cong viec.\n";
}

void themCongViecVaoNhom(DuAn& duAn) {
    cout << "\n--- THEM CONG VIEC VAO NHOM ---\n";
    duAn.getNhomGoc()->inCay();

    int maNhom = nhapSoNguyen("Nhap ma nhom can them cong viec: ",
                              1, 1000000);
    NhomCongViec* nhom = duAn.getNhomGoc()->timNhom(maNhom);

    if (nhom == NULL) {
        cout << "Khong tim thay nhom. Quay lai menu.\n";
        return;
    }

    cout << "\n1. Cong viec don\n";
    cout << "2. Cong viec lap trinh\n";
    cout << "3. Cong viec kiem thu\n";

    int loai = nhapSoNguyen("Chon loai cong viec: ", 1, 3);
    string ten = nhapChuoi("Nhap ten cong viec: ");
    int ngay = nhapSoNguyen("Nhap so ngay (1-3650): ", 1, 3650);
    double tienDo = nhapSoThuc("Nhap phan tram hoan thanh (0-100): ",
                               0, 100);

    unique_ptr<CongViec> cv =
        CongViecFactory::taoCongViec(loai, ten, ngay, tienDo);

    if (!cv.get()) {
        cout << "Khong tao duoc cong viec. Quay lai menu.\n";
        return;
    }

    cv->setMa(duAn.taoMaMoi());

    if (nhom->themCongViec(std::move(cv)))
        cout << "Them cong viec thanh cong.\n";
    else
        cout << "Them cong viec that bai.\n";
}

void phanCongNhanSu(DuAn& duAn) {
    cout << "\n--- PHAN CONG NHAN SU ---\n";
    duAn.getNhomGoc()->inCay();
    duAn.inDanhSachNhanSu();

    int maCV = nhapSoNguyen("Nhap ma cong viec can phan cong: ",
                            1, 1000000);
    CongViec* cv = duAn.getNhomGoc()->timCongViec(maCV);

    if (cv == NULL) {
        cout << "Khong tim thay cong viec. Quay lai menu.\n";
        return;
    }

    if (dynamic_cast<NhomCongViec*>(cv) != NULL) {
        cout << "Chi phan cong nhan su cho cong viec don, khong phan cong cho nhom.\n";
        return;
    }

    int maNS = nhapSoNguyen("Nhap ma nhan su: ", 1, 1000000);
    NhanSu* ns = duAn.timNhanSu(maNS);

    if (ns == NULL) {
        cout << "Khong tim thay nhan su. Quay lai menu.\n";
        return;
    }

    cv->ganNhanSu(ns);
    cout << "Phan cong nhan su thanh cong.\n";
}

void themNhanSu(DuAn& duAn) {
    cout << "\n--- THEM NHAN SU ---\n";
    cout << "1. Lap trinh vien\n";
    cout << "2. Lap trinh vien truong\n";

    int loai = nhapSoNguyen("Chon loai nhan su: ", 1, 2);
    string ten = nhapChuoi("Nhap ho ten: ");
    double donGia = nhapSoThuc("Nhap don gia ngay: ",
                               0, 1000000000);

    int ma = duAn.taoMaMoi();

    if (loai == 1) {
        duAn.themNhanSu(unique_ptr<NhanSu>(
            new LapTrinhVien(ma, ten, donGia)));
    } else {
        duAn.themNhanSu(unique_ptr<NhanSu>(
            new LapTrinhVienTruong(ma, ten, donGia)));
    }

    cout << "Them nhan su thanh cong. Ma nhan su: " << ma << '\n';
}

void capNhatTienDo(DuAn& duAn) {
    cout << "\n--- CAP NHAT TIEN DO ---\n";
    duAn.getNhomGoc()->inCay();

    int ma = nhapSoNguyen("Nhap ma cong viec can cap nhat: ",
                          1, 1000000);
    CongViec* cv = duAn.getNhomGoc()->timCongViec(ma);

    if (cv == NULL) {
        cout << "Khong tim thay cong viec. Quay lai menu.\n";
        return;
    }

    if (dynamic_cast<NhomCongViec*>(cv) != NULL) {
        cout << "Tien do nhom duoc tinh tu cac cong viec thanh phan, khong cap nhat truc tiep.\n";
        return;
    }

    double tienDoMoi = nhapSoThuc("Nhap tien do moi (0-100): ", 0, 100);

    if (cv->capNhatTienDo(tienDoMoi))
        cout << "Cap nhat tien do thanh cong.\n";
    else
        cout << "Tien do khong hop le. Quay lai menu.\n";
}

void inCayCongViec(const DuAn& duAn) {
    cout << "\n========== CAY CONG VIEC ==========\n";
    duAn.getNhomGoc()->inCay();
}

void baoCaoDuAn(const DuAn& duAn, const BaoCao& baoCao) {
    baoCao.xuatBaoCao(duAn);
}

void hienThiMenu() {
    cout << "\n\n========== QUAN LY DU AN VA CONG VIEC ==========\n";
    cout << "1. Tao nhom cong viec\n";
    cout << "2. Them cong viec vao nhom\n";
    cout << "3. Them nhan su\n";
    cout << "4. Phan cong nhan su\n";
    cout << "5. Cap nhat tien do\n";
    cout << "6. In cay cong viec\n";
    cout << "7. Bao cao chi phi va tien do\n";
    cout << "0. Thoat\n";
    cout << "================================================\n";
}

// ============================================================
// 10. MAIN
// ============================================================

int main() {
    cout << "===== CHUONG TRINH QUAN LY DU AN =====\n";
    string tenDuAn = nhapChuoi("Nhap ten du an: ");

    DuAn duAn(tenDuAn);
    BaoCao baoCao;

    int luaChon;

    do {
        hienThiMenu();
        luaChon = nhapSoNguyen("Nhap lua chon: ", 0, 7);

        switch (luaChon) {
            case 1:
                taoNhomCongViec(duAn);
                break;
            case 2:
                themCongViecVaoNhom(duAn);
                break;
            case 3:
                themNhanSu(duAn);
                break;
            case 4:
                phanCongNhanSu(duAn);
                break;
            case 5:
                capNhatTienDo(duAn);
                break;
            case 6:
                inCayCongViec(duAn);
                break;
            case 7:
                baoCaoDuAn(duAn, baoCao);
                break;
            case 0:
                cout << "Da thoat chuong trinh. Cam on ban!\n";
                break;
        }
    } while (luaChon != 0);

    return 0;
}
