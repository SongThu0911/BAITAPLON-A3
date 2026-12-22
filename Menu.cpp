#include "Menu.h"
#include "Input.h"
#include "CongViecFactory.h"
#include "NhomCongViec.h"
#include "CongViecDon.h"
#include <iostream>
using namespace std;

#include "NhanSu.h"
#include <iostream>
#include <cctype>
using namespace std;

enum BoLoc { TAT_CA, CHI_NHOM, CHI_DON };

// in danh sach danh so, nguoi dung nhap so de chon
// tra ve NULL neu khong co muc nao, nguoi dung chon 0 hoac het du lieu nhap
static CongViec* chonCongViec(DuAn &da, BoLoc loc, const string &tieuDe) {
    const auto &ds = da.getTatCaCV();
    vector<CongViec*> hienCo;
    for (int i = 0; i < (int)ds.size(); i++) {
        if (loc == CHI_NHOM && !ds[i]->laNhom()) continue;
        if (loc == CHI_DON && ds[i]->laNhom()) continue;
        hienCo.push_back(ds[i].get());
    }
    if (hienCo.empty()) {
        cout << "  Khong co muc nao phu hop. Hay tao truoc!\n";
        return NULL;
    }
    cout << tieuDe << ":\n";
    for (int i = 0; i < (int)hienCo.size(); i++) {
        cout << "  " << i + 1 << ". [" << hienCo[i]->getMa() << "] " << hienCo[i]->getTen()
             << " (" << hienCo[i]->getLoai() << ")";
        if (hienCo[i]->getDaCoCha()) cout << " [da co cha]";
        cout << "\n";
    }
    cout << "  0. Quay lai\n";
    int chon = nhapSoNguyen("Chon so: ", 0, (int)hienCo.size());
    if (cin.eof() || chon == 0) return NULL;
    return hienCo[chon - 1];
}

void hienThiMenu() {
    cout << "\n========= QUAN LY DU AN & CONG VIEC =========\n";
    cout << "1. Tao nhom / cong viec\n";
    cout << "2. Them cong viec vao nhom\n";
    cout << "3. Phan cong nhan su\n";
    cout << "4. Cap nhat tien do\n";
    cout << "5. In cay cong viec\n";
    cout << "6. Bao cao chi phi va tien do\n";
    cout << "0. Thoat\n";
    cout << "=============================================\n";
}

void chucNangTao(DuAn &da) {
    cout << "\n--- TAO NHOM / CONG VIEC ---\n";
    cout << "1. Nhom cong viec\n";
    cout << "2. Cong viec lap trinh\n";
    cout << "3. Cong viec kiem thu\n";
    int loai = nhapSoNguyen("Chon loai (1-3): ", 1, 3);
    if (cin.eof()) return;

    string ma = nhapChuoi("Nhap ma (VD: G1, CV1): ");
    if (cin.eof()) return;
    // doi ma ve chu hoa de "cv1" va "CV1" la mot
    for (char &c : ma) c = toupper((unsigned char)c);
    if (da.timCongViec(ma) != NULL) {
        cout << "  Loi: Ma nay da ton tai!\n";
        return;
    }

    string ten = nhapChuoi("Nhap ten: ");
    if (cin.eof()) return;

    CongViec* cv = NULL;
    unique_ptr<CongViec> cv;
    if (loai == 1) {
        cv = CongViecFactory::taoNhom(ma, ten);
    } else {
        int ngay = nhapSoNguyen("Nhap so ngay (1-3650): ", 1, 3650);
        if (cin.eof()) return;
        string cn = nhapChuoi("Nhap cong nghe / ngon ngu: ");
        if (cin.eof()) return;
        if (loai == 2) {
            cv = CongViecFactory::taoLapTrinh(ma, ten, ngay, cn);
        } else {
            string loaiTest = nhapChuoi("Nhap loai kiem thu: ");
            if (cin.eof()) return;
            double cpMT = nhapSoThuc("Nhap chi phi moi truong (VND): ", 0, 1000000000);
            if (cin.eof()) return;
            cv = CongViecFactory::taoKiemThu(ma, ten, ngay, cn, loaiTest, cpMT);
        }
    }

    da.themCongViec(cv);
    da.themCongViec(move(cv));
    cout << "  Da tao thanh cong!\n";
}

void chucNangThemVaoNhom(DuAn &da) {
    cout << "\n--- THEM CONG VIEC VAO NHOM ---\n";
    if (da.getTatCaCV().empty()) {
        cout << "  Du an chua co cong viec nao.\n";
        return;
    }

    string maNhom = nhapChuoi("Nhap ma nhom cha: ");
    if (cin.eof()) return;
    CongViec* cha = da.timCongViec(maNhom);
    if (cha == NULL) {
        cout << "  Loi: Khong tim thay ma " << maNhom << "!\n";
        return;
    }
    NhomCongViec* nhom = dynamic_cast<NhomCongViec*>(cha);
    if (nhom == NULL) {
        cout << "  Loi: Day la cong viec don, khong phai nhom!\n";
        return;
    }

    string maCon = nhapChuoi("Nhap ma cong viec/nhom con: ");
    if (cin.eof()) return;
    CongViec* con = da.timCongViec(maCon);

    string loi;
    if (nhom->themCongViec(con, loi)) {
    CongViec* cha = chonCongViec(da, CHI_NHOM, "Chon nhom cha");
    if (cha == NULL) return;
    CongViec* con = chonCongViec(da, TAT_CA, "Chon cong viec/nhom con");
    if (con == NULL) return;

    string loi;
    if (cha->themCongViec(con, loi)) {
        cout << "  Da them vao nhom thanh cong!\n";
    } else {
        cout << "  Loi: " << loi << "\n";
    }
}

void chucNangPhanCong(DuAn &da) {
    cout << "\n--- PHAN CONG NHAN SU ---\n";
    if (da.getTatCaCV().empty()) {
        cout << "  Du an chua co cong viec nao.\n";
        return;
    }

    vector<NhanSu*> &dsNS = da.getDsNhanSu();
    for (int i = 0; i < (int)dsNS.size(); i++) {
        dsNS[i]->hienThi();
        cout << "\n";
    }

    string maCV = nhapChuoi("Nhap ma cong viec don: ");
    if (cin.eof()) return;
    CongViec* tim = da.timCongViec(maCV);
    if (tim == NULL) {
        cout << "  Loi: Khong tim thay cong viec nay!\n";
        return;
    }
    CongViecDon* cv = dynamic_cast<CongViecDon*>(tim);
    if (cv == NULL) {
        cout << "  Loi: Khong phan cong truc tiep cho nhom duoc!\n";
        return;
    }

    string maNS = nhapChuoi("Nhap ma nhan su: ");
    if (cin.eof()) return;
    NhanSu* ns = da.timNhanSu(maNS);
    if (ns == NULL) {
        cout << "  Loi: Khong tim thay nhan su nay!\n";
        return;
    }

    CongViec* cv = chonCongViec(da, CHI_DON, "Chon cong viec don");
    if (cv == NULL) return;

    const auto &dsNS = da.getDsNhanSu();
    cout << "Danh sach nhan su:\n";
    for (int i = 0; i < (int)dsNS.size(); i++) {
        cout << "  " << i + 1 << ". ";
        dsNS[i]->hienThi();
        cout << "\n";
    }
    cout << "  0. Quay lai\n";
    int chon = nhapSoNguyen("Chon so: ", 0, (int)dsNS.size());
    if (cin.eof() || chon == 0) return;

    NhanSu* ns = dsNS[chon - 1].get();
    cv->phanCong(ns);
    cout << "  Da phan cong " << ns->getHoTen() << " lam " << cv->getTen() << "!\n";
}

void chucNangCapNhatTienDo(DuAn &da) {
    cout << "\n--- CAP NHAT TIEN DO ---\n";
    if (da.getTatCaCV().empty()) {
        cout << "  Du an chua co cong viec nao.\n";
        return;
    }

    string maCV = nhapChuoi("Nhap ma cong viec don: ");
    if (cin.eof()) return;
    CongViec* tim = da.timCongViec(maCV);
    if (tim == NULL) {
        cout << "  Loi: Khong tim thay cong viec nay!\n";
        return;
    }
    CongViecDon* cv = dynamic_cast<CongViecDon*>(tim);
    if (cv == NULL) {
        cout << "  Loi: Nhom tu tinh tien do, khong sua truc tiep duoc!\n";
        return;
    }
    CongViec* cv = chonCongViec(da, CHI_DON, "Chon cong viec don");
    if (cv == NULL) return;

    double td = nhapSoThuc("Nhap tien do (0-100): ", 0, 100);
    if (cin.eof()) return;
    cv->capNhatTienDo(td);
    cout << "  Cap nhat tien do thanh cong!\n";
}
