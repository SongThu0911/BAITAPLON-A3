#include "CongViecKiemThu.h"

CongViecKiemThu::CongViecKiemThu(string ma, string ten, int ngay, string cn, string loaiTest, double cpMT)
    : CongViecLapTrinh(ma, ten, ngay, cn) {
    loaiKiemThu = loaiTest;
    chiPhiMoiTruong = cpMT;
}

double CongViecKiemThu::chiPhi() {
    return CongViecLapTrinh::chiPhi() + chiPhiMoiTruong;
}

string CongViecKiemThu::getLoai() {
    return "Kiem thu (" + loaiKiemThu + ") - " + congNghe;
}
