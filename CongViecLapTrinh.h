#ifndef CONGVIECLAPTRINH_H
#define CONGVIECLAPTRINH_H

#include "CongViecDon.h"

class CongViecLapTrinh : public CongViecDon {
protected:
    string congNghe;
public:
    CongViecLapTrinh(const string &ma, const string &ten, int ngay, const string &cn);
    string getLoai() const override;
};

#endif
