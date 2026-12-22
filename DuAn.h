#ifndef DUAN_H
#define DUAN_H

#include "CongViec.h"
#include "NhanSu.h"
#include <vector>
#include <memory>
#include <string>
using namespace std;

class DuAn {
private:
    string tenDuAn;
    vector<unique_ptr<CongViec>> tatCaCV; // DuAn so huu, tu giai phong
    vector<unique_ptr<NhanSu>> dsNhanSu;
public:
    DuAn(const string &ten);

    string getTenDuAn() const;
    const vector<unique_ptr<CongViec>>& getTatCaCV() const;
    const vector<unique_ptr<NhanSu>>& getDsNhanSu() const;

    CongViec* timCongViec(const string &ma) const;
    void themCongViec(unique_ptr<CongViec> cv);
};

#endif
