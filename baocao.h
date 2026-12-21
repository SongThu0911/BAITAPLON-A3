#ifndef BAOCAO_H
#define BAOCAO_H

#include "duan.h"

class BaoCao {
public:
    // In bao cao tong hop 
    static void inBaoCaoTongHop(const DuAn& duAn);

    // In bao cao chi tiet tung nhom / cong viec goc
    static void inBaoCaoChiTietTheoHangMuc(const DuAn& duAn);
};

#endif
