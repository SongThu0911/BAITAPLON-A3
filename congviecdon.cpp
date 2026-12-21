#include "CongViecDon.h"
#include <iostream>
#include <iomanip>

CongViecDon::CongViecDon(string ma, string ten, int ngay) : CongViec(ma, ten) {
    soNgayThucHien = ngay;
    phanTram = 0;
    nguoiPhuTrach = NULL;
}

void CongViecDon::phanCong(NhanSu* ns) { nguoiPhuTrach = ns; }
void CongViecDon::capNhatTienDo(double td) { phanTram = td; }
int CongViecDon::soNgay() { return soNgayThucHien; }
double CongViecDon::tienDo() { return phanTram; }

double CongViecDon::chiPhi() {
    if (nguoiPhuTrach == NULL) return 0;
    return nguoiPhuTrach->tinhChiPhi(soNgayThucHien);
}

string CongViecDon::getLoai() { return "Cong viec don"; }

void CongViecDon::inCay(int muc) {
    for (int i = 0; i < muc * 4; i++) cout << " ";
    cout << "- [" << maCV << "] " << tenCV
         << " <" << getLoai() << "> | Ngay: " << soNgay()
         << " | Tien do: " << fixed << setprecision(1) << tienDo() << "%"
         << " | Chi phi: " << setprecision(0) << chiPhi() << " VND"
         << " | Phu trach: ";
    if (nguoiPhuTrach != NULL) cout << nguoiPhuTrach->getHoTen();
    else cout << "Chua phan cong";
    cout << "\n";
}
