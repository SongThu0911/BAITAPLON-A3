#include "DuAn.h"
#include "LapTrinhVien.h"
#include "LapTrinhVienTruong.h"

DuAn::DuAn(const string &ten) : tenDuAn(ten) {
    // tao san 3 nhan su de test nhanh
    dsNhanSu.push_back(make_unique<LapTrinhVienTruong>("NS01", "Nguyen Van An", 1500000, "C++", 500000));
    dsNhanSu.push_back(make_unique<LapTrinhVien>("NS02", "Tran Thi Binh", 1000000, "Java"));
    dsNhanSu.push_back(make_unique<LapTrinhVien>("NS03", "Le Hoang Cuong", 900000, "QA/Test"));
}

string DuAn::getTenDuAn() const {
    return tenDuAn;
}

const vector<unique_ptr<CongViec>>& DuAn::getTatCaCV() const {
    return tatCaCV;
}

const vector<unique_ptr<NhanSu>>& DuAn::getDsNhanSu() const {
    return dsNhanSu;
}

CongViec* DuAn::timCongViec(const string &ma) const {
    for (int i = 0; i < (int)tatCaCV.size(); i++) {
        if (tatCaCV[i]->getMa() == ma) return tatCaCV[i].get();
    }
    return NULL;
}

void DuAn::themCongViec(unique_ptr<CongViec> cv) {
    tatCaCV.push_back(move(cv));
}
