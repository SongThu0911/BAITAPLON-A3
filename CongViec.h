#ifndef CONGVIEC_H
#define CONGVIEC_H

#include <string>
using namespace std;

class CongViec {
protected:
    string maCV;
    string tenCV;
    bool daCoCha; // danh dau de tranh 1 cong viec bi them vao 2 nhom
    friend class NhomCongViec; // chi nhom moi duoc danh dau daCoCha
public:
    CongViec(const string &ma, const string &ten) {
        maCV = ma;
        tenCV = ten;
        daCoCha = false;
    }
    virtual ~CongViec() {}

    string getMa() { return maCV; }
    string getTen() { return tenCV; }
    bool getDaCoCha() { return daCoCha; }
    virtual bool laNhom() { return false; }

    virtual double tienDo() = 0;
    virtual double chiPhi() = 0;
    virtual int soNgay() = 0;
    virtual string getLoai() = 0;
    virtual void inCay(int muc) = 0;

    // kiem tra xem cong viec nay co chua maCanTim khong (de chan vong lap)
    virtual bool chuaCongViec(const string &maCanTim) {
        return maCV == maCanTim;
    }
};

#endif
