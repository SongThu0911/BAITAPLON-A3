#ifndef CONGVIECFACTORY_H
#define CONGVIECFACTORY_H

#include "CongViec.h"
#include <memory>
#include <string>
using namespace std;

class CongViecFactory {
public:
    static unique_ptr<CongViec> taoNhom(const string &ma, const string &ten);
    static unique_ptr<CongViec> taoLapTrinh(const string &ma, const string &ten, int ngay, const string &cn);
    static unique_ptr<CongViec> taoKiemThu(const string &ma, const string &ten, int ngay, const string &cn, const string &test, double cpMT);
};

#endif
