#include "CongViecKiemThu.h"

CongViecKiemThu::CongViecKiemThu(const string &ma, const string &ten, int ngay, const string &cn, const string &test, double cpMT)
    : CongViecLapTrinh(ma, ten, ngay, cn), loaiTest(test), chiPhiMoiTruong(cpMT) {
}

double CongViecKiemThu::chiPhi() const {
    return CongViecLapTrinh::chiPhi() + chiPhiMoiTruong;
}

string CongViecKiemThu::getLoai() const {
    return "Kiem thu " + loaiTest + " - " + congNghe;
}
