#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;
// ==================== HAM NHAP DU LIEU AN TOAN ====================
int nhapSoNguyen(const string& thongBao, int minValue, int maxValue) {
    string dong;
    int x;
    while (true) {
        cout << thongBao;
        getline(cin, dong);
        stringstream ss(dong);
        char thua;
        if ((ss >> x) && !(ss >> thua) && x >= minValue && x <= maxValue) {
            return x;
        }
        cout << "Du lieu khong hop le. Vui long nhap lai!\n";
    }
}

double nhapSoThuc(const string& thongBao, double minValue, double maxValue) {
    string dong;
    double x;
    while (true) {
        cout << thongBao;
        getline(cin, dong);
        stringstream ss(dong);
        char thua;
        if ((ss >> x) && !(ss >> thua) && x >= minValue && x <= maxValue) {
            return x;
        }
        cout << "Du lieu khong hop le. Vui long nhap lai!\n";
    }
}

string nhapChuoi(const string& thongBao) {
    string s;
    do {
        cout << thongBao;
        getline(cin, s);
        if (s.empty()) cout << "Khong duoc de trong. Nhap lai!\n";
    } while (s.empty());
    return s;
}

// ==================== LOP NHAN SU ====================

class NhanSu {
protected:
    int maNS;
    string hoTen;
    double donGiaNgay;

public:
    NhanSu(int ma, string ten, double gia) {
        maNS = ma;
        hoTen = ten;
        donGiaNgay = gia;
    }

    virtual ~NhanSu() {}

    int getMa() const { return maNS; }
    string getTen() const { return hoTen; }
    double getDonGiaNgay() const { return donGiaNgay; }

    virtual string loaiNhanSu() const = 0;

    virtual void xuat() const {
        cout << "Ma: " << maNS
             << " | Ho ten: " << hoTen
             << " | Vai tro: " << loaiNhanSu()
             << " | Don gia/ngay: " << fixed << setprecision(2)
             << donGiaNgay << endl;
    }
};

class LapTrinhVien : public NhanSu {
public:
    LapTrinhVien(int ma, string ten, double gia)
        : NhanSu(ma, ten, gia) {}

    virtual string loaiNhanSu() const {
        return "Lap trinh vien";
    }
};

class LapTrinhVienTruong : public LapTrinhVien {
public:
    LapTrinhVienTruong(int ma, string ten, double gia)
        : LapTrinhVien(ma, ten, gia) {}

    virtual string loaiNhanSu() const {
        return "Lap trinh vien truong";
    }
};

// ==================== LOP CONG VIEC ====================

class CongViec {
protected:
    int maCV;
    string tenCV;

public:
    CongViec(int ma, string ten) {
        maCV = ma;
        tenCV = ten;
    }

    virtual ~CongViec() {}

    int getMa() const { return maCV; }
    string getTen() const { return tenCV; }

    virtual double tienDo() const = 0;
    virtual double chiPhi() const = 0;
    virtual int soNgay() const = 0;
    virtual string loaiCongViec() const = 0;
    virtual bool laNhom() const { return false; }

    virtual void inCay(int muc = 0) const = 0;
    virtual bool chuaCongViec(const CongViec* cv) const {
        return this == cv;
    }
};

class CongViecDon : public CongViec {
protected:
    NhanSu* nguoiPhuTrach;
    int ngay;
    double phanTramHoanThanh;

public:
    CongViecDon(int ma, string ten, int n)
        : CongViec(ma, ten) {
        nguoiPhuTrach = NULL;
        ngay = n;
        phanTramHoanThanh = 0;
    }

    void phanCong(NhanSu* ns) {
        nguoiPhuTrach = ns;
    }

    NhanSu* getNguoiPhuTrach() const {
        return nguoiPhuTrach;
    }

    void capNhatTienDo(double p) {
        phanTramHoanThanh = p;
    }

    virtual double tienDo() const {
        return phanTramHoanThanh;
    }

    virtual double chiPhi() const {
        if (nguoiPhuTrach == NULL) return 0;
        return ngay * nguoiPhuTrach->getDonGiaNgay();
    }

    virtual int soNgay() const {
        return ngay;
    }

    virtual void inCay(int muc = 0) const {
        for (int i = 0; i < muc; ++i) cout << "  ";
        cout << "- [" << maCV << "] " << tenCV
             << " (" << loaiCongViec() << ")"
             << " | Ngay: " << ngay
             << " | Tien do: " << fixed << setprecision(1)
             << phanTramHoanThanh << "%"
             << " | Chi phi: " << chiPhi();

        if (nguoiPhuTrach != NULL)
            cout << " | Phu trach: " << nguoiPhuTrach->getTen();
        else
            cout << " | Chua phan cong";

        cout << endl;
    }
};

class CongViecLapTrinh : public CongViecDon {
public:
    CongViecLapTrinh(int ma, string ten, int n)
        : CongViecDon(ma, ten, n) {}

    virtual string loaiCongViec() const {
        return "Lap trinh";
    }
};

class CongViecKiemThu : public CongViecLapTrinh {
public:
    CongViecKiemThu(int ma, string ten, int n)
        : CongViecLapTrinh(ma, ten, n) {}

    virtual string loaiCongViec() const {
        return "Kiem thu";
    }
};

// ==================== COMPOSITE: NHOM CONG VIEC ====================

class NhomCongViec : public CongViec {
private:
    vector<CongViec*> danhSachCon;

public:
    NhomCongViec(int ma, string ten) : CongViec(ma, ten) {}

    virtual bool laNhom() const {
        return true;
    }

    bool themCongViec(CongViec* cv) {
        if (cv == NULL || cv == this) return false;

        // Chan viec dua mot nhom vao chinh no hoac vao nhom con cua no.
        if (cv->chuaCongViec(this)) return false;

        // Khong them trung mot doi tuong vao cung mot nhom.
        for (size_t i = 0; i < danhSachCon.size(); ++i) {
            if (danhSachCon[i] == cv) return false;
        }

        danhSachCon.push_back(cv);
        return true;
    }

    virtual bool chuaCongViec(const CongViec* cv) const {
        if (this == cv) return true;
        for (size_t i = 0; i < danhSachCon.size(); ++i) {
            if (danhSachCon[i]->chuaCongViec(cv)) return true;
        }
        return false;
    }

    virtual int soNgay() const {
        int tong = 0;
        for (size_t i = 0; i < danhSachCon.size(); ++i)
            tong += danhSachCon[i]->soNgay();
        return tong;
    }

    virtual double chiPhi() const {
        double tong = 0;
        for (size_t i = 0; i < danhSachCon.size(); ++i)
            tong += danhSachCon[i]->chiPhi();
        return tong;
    }

    virtual double tienDo() const {
        int tongNgay = soNgay();
        if (tongNgay == 0) return 0;

        double tongTrongSo = 0;
        for (size_t i = 0; i < danhSachCon.size(); ++i) {
            tongTrongSo += danhSachCon[i]->tienDo()
                         * danhSachCon[i]->soNgay();
        }
        return tongTrongSo / tongNgay;
    }

    virtual string loaiCongViec() const {
        return "Nhom cong viec";
    }

    virtual void inCay(int muc = 0) const {
        for (int i = 0; i < muc; ++i) cout << "  ";
        cout << "+ [" << maCV << "] " << tenCV
             << " | So ngay: " << soNgay()
             << " | Tien do: " << fixed << setprecision(1)
             << tienDo() << "%"
             << " | Chi phi: " << chiPhi() << endl;

        for (size_t i = 0; i < danhSachCon.size(); ++i)
            danhSachCon[i]->inCay(muc + 1);
    }
};

// ==================== LOP BAO CAO ====================

class BaoCao {
public:
    static void xuat(const string& tenDuAn, const NhomCongViec* goc) {
        cout << "\n========== BAO CAO DU AN ==========" << endl;
        cout << "Ten du an: " << tenDuAn << endl;
        cout << "Tong so ngay: " << goc->soNgay() << endl;
        cout << "Tong chi phi: " << fixed << setprecision(2)
             << goc->chiPhi() << endl;
        cout << "Tien do chung: " << fixed << setprecision(2)
             << goc->tienDo() << "%" << endl;
        cout << "===================================" << endl;
    }
};

// ==================== FACTORY ====================

class CongViecFactory {
public:
    static CongViec* taoCongViec(int loai, int ma,
                                  const string& ten, int ngay) {
        if (loai == 1)
            return new NhomCongViec(ma, ten);
        if (loai == 2)
            return new CongViecLapTrinh(ma, ten, ngay);
        if (loai == 3)
            return new CongViecKiemThu(ma, ten, ngay);
        return NULL;
    }
};

// ==================== LOP DU AN ====================

class DuAn {
private:
    string tenDuAn;
    NhomCongViec* goc;
    vector<CongViec*> tatCaCongViec;
    vector<NhanSu*> danhSachNhanSu;
    int maTiepTheoCV;
    int maTiepTheoNS;

public:
    DuAn(string ten) {
        tenDuAn = ten;
        goc = new NhomCongViec(0, "CONG VIEC CUA DU AN");
        tatCaCongViec.push_back(goc);
        maTiepTheoCV = 1;
        maTiepTheoNS = 1;
    }

    ~DuAn() {
        for (size_t i = 0; i < tatCaCongViec.size(); ++i)
            delete tatCaCongViec[i];

        for (size_t i = 0; i < danhSachNhanSu.size(); ++i)
            delete danhSachNhanSu[i];
    }

    NhomCongViec* getGoc() const { return goc; }

    int taoMaCV() { return maTiepTheoCV++; }
    int taoMaNS() { return maTiepTheoNS++; }

    void luuCongViec(CongViec* cv) {
        if (cv != NULL) tatCaCongViec.push_back(cv);
    }

    void themNhanSu(NhanSu* ns) {
        if (ns != NULL) danhSachNhanSu.push_back(ns);
    }

    void inDanhSachNhom() const {
        cout << "\nDANH SACH NHOM CONG VIEC:\n";
        for (size_t i = 0; i < tatCaCongViec.size(); ++i) {
            if (tatCaCongViec[i]->laNhom()) {
                cout << "Ma nhom: " << tatCaCongViec[i]->getMa()
                     << " | Ten: " << tatCaCongViec[i]->getTen() << endl;
            }
        }
    }

    void inDanhSachCongViecDon() const {
        cout << "\nDANH SACH CONG VIEC DON:\n";
        bool co = false;
        for (size_t i = 0; i < tatCaCongViec.size(); ++i) {
            if (!tatCaCongViec[i]->laNhom()) {
                tatCaCongViec[i]->inCay();
                co = true;
            }
        }
        if (!co) cout << "Chua co cong viec don.\n";
    }

    NhomCongViec* timNhom(int ma) const {
        for (size_t i = 0; i < tatCaCongViec.size(); ++i) {
            if (tatCaCongViec[i]->getMa() == ma &&
                tatCaCongViec[i]->laNhom()) {
                return (NhomCongViec*)tatCaCongViec[i];
            }
        }
        return NULL;
    }

    CongViecDon* timCongViecDon(int ma) const {
        for (size_t i = 0; i < tatCaCongViec.size(); ++i) {
            if (tatCaCongViec[i]->getMa() == ma &&
                !tatCaCongViec[i]->laNhom()) {
                return (CongViecDon*)tatCaCongViec[i];
            }
        }
        return NULL;
    }

    NhanSu* timNhanSu(int ma) const {
        for (size_t i = 0; i < danhSachNhanSu.size(); ++i)
            if (danhSachNhanSu[i]->getMa() == ma)
                return danhSachNhanSu[i];
        return NULL;
    }

    void inNhanSu() const {
        if (danhSachNhanSu.empty()) {
            cout << "Chua co nhan su.\n";
            return;
        }
        cout << "\nDANH SACH NHAN SU:\n";
        for (size_t i = 0; i < danhSachNhanSu.size(); ++i)
            danhSachNhanSu[i]->xuat();
    }

    void inCayCongViec() const {
        cout << "\nCAY CONG VIEC DU AN: " << tenDuAn << endl;
        goc->inCay();
    }

    void baoCao() const {
        BaoCao::xuat(tenDuAn, goc);
    }
};

// ==================== CAC CHUC NANG MENU ====================

void taoNhomHoacCongViec(DuAn& duAn) {
    cout << "\n1. Tao nhom cong viec\n";
    cout << "2. Tao cong viec lap trinh\n";
    cout << "3. Tao cong viec kiem thu\n";

    int loai = nhapSoNguyen("Chon loai: ", 1, 3);
    string ten = nhapChuoi("Nhap ten: ");
    int ngay = 0;

    if (loai != 1)
        ngay = nhapSoNguyen("Nhap so ngay (1-10000): ", 1, 10000);

    CongViec* cv = CongViecFactory::taoCongViec(
        loai, duAn.taoMaCV(), ten, ngay);

    if (cv == NULL) {
        cout << "Khong tao duoc cong viec.\n";
        return;
    }

    cout << "Chon nhom cha de dua cong viec vao:\n";
    duAn.inDanhSachNhom();
    int maNhom = nhapSoNguyen("Nhap ma nhom cha: ", 0, 1000000);
    NhomCongViec* nhom = duAn.timNhom(maNhom);

    if (nhom == NULL || !nhom->themCongViec(cv)) {
        delete cv;
        cout << "Khong them duoc vao nhom. Da huy tao cong viec.\n";
    } else {
        duAn.luuCongViec(cv);
        cout << "Tao va them thanh cong!\n";
    }
}

void themCongViecVaoNhom(DuAn& duAn) {
    cout << "\nCHON NHOM CAN THEM CONG VIEC:\n";
    duAn.inDanhSachNhom();
    int maNhom = nhapSoNguyen("Nhap ma nhom: ", 0, 1000000);
    NhomCongViec* nhom = duAn.timNhom(maNhom);

    if (nhom == NULL) {
        cout << "Khong tim thay nhom cong viec!\n";
        return;
    }

    cout << "1. Cong viec lap trinh\n";
    cout << "2. Cong viec kiem thu\n";
    int loai = nhapSoNguyen("Chon loai cong viec: ", 1, 2);
    string ten = nhapChuoi("Nhap ten cong viec: ");
    int ngay = nhapSoNguyen("Nhap so ngay (1-10000): ", 1, 10000);

    CongViec* cv = CongViecFactory::taoCongViec(
        loai + 1, duAn.taoMaCV(), ten, ngay);

    if (nhom->themCongViec(cv)) {
        duAn.luuCongViec(cv);
        cout << "Them cong viec vao nhom thanh cong!\n";
    } else {
        delete cv;
        cout << "Khong the them cong viec vao nhom!\n";
    }
}

void themNhanSu(DuAn& duAn) {
    cout << "\n1. Lap trinh vien\n";
    cout << "2. Lap trinh vien truong\n";
    int loai = nhapSoNguyen("Chon loai nhan su: ", 1, 2);

    string ten = nhapChuoi("Nhap ho ten: ");
    double gia = nhapSoThuc("Nhap don gia/ngay: ", 0, 1000000000);

    NhanSu* ns;
    int ma = duAn.taoMaNS();

    if (loai == 1)
        ns = new LapTrinhVien(ma, ten, gia);
    else
        ns = new LapTrinhVienTruong(ma, ten, gia);

    duAn.themNhanSu(ns);
    cout << "Them nhan su thanh cong!\n";
}

void phanCongNhanSu(DuAn& duAn) {
    duAn.inDanhSachCongViecDon();
    int maCV = nhapSoNguyen("Nhap ma cong viec can phan cong: ", 1, 1000000);
    CongViecDon* cv = duAn.timCongViecDon(maCV);

    if (cv == NULL) {
        cout << "Khong tim thay cong viec don!\n";
        return;
    }

    duAn.inNhanSu();
    int maNS = nhapSoNguyen("Nhap ma nhan su: ", 1, 1000000);
    NhanSu* ns = duAn.timNhanSu(maNS);

    if (ns == NULL) {
        cout << "Khong tim thay nhan su!\n";
        return;
    }

    cv->phanCong(ns);
    cout << "Phan cong thanh cong!\n";
}

void capNhatTienDo(DuAn& duAn) {
    duAn.inDanhSachCongViecDon();
    int ma = nhapSoNguyen("Nhap ma cong viec: ", 1, 1000000);
    CongViecDon* cv = duAn.timCongViecDon(ma);

    if (cv == NULL) {
        cout << "Khong tim thay cong viec don!\n";
        return;
    }

    double p = nhapSoThuc("Nhap phan tram hoan thanh (0-100): ", 0, 100);
    cv->capNhatTienDo(p);
    cout << "Cap nhat tien do thanh cong!\n";
}

void chucNangInCay(DuAn& duAn) {
    duAn.inCayCongViec();
}

void chucNangBaoCao(DuAn& duAn) {
    duAn.baoCao();
}

void chucNangXemNhanSu(DuAn& duAn) {
    duAn.inNhanSu();
}

void inCayCongViec(DuAn& duAn) {
    duAn.inCayCongViec();
}

void xuatBaoCao(DuAn& duAn) {
    duAn.baoCao();
}

void xemDanhSachNhanSu(DuAn& duAn) {
    duAn.inNhanSu();
}

// ==================== MAIN ====================

int main() {
    cout << "===== QUAN LY DU AN VA CONG VIEC =====\n";
    string ten = nhapChuoi("Nhap ten du an: ");
    DuAn duAn(ten);

    int chon;
    do {
        cout << "\n========== MENU ==========\n";
        cout << "1. Tao nhom / cong viec\n";
        cout << "2. Them cong viec vao nhom\n";
        cout << "3. Them nhan su\n";
        cout << "4. Phan cong nhan su\n";
        cout << "5. Cap nhat tien do\n";
        cout << "6. In cay cong viec\n";
        cout << "7. Bao cao chi phi va tien do\n";
        cout << "8. Xem danh sach nhan su\n";
        cout << "0. Thoat\n";
        cout << "==========================\n";

        chon = nhapSoNguyen("Nhap lua chon: ", 0, 8);

        switch (chon) {
        case 1:
            taoNhomHoacCongViec(duAn);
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
            chucNangInCay(duAn);
            break;
        case 7:
            chucNangBaoCao(duAn);
            break;
        case 8:
            chucNangXemNhanSu(duAn);
            break;
        case 0:
            cout << "Da thoat chuong trinh!\n";
            break;
        }
    } while (chon != 0);

    return 0;
}
