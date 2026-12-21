#ifndef CONGVIECKIEMTHU_H
#define CONGVIECKIEMTHU_H

#include "CongViecLapTrinh.h"

class CongViecKiemThu : public CongViecLapTrinh {
private:
    string loaiKiemThu;
    double chiPhiMoiTruong;
public:
    CongViecKiemThu(string ma, string ten, int ngay, string cn, string loaiTest, double cpMT);
    double chiPhi();
    string getLoai();
};

#endif
