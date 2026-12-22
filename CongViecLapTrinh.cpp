#include "CongViecLapTrinh.h"

CongViecLapTrinh::CongViecLapTrinh(const string &ma, const string &ten, int ngay, const string &cn)
    : CongViecDon(ma, ten, ngay), congNghe(cn) {
}

string CongViecLapTrinh::getLoai() const {
    return "Lap trinh - " + congNghe;
}
