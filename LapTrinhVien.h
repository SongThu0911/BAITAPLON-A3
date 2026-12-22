#ifndef LAPTRINHVIEN_H
#define LAPTRINHVIEN_H

#include "NhanSu.h"

class LapTrinhVien : public NhanSu {
protected:
    string ngonNgu;
public:
    LapTrinhVien(const string &ma, const string &ten, double donGia, const string &nn);
    string getChucVu();
};

#endif
