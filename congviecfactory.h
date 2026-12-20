#ifndef CONGVIECFACTORY_H
#define CONGVIECFACTORY_H

#include <string>
#include "CongViec.h"
#include "NhanSu.h"

enum class LoaiCongViec {
    LAP_TRINH = 1,
    KIEM_THU = 2,
    NHOM = 3
};

class CongViecFactory {
public:
    // T?o nhanh công vi?c don ho?c nhóm công vi?c
    static CongViec* taoCongViec(
        LoaiCongViec loai,
        const std::string& ma,
        const std::string& ten,
        double soNgayDuKien = 0,
        NhanSu* nguoiPhuTrach = nullptr,
        double phanTramHoanThanh = 0.0
    );

    // Overload ti?n l?i khi t?o nhóm công vi?c (ch? c?n mã và tên)
    static CongViec* taoNhomCongViec(const std::string& ma, const std::string& ten);
};

#endif
