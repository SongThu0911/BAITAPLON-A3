#ifndef DUAN_H
#define DUAN_H

#include <string>
#include <vector>
#include "NhanSu.h"
#include "CongViec.h"

class DuAn {
private:
    std::string tenDuAn;
    std::vector<NhanSu*> dsNhanSu;
    std::vector<CongViec*> dsCongViecGoc; // Các công vi?c / nhóm ? c?p cao nh?t
    std::vector<CongViec*> tatCaCongViec; // Luu toàn b? con tr? d? tìm ki?m nhanh

public:
    explicit DuAn(const std::string& ten);
    ~DuAn();

    // Getter / Setter
    std::string getTenDuAn() const;
    const std::vector<NhanSu*>& getDsNhanSu() const;
    const std::vector<CongViec*>& getDsCongViecGoc() const;
    const std::vector<CongViec*>& getTatCaCongViec() const;

    // Qu?n lý nhân s?
    bool themNhanSu(NhanSu* ns);
    NhanSu* timNhanSuTheoMa(const std::string& ma) const;

    // Qu?n lý công vi?c
    bool themCongViecGoc(CongViec* cv);
    bool dangKyCongViec(CongViec* cv); // Dùng khi t?o công vi?c m?i chua g?n vào g?c
    CongViec* timCongViecTheoMa(const std::string& ma) const;

    // Th?ng kê toàn d? án
    double tongSoNgay() const;
    double tongChiPhi() const;
    double tongTienDo() const; // Trung bình có tr?ng s? theo s? ngày
};

#endif
