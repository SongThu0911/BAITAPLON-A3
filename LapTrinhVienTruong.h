#ifndef LAPTRINHVIENTRUONG_H
#define LAPTRINHVIENTRUONG_H

#include "LapTrinhVien.h"

class LapTrinhVienTruong : public LapTrinhVien {
private:
    double phuCapNgay;
public:
    LapTrinhVienTruong(const string &ma, const string &ten, double donGia, const string &nn, double phuCap);
    string getChucVu();
    double tinhChiPhi(int soNgay);
};

#endif
