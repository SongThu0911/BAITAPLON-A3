#ifndef NHANSU_H
#define NHANSU_H

#include <string>
using namespace std;

class NhanSu {
protected:
    string maNS;
    string hoTen;
    double donGiaNgay;
public:
    NhanSu(const string &ma, const string &ten, double donGia);
    virtual ~NhanSu();

    string getMa();
    string getHoTen();
    double getDonGiaNgay();

    virtual string getChucVu();
    virtual double tinhChiPhi(int soNgay);
    virtual void hienThi();
};

#endif
