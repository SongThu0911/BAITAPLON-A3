
#include "CongViecLapTrinh.h"

CongViecLapTrinh::CongViecLapTrinh(
    string ma, string ten,
    int ngay, double tienDo,
    double donGia, string ngonNgu
) : CongViecDon(ma, ten, ngay, tienDo, donGia) {

    ngonNguLapTrinh = ngonNgu;
}

void CongViecLapTrinh::hienThi() {
    CongViecDon::hienThi();

    cout << "Ngon ngu lap trinh: "
         << ngonNguLapTrinh << endl;
}
