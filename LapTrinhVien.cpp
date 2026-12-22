#include "LapTrinhVien.h"

LapTrinhVien::LapTrinhVien(const string &ma, const string &ten, double donGia, const string &nn)
    : NhanSu(ma, ten, donGia) {
    ngonNgu = nn;
}

string LapTrinhVien::getChucVu() {
    return "Lap trinh vien (" + ngonNgu + ")";
}
