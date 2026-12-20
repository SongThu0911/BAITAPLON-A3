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
