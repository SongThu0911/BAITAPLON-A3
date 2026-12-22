#include "NhanSu.h"
#include <iostream>
#include <iomanip>
using namespace std;

NhanSu::NhanSu(const string &ma, const string &ten, double donGia)
    : maNS(ma), hoTen(ten), donGiaNgay(donGia) {
}

NhanSu::~NhanSu() {
}

string NhanSu::getMa() const {
    return maNS;
}

string NhanSu::getHoTen() const {
    return hoTen;
}

double NhanSu::getDonGiaNgay() const {
    return donGiaNgay;
}

string NhanSu::getChucVu() const {
    return "Nhan su";
}

double NhanSu::tinhChiPhi(int soNgay) const {
    return soNgay * donGiaNgay;
}

void NhanSu::hienThi() const {
    cout << "[" << maNS << "] " << hoTen << " - " << getChucVu()
         << " (" << fixed << setprecision(0) << tinhChiPhi(1) << " VND/ngay)";
}
