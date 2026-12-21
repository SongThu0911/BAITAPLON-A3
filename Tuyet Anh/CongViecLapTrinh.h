#ifndef CONGVIECLAPTRINH_H
#define CONGVIECLAPTRINH_H

#include "CongViecDon.h"

class CongViecLapTrinh : public CongViecDon {
protected:
    string congNghe;
public:
    CongViecLapTrinh(string ma, string ten, int ngay, string cn);
    string getLoai();
};

#endif
