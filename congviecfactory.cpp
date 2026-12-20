#include "CongViecFactory.h"
#include "CongViecLapTrinh.h"
#include "CongViecKiemThu.h"
#include "NhomCongViec.h"

CongViec* CongViecFactory::taoCongViec(
    LoaiCongViec loai,
    const std::string& ma,
    const std::string& ten,
    double soNgayDuKien,
    NhanSu* nguoiPhuTrach,
    double phanTramHoanThanh
) {
    switch (loai) {
        case LoaiCongViec::LAP_TRINH:
            return new CongViecLapTrinh(ma, ten, soNgayDuKien, nguoiPhuTrach, phanTramHoanThanh);
        case LoaiCongViec::KIEM_THU:
            return new CongViecKiemThu(ma, ten, soNgayDuKien, nguoiPhuTrach, phanTramHoanThanh);
        case LoaiCongViec::NHOM:
            return new NhomCongViec(ma, ten);
        default:
            return nullptr;
    }
}

CongViec* CongViecFactory::taoNhomCongViec(const std::string& ma, const std::string& ten) {
    return new NhomCongViec(ma, ten);
}
