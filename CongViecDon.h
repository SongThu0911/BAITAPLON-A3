#ifndef CONGVIECDON_H
#define CONGVIECDON_H

#include "CongViec.h"
#include "NhanSu.h"

class CongViecDon : public CongViec {
protected:
    int soNgayLam;
    double phanTram;
    NhanSu* nguoiPhuTrach;
public:
    CongViecDon(const string &ma, const string &ten, int ngay);

    bool phanCong(NhanSu* ns) override;
    bool capNhatTienDo(double td) override;

    int soNgay() const override;
    double tienDo() const override;
    double chiPhi() const override;
    string getLoai() const override;
    void inCay(int muc) const override;
};

#endif
