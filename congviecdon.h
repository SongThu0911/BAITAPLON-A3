#ifndef CONGVIECDON_H
#define CONGVIECDON_H

#include "CongViec.h"
#include "NhanSu.h"

class CongViecDon : public CongViec {
protected:
    int soNgayThucHien;
    double phanTram;
    NhanSu* nguoiPhuTrach;
public:
    CongViecDon(string ma, string ten, int ngay);

    void phanCong(NhanSu* ns);
    void capNhatTienDo(double td);

    int soNgay();
    double tienDo();
    double chiPhi();
    string getLoai();
    void inCay(int muc);
};

#endif
