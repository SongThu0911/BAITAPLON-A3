#ifndef CONGVIECKIEMTHU_H
#define CONGVIECKIEMTHU_H

#include "CongViecLapTrinh.h"

class CongViecKiemThu : public CongViecLapTrinh {
private:
    string loaiTest;
    double chiPhiMoiTruong;
public:
    CongViecKiemThu(const string &ma, const string &ten, int ngay, const string &cn, const string &test, double cpMT);
    double chiPhi() const override;
    string getLoai() const override;
};

#endif
