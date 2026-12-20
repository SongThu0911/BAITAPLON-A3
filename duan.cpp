#include "DuAn.h"

DuAn::DuAn(const std::string& ten) : tenDuAn(ten) {}

DuAn::~DuAn() {
    // Gi?i phóng nhân s?
    for (NhanSu* ns : dsNhanSu) {
        delete ns;
    }
    dsNhanSu.clear();

    // Gi?i phóng các công vi?c g?c (NhomCongViec s? t? d? quy xóa con c?a nó)
    for (CongViec* cv : dsCongViecGoc) {
        delete cv;
    }
    dsCongViecGoc.clear();
    tatCaCongViec.clear();
}

std::string DuAn::getTenDuAn() const { return tenDuAn; }

const std::vector<NhanSu*>& DuAn::getDsNhanSu() const { return dsNhanSu; }

const std::vector<CongViec*>& DuAn::getDsCongViecGoc() const { return dsCongViecGoc; }

const std::vector<CongViec*>& DuAn::getTatCaCongViec() const { return tatCaCongViec; }

bool DuAn::themNhanSu(NhanSu* ns) {
    if (!ns || timNhanSuTheoMa(ns->getMa()) != nullptr) {
        return false; // Trùng mã ho?c con tr? r?ng
    }
    dsNhanSu.push_back(ns);
    return true;
}

NhanSu* DuAn::timNhanSuTheoMa(const std::string& ma) const {
    for (NhanSu* ns : dsNhanSu) {
        if (ns->getMa() == ma) {
            return ns;
        }
    }
    return nullptr;
}

bool DuAn::dangKyCongViec(CongViec* cv) {
    if (!cv || timCongViecTheoMa(cv->getMa()) != nullptr) {
        return false;
    }
    tatCaCongViec.push_back(cv);
    return true;
}

bool DuAn::themCongViecGoc(CongViec* cv) {
    if (!cv || timCongViecTheoMa(cv->getMa()) != nullptr) {
        return false;
    }
    dsCongViecGoc.push_back(cv);
    tatCaCongViec.push_back(cv);
    return true;
}

CongViec* DuAn::timCongViecTheoMa(const std::string& ma) const {
    for (CongViec* cv : tatCaCongViec) {
        if (cv->getMa() == ma) {
            return cv;
        }
    }
    return nullptr;
}

double DuAn::tongSoNgay() const {
    double tong = 0.0;
    for (const CongViec* cv : dsCongViecGoc) {
        tong += cv->soNgay();
    }
    return tong;
}

double DuAn::tongChiPhi() const {
    double tong = 0.0;
    for (const CongViec* cv : dsCongViecGoc) {
        tong += cv->chiPhi();
    }
    return tong;
}

double DuAn::tongTienDo() const {
    double tongNgay = 0.0;
    double tongTrongSo = 0.0;

    for (const CongViec* cv : dsCongViecGoc) {
        double ngay = cv->soNgay();
        tongNgay += ngay;
        tongTrongSo += cv->tienDo() * ngay;
    }

    if (tongNgay == 0.0) return 0.0;
    return tongTrongSo / tongNgay;
}
