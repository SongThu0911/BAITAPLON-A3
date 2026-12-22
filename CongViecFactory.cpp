#include "CongViecFactory.h"
#include "NhomCongViec.h"
#include "CongViecLapTrinh.h"
#include "CongViecKiemThu.h"

unique_ptr<CongViec> CongViecFactory::taoNhom(const string &ma, const string &ten) {
    return make_unique<NhomCongViec>(ma, ten);
}

unique_ptr<CongViec> CongViecFactory::taoLapTrinh(const string &ma, const string &ten, int ngay, const string &cn) {
    return make_unique<CongViecLapTrinh>(ma, ten, ngay, cn);
}

unique_ptr<CongViec> CongViecFactory::taoKiemThu(const string &ma, const string &ten, int ngay, const string &cn, const string &test, double cpMT) {
    return make_unique<CongViecKiemThu>(ma, ten, ngay, cn, test, cpMT);
}
