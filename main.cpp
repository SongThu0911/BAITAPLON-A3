#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <sstream>
#include <iomanip>
#include <utility>
using namespace std;
//Khai báo lớp nhân sự
class NhanSu {
protected:
    int ma;
    string ten;
    double donGiaNgay;
public:
    NhanSu(int ma, const string& ten, double donGiaNgay)
        : ma(ma), ten(ten), donGiaNgay(donGiaNgay) {}
    virtual ~NhanSu() {}
    int getMa() const { return ma; }
    string getTen() const { return ten; }
    double getDonGiaNgay() const { return donGiaNgay; }
    virtual string loaiNhanSu() const = 0;
    virtual void hienThi() const {
        cout << "Ma: " << ma
             << " | Ten: " << ten
             << " | Chuc vu: " << loaiNhanSu()
             << " | Don gia/ngay: " << fixed << setprecision(0)
             << donGiaNgay << '\n';
    }
};
//Khai báo lớp lập trình viên 
class LapTrinhVien : public NhanSu {
public:
    LapTrinhVien(int ma, const string& ten, double donGiaNgay)
        : NhanSu(ma, ten, donGiaNgay) {}

    virtual string loaiNhanSu() const {
        return "Lap trinh vien";
    }
};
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
