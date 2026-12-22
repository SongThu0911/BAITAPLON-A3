#include "BaoCao.h"
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

void BaoCao::inCayCongViec(const DuAn &da) {
    cout << "\n--- CAY CONG VIEC DU AN: " << da.getTenDuAn() << " ---\n";
    const auto &ds = da.getTatCaCV();
    bool coCV = false;
    for (int i = 0; i < (int)ds.size(); i++) {
        if (!ds[i]->getDaCoCha()) {
            ds[i]->inCay(0);
            coCV = true;
        }
    }
    if (!coCV) cout << "  Chua co cong viec nao.\n";
}

void BaoCao::inBaoCaoChiPhiVaTienDo(const DuAn &da) {
    const auto &ds = da.getTatCaCV();
    int tongNgay = 0;
    double tongCP = 0;
    double tongTrongSo = 0;

    // chi cong cac hang muc goc (chua co nhom cha) de khong bi cong trung
    // moi muc chi tinh 1 lan: vua cong tong, vua ghi san dong chi tiet
    ostringstream chiTiet;
    chiTiet << fixed;
    for (int i = 0; i < (int)ds.size(); i++) {
        if (ds[i]->getDaCoCha()) continue;
        int n = ds[i]->soNgay();
        double cp = ds[i]->chiPhi();
        double td = ds[i]->tienDo();
        tongNgay += n;
        tongCP += cp;
        tongTrongSo += td * n;
        chiTiet << "  * [" << ds[i]->getMa() << "] " << ds[i]->getTen()
                << " | Ngay: " << n
                << " | Tien do: " << setprecision(2) << td << "%"
                << " | Chi phi: " << setprecision(0) << cp << " VND\n";
    }

    double tienDoTong = 0;
    if (tongNgay > 0) tienDoTong = tongTrongSo / tongNgay;

    cout << "\n--- BAO CAO CHI PHI VA TIEN DO ---\n";
    cout << "Ten du an          : " << da.getTenDuAn() << "\n";
    cout << "Tong so muc        : " << ds.size() << "\n";
    cout << "Tong ngay cong     : " << tongNgay << " ngay\n";
    cout << "Tien do chung      : " << fixed << setprecision(2) << tienDoTong << "%\n";
    cout << "Tong chi phi       : " << setprecision(0) << tongCP << " VND\n";

    cout << "Cac hang muc cap cao nhat:\n";
    if (chiTiet.str().empty()) cout << "  (Chua co du lieu)\n";
    else cout << chiTiet.str();
}
