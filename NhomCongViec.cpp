#include "NhomCongViec.h"
#include <iostream>
#include <iomanip>
#include <utility>

using namespace std;

NhomCongViec::NhomCongViec(string ma, string ten)
    : CongViec(move(ma), move(ten)) {}

string NhomCongViec::getLoai() const {
    return "Nhom cong viec";
}

bool NhomCongViec::chuaCongViec(const string& targetMa) const {
    if (maCV == targetMa) return true;
    for (const auto& con : danhSachCon) {
        if (con && con->chuaCongViec(targetMa)) {
            return true;
        }
    }
    return false;
}

bool NhomCongViec::themCongViec(const shared_ptr<CongViec>& cv, string& thongBaoLoi) {
    if (!cv) {
        thongBaoLoi = "Cong viec khong ton tai.";
        return false;
    }
    if (cv->getMa() == this->maCV) {
        thongBaoLoi = "Khong the them nhom '" + maCV + "' vao chinh no (tao vong lap truc tiep).";
        return false;
    }
    if (cv->chuaCongViec(this->maCV)) {
        thongBaoLoi = "Khong the them '" + cv->getMa() + "' vao '" + this->maCV +
                      "' vi se tao thanh chu trinh (vong lap) trong cay cong viec.";
        return false;
    }
    if (cv->getDaCoNhomCha()) {
        thongBaoLoi = "Cong viec '" + cv->getMa() + "' da thuoc ve mot nhom khac.";
        return false;
    }

    danhSachCon.push_back(cv);
    cv->setDaCoNhomCha(true);
    return true;
}

int NhomCongViec::soNgay() const {
    int tongNgay = 0;
    for (const auto& con : danhSachCon) {
        if (con) tongNgay += con->soNgay();
    }
    return tongNgay;
}

double NhomCongViec::chiPhi() const {
    double tongChiPhi = 0.0;
    for (const auto& con : danhSachCon) {
        if (con) tongChiPhi += con->chiPhi();
    }
    return tongChiPhi;
}

double NhomCongViec::tienDo() const {
    int tongNgay = 0;
    double tongTrongSo = 0.0;
    for (const auto& con : danhSachCon) {
        if (!con) continue;
        int ngayCon = con->soNgay();
        tongNgay += ngayCon;
        tongTrongSo += con->tienDo() * ngayCon;
    }
    return (tongNgay == 0) ? 0.0 : (tongTrongSo / tongNgay);
}

void NhomCongViec::inCay(int muc) const {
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
            if (con) con->inCay(muc + 1);
        }
    }
}
