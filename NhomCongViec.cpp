#include "NhomCongViec.h"
#include <iostream>
#include <iomanip>
using namespace std;

NhomCongViec::NhomCongViec(const string &ma, const string &ten)
    : CongViec(ma, ten) {
}

string NhomCongViec::getLoai() const {
    return "Nhom cong viec";
}

bool NhomCongViec::chuaCongViec(const string &maCanTim) const {
    if (maCV == maCanTim) return true;
    for (int i = 0; i < (int)dsCon.size(); i++) {
        if (dsCon[i]->chuaCongViec(maCanTim)) return true;
    }
    return false;
}

bool NhomCongViec::themCongViec(CongViec* cv, string &thongBaoLoi) {
    if (cv == NULL) {
        thongBaoLoi = "Khong tim thay cong viec can them.";
        return false;
    }
    // chan them chinh no vao no
    if (*cv == *this) {
        thongBaoLoi = "Khong the them nhom vao chinh no.";
        return false;
    }
    // chan vong lap (vd: A chua B, khong duoc them A vao B)
    if (cv->chuaCongViec(maCV)) {
        thongBaoLoi = "Khong the them vi bi vong lap.";
        return false;
    }
    if (cv->getDaCoCha()) {
        thongBaoLoi = "Cong viec nay da nam trong nhom khac roi.";
        return false;
    }
    dsCon.push_back(cv);
    cv->daCoCha = true;
    return true;
}

int NhomCongViec::soNgay() const {
    int tong = 0;
    for (int i = 0; i < (int)dsCon.size(); i++) {
        tong += dsCon[i]->soNgay();
    }
    return tong;
}

double NhomCongViec::chiPhi() const {
    double tong = 0;
    for (int i = 0; i < (int)dsCon.size(); i++) {
        tong += dsCon[i]->chiPhi();
    }
    return tong;
}

double NhomCongViec::tienDo() const {
    int tongNgay = 0;
    double tongTrongSo = 0;
    for (int i = 0; i < (int)dsCon.size(); i++) {
        int n = dsCon[i]->soNgay();
        tongNgay += n;
        tongTrongSo += dsCon[i]->tienDo() * n;
    }
    if (tongNgay == 0) return 0; // tranh chia cho 0 khi nhom rong
    return tongTrongSo / tongNgay;
}

void NhomCongViec::inCay(int muc) const {
    cout << string(muc * 3, ' ');
    cout << "+ [" << maCV << "] " << tenCV
         << " (NHOM) | Ngay: " << soNgay()
         << " | Tien do TB: " << fixed << setprecision(2) << tienDo() << "%"
         << " | Chi phi: " << setprecision(0) << chiPhi() << " VND\n";

    if (dsCon.empty()) {
        cout << string((muc + 1) * 3, ' ');
        cout << "(trong)\n";
    } else {
        for (int i = 0; i < (int)dsCon.size(); i++) {
            dsCon[i]->inCay(muc + 1);
        }
    }
}
