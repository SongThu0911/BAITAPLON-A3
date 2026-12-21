#ifndef NHOM_CONG_VIEC_H
#define NHOM_CONG_VIEC_H

#include "CongViec.h"
#include <vector>
#include <memory>
#include <string>

class NhomCongViec : public CongViec {
private:
    std::vector<std::shared_ptr<CongViec>> danhSachCon;

public:
    NhomCongViec(std::string ma, std::string ten);

    std::string getLoai() const override;
    bool chuaCongViec(const std::string& targetMa) const override;
    bool themCongViec(const std::shared_ptr<CongViec>& cv, std::string& thongBaoLoi);

    int soNgay() const override;
    double chiPhi() const override;
    double tienDo() const override;
    void inCay(int muc = 0) const override;
};

#endif
