#include "congviecfactory.h"
#include "congvieclaptrinh.h"
#include "congvieckiemthu.h"
#include "nhomcongviec.h"

CongViec* congviecfactory::taoCongViec(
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

CongViec* congviecfactory::taoNhomCongViec(const std::string& ma, const std::string& ten) {
    return new NhomCongViec(ma, ten);
}
