#include <iostream>
#include "DuAn.h"
#include "BaoCao.h"
#include "Input.h"
#include "Menu.h"
using namespace std;

int main() {
    cout << "CHUONG TRINH QUAN LY DU AN VA CONG VIEC\n";
    string ten = nhapChuoi("Nhap ten du an: ");
    if (cin.eof()) return 0;

    DuAn da(ten);

    while (true) {
        hienThiMenu();
        int chon = nhapSoNguyen("Chon chuc nang: ", 0, 6);
        if (cin.eof()) break;

        switch (chon) {
            case 1: chucNangTao(da); break;
            case 2: chucNangThemVaoNhom(da); break;
            case 3: chucNangPhanCong(da); break;
            case 4: chucNangCapNhatTienDo(da); break;
            case 5: BaoCao::inCayCongViec(da); break;
            case 6: BaoCao::inBaoCaoChiPhiVaTienDo(da); break;
            case 0:
                cout << "Thoat chuong trinh.\n";
                return 0;
        }
        if (cin.eof()) break;
    }
    return 0;
}
