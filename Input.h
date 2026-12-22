#ifndef INPUT_H
#define INPUT_H

#include <string>
using namespace std;

string xoaKhoangTrang(string s);
string nhapChuoi(const string &thongBao);
int nhapSoNguyen(const string &thongBao, int minVal, int maxVal);
double nhapSoThuc(const string &thongBao, double minVal, double maxVal);

#endif
