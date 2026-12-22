#include "BaoCao.h"
#include <iostream>
#include <iomanip>

void BaoCao::inBaoCaoTongHop(const DuAn& duAn) {
    std::cout << "\n========================================\n";
    std::cout << "   BAO CAO TONG HOP DU AN: " << duAn.getTenDuAn() << "\n";
    std::cout << "========================================\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "- Tong so nhan su    : " << duAn.getDsNhanSu().size() << " nguoi\n";
    std::cout << "- So hang muc goc    : " << duAn.getDsCongViecGoc().size() << " hang muc\n";
    std::cout << "- Tong so ngay       : " << duAn.tongSoNgay() << " ngay\n";
    std::cout << "- Tong chi phi       : " << duAn.tongChiPhi() << " VND\n";
    std::cout << "- Tien do hoan thanh : " << duAn.tongTienDo() << " %\n";
    std::cout << "========================================\n";
}

void BaoCao::inBaoCaoChiTietTheoHangMuc(const DuAn& duAn) {
    const auto& ds = duAn.getDsCongViecGoc();
    if (ds.empty()) {
        std::cout << "\n[Thong bao] Du an chua co cong viec nao.\n";
        return;
    }

    std::cout << "\n----------------------------------------------------------------------\n";
    std::cout << std::left
              << std::setw(10) << "Ma"
              << std::setw(28) << "Ten hang muc"
              << std::setw(10) << "So ngay"
              << std::setw(14) << "Chi phi"
              << "Tien do\n";
    std::cout << "----------------------------------------------------------------------\n";

    std::cout << std::fixed << std::setprecision(1);
    for (const CongViec* cv : ds) {
        std::cout << std::left
                  << std::setw(10) << cv->getMa()
                  << std::setw(28) << cv->getTen()
                  << std::setw(10) << cv->soNgay()
                  << std::setw(14) << std::setprecision(0) << cv->chiPhi()
                  << std::setprecision(1) << cv->tienDo() << "%\n";
    }
    std::cout << "----------------------------------------------------------------------\n";
}
