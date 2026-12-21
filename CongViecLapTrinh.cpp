#include "CongViecLapTrinh.h"

CongViecLapTrinh::CongViecLapTrinh(string ma, string ten, int ngay, string cn)
    : CongViecDon(ma, ten, ngay) {
    congNghe = cn;
}

string CongViecLapTrinh::getLoai() {
    return "Lap trinh - " + congNghe;
}
