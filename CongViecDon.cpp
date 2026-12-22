#include "CongViecDon.h"
#include <iostream>
#include <iomanip>
using namespace std;

CongViecDon::CongViecDon(const string &ma, const string &ten, int ngay)
    : CongViec(ma, ten), soNgayLam(ngay), phanTram(0), nguoiPhuTrach(NULL) {
}

bool CongViecDon::phanCong(NhanSu* ns) {
    nguoiPhuTrach = ns;
    return true;
}

bool CongViecDon::capNhatTienDo(double td) {
    if (td < 0) td = 0;
    if (td > 100) td = 100;
    phanTram = td;
    return true;
}

int CongViecDon::soNgay() const {
    return soNgayLam;
}

double CongViecDon::tienDo() const {
    return phanTram;
}

double CongViecDon::chiPhi() const {
    if (nguoiPhuTrach == NULL) return 0;
    return nguoiPhuTrach->tinhChiPhi(soNgayLam);
}

string CongViecDon::getLoai() const {
    return "Cong viec don";
}

void CongViecDon::inCay(int muc) const {
    cout << string(muc * 3, ' ');
    cout << "- [" << maCV << "] " << tenCV
         << " (" << getLoai() << ") | Ngay: " << soNgay()
         << " | Tien do: " << fixed << setprecision(2) << tienDo() << "%"
         << " | Chi phi: " << setprecision(0) << chiPhi() << " VND"
         << " | Nguoi lam: ";
    if (nguoiPhuTrach != NULL) cout << nguoiPhuTrach->getHoTen();
    else cout << "Chua co";
    cout << "\n";
}
