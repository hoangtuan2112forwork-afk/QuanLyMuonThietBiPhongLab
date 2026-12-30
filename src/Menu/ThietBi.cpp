#include "ThietBi.h"
#include <stdexcept>

int ThietBi::soDoiTuong = 0;

ThietBi::ThietBi(const string& ma, const string& ten, double giaTri)
    : ma(ma), ten(ten), giaTri(giaTri), tinhTrang(SanSang), soLanMuon(0) {
    if (ma.empty() || ten.empty() || giaTri <= 0) {
        throw invalid_argument("Thong tin ThietBi khong hop le");
    }
    soDoiTuong++;
}

ThietBi::ThietBi(const ThietBi& u)
    : ma(u.ma), ten(u.ten), giaTri(u.giaTri),
      tinhTrang(u.tinhTrang), soLanMuon(u.soLanMuon) {
    soDoiTuong++;
}

bool ThietBi::guiBaoTri() {
    if (tinhTrang == DangMuon) return false;
    tinhTrang = BaoTri;
    return true;
}

bool ThietBi::hoanTatBaoTri() {
    if (tinhTrang != BaoTri) return false;
    tinhTrang = SanSang;
    return true;
}

bool ThietBi::danhDauDaMuon() {
    if (tinhTrang != SanSang) return false;
    tinhTrang = DangMuon;
    soLanMuon++;
    return true;
}

bool ThietBi::danhDauDaTra(bool canBaoTri) {
    if (tinhTrang != DangMuon) return false;
    tinhTrang = canBaoTri ? BaoTri : SanSang;
    return true;
}

ostream& operator<<(ostream& os, const ThietBi& tb) {
    tb.hienThi(os);
    return os;
}

bool operator<(const ThietBi& a, const ThietBi& b) {
    return a.giaTri < b.giaTri;
}