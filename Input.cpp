#include "Input.h"
#include <iostream>
#include <sstream>
using namespace std;

string xoaKhoangTrang(string s) {
    while (!s.empty() && (s[0] == ' ' || s[0] == '\t' || s[0] == '\r'))
        s.erase(0, 1);
    while (!s.empty() && (s[s.size() - 1] == ' ' || s[s.size() - 1] == '\t' || s[s.size() - 1] == '\r'))
        s.erase(s.size() - 1, 1);
    return s;
}

string nhapChuoi(const string &thongBao) {
    string s;
    while (true) {
        cout << thongBao;
        if (!getline(cin, s)) return "";
        s = xoaKhoangTrang(s);
        if (s != "") return s;
        cout << "  Khong duoc de trong, vui long nhap lai!\n";
    }
}

int nhapSoNguyen(const string &thongBao, int minVal, int maxVal) {
    string s;
    while (true) {
        cout << thongBao;
        if (!getline(cin, s)) return minVal - 1;
        s = xoaKhoangTrang(s);
        if (s == "") {
            cout << "  Khong duoc de trong, vui long nhap so!\n";
            continue;
        }
        stringstream ss(s);
        int x;
        char du;
        if ((ss >> x) && !(ss >> du)) {
            if (x >= minVal && x <= maxVal) return x;
            cout << "  Nhap so tu " << minVal << " den " << maxVal << " thoi!\n";
        } else {
            cout << "  Sai dinh dang, phai nhap so nguyen!\n";
        }
    }
}

double nhapSoThuc(const string &thongBao, double minVal, double maxVal) {
    string s;
    while (true) {
        cout << thongBao;
        if (!getline(cin, s)) return minVal - 1;
        s = xoaKhoangTrang(s);
        if (s == "") {
            cout << "  Khong duoc de trong, vui long nhap so!\n";
            continue;
        }
        stringstream ss(s);
        double x;
        char du;
        if ((ss >> x) && !(ss >> du)) {
            if (x >= minVal && x <= maxVal) return x;
            cout << "  Nhap so tu " << minVal << " den " << maxVal << " thoi!\n";
        } else {
            cout << "  Sai dinh dang, phai nhap so!\n";
        }
    }
}
