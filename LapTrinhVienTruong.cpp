#include "LapTrinhVienTruong.h"

LapTrinhVienTruong::LapTrinhVienTruong(const string &ma, const string &ten, double donGia, const string &nn, double phuCap)
    : LapTrinhVien(ma, ten, donGia, nn) {
    phuCapNgay = phuCap;
}

string LapTrinhVienTruong::getChucVu() {
    return "Truong nhom (" + ngonNgu + ")";
}

double LapTrinhVienTruong::tinhChiPhi(int soNgay) {
    // truong nhom co them phu cap quan ly moi ngay
    return soNgay * (donGiaNgay + phuCapNgay);
}
