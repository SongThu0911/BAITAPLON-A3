#include "CongViecLapTrinh.h"

CongViecLapTrinh::CongViecLapTrinh(const string &ma, const string &ten, int ngay, const string &cn)
    : CongViecDon(ma, ten, ngay), congNghe(cn) {
}

string CongViecLapTrinh::getLoai() const {
CongViecLapTrinh::CongViecLapTrinh(string ma, string ten, int ngay, string cn)
    : CongViecDon(ma, ten, ngay) {
    congNghe = cn;
}

string CongViecLapTrinh::getLoai() {
    return "Lap trinh - " + congNghe;
}
