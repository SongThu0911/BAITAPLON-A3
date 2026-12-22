#include "NhomCongViec.h"
#include <iostream>
#include <iomanip>

NhomCongViec::NhomCongViec(string ma, string ten) : CongViec(ma, ten) {}

string NhomCongViec::getLoai() {
    return "Nhom cong viec";
}

bool NhomCongViec::chuaCongViec(string targetMa) {
    if (maCV == targetMa) return true;
    for (size_t i = 0; i < dsCon.size(); i++) {
        if (dsCon[i]->chuaCongViec(targetMa)) return true;
    }
    return false;
}

bool NhomCongViec::themCongViec(CongViec* cv, string &thongBaoLoi) {
    if (cv == NULL) {
        thongBaoLoi = "Cong viec khong ton tai.";
        return false;
    }
    if (cv->getMa() == maCV) {
        thongBaoLoi = "Khong the them nhom vao chinh no (tao vong lap).";
        return false;
    }
    if (cv->chuaCongViec(maCV)) {
        thongBaoLoi = "Khong the them vi se tao vong lap trong cay cong viec.";
        return false;
    }
    if (cv->getDaCoNhomCha()) {
        thongBaoLoi = "Cong viec nay da thuoc ve mot nhom khac.";
        return false;
    }
    dsCon.push_back(cv);
    cv->setDaCoNhomCha(true);
    return true;
}

int NhomCongViec::soNgay() {
    int tong = 0;
    for (size_t i = 0; i < dsCon.size(); i++) {
        tong += dsCon[i]->soNgay();
    }
    return tong;
}

double NhomCongViec::chiPhi() {
    double tong = 0;
    for (size_t i = 0; i < dsCon.size(); i++) {
        tong += dsCon[i]->chiPhi();
    }
    return tong;
}

double NhomCongViec::tienDo() {
    int tongNgay = 0;
    double tongTrongSo = 0;
    for (size_t i = 0; i < dsCon.size(); i++) {
        int ngay = dsCon[i]->soNgay();
        tongNgay += ngay;
        tongTrongSo += dsCon[i]->tienDo() * ngay;
    }
    if (tongNgay == 0) return 0;
    return tongTrongSo / tongNgay;
}

void NhomCongViec::inCay(int muc) {
    for (int i = 0; i < muc * 4; i++) cout << " ";
    cout << "+ [" << maCV << "] " << tenCV
         << " <NHOM> | Tong ngay: " << soNgay()
         << " | Tien do TB: " << fixed << setprecision(1) << tienDo() << "%"
         << " | Tong chi phi: " << setprecision(0) << chiPhi() << " VND\n";

    if (dsCon.empty()) {
        for (int i = 0; i < (muc + 1) * 4; i++) cout << " ";
        cout << "(Nhom trong)\n";
    } else {
        for (size_t i = 0; i < dsCon.size(); i++) {
            dsCon[i]->inCay(muc + 1);
        }
    }
}
