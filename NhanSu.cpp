#include "NhanSu.h"
#include <iostream>
#include <iomanip>
using namespace std;

NhanSu::NhanSu(const string &ma, const string &ten, double donGia) {
    maNS = ma;
    hoTen = ten;
    donGiaNgay = donGia;
}

NhanSu::~NhanSu() {
}

string NhanSu::getMa() {
    return maNS;
}

string NhanSu::getHoTen() {
    return hoTen;
}

double NhanSu::getDonGiaNgay() {
    return donGiaNgay;
}

string NhanSu::getChucVu() {
    return "Nhan su";
}

double NhanSu::tinhChiPhi(int soNgay) {
    return soNgay * donGiaNgay;
}

void NhanSu::hienThi() {
    cout << "[" << maNS << "] " << hoTen << " - " << getChucVu()
         << " (" << fixed << setprecision(0) << tinhChiPhi(1) << " VND/ngay)";
}
