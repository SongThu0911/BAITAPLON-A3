#ifndef BAOCAO_H
#define BAOCAO_H

#include "DuAn.h"

class BaoCao {
public:
    // In báo cáo t?ng h?p chi phí & ti?n d? toàn d? án
    static void inBaoCaoTongHop(const DuAn& duAn);

    // In báo cáo chi ti?t t?ng nhóm / công vi?c g?c
    static void inBaoCaoChiTietTheoHangMuc(const DuAn& duAn);
};

#endif
