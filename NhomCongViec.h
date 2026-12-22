#ifndef NHOMCONGVIEC_H
#define NHOMCONGVIEC_H

#include "CongViec.h"
#include <vector>
#include <string>

// NhomCongViec "is-a" CongViec vi nhom cung co ma, ten, so ngay, chi phi,
// tien do va in duoc ra cay nhu mot cong viec. Nho do nhom chua duoc ca cong viec
// don lan nhom khac qua cung kieu CongViec* (mau Composite), long nhieu tang.
class NhomCongViec : public CongViec {
private:
    vector<CongViec*> dsCon;
public:
    NhomCongViec(const string &ma, const string &ten);

    string getLoai() const override;
    bool laNhom() const override { return true; }
    bool chuaCongViec(const string &maCanTim) const override;
    bool themCongViec(CongViec* cv, string &thongBaoLoi) override;

    int soNgay() const override;
    double chiPhi() const override;
    double tienDo() const override;
    void inCay(int muc) const override;
};

#endif
