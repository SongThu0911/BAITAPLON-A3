#include "Menu.h"
#include "Input.h"
#include "CongViecFactory.h"
#include "NhomCongViec.h"
#include "CongViecDon.h"
#include <iostream>
using namespace std;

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
    if (da.timCongViec(ma) != NULL) {
        cout << "  Loi: Ma nay da ton tai!\n";
        return;
    }

    string ten = nhapChuoi("Nhap ten: ");
    if (cin.eof()) return;

    CongViec* cv = NULL;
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

    double td = nhapSoThuc("Nhap tien do (0-100): ", 0, 100);
    if (cin.eof()) return;
    cv->capNhatTienDo(td);
    cout << "  Cap nhat tien do thanh cong!\n";
}
