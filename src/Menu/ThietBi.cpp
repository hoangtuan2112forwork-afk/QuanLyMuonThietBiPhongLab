#include "ThietBi.h"
#include <stdexcept>

int ThietBi::soDoiTuong = 0;

ThietBi::ThietBi(const string& ma, const string& ten, double giaTri)
    : ma(ma), ten(ten), giaTri(giaTri), tinhTrang(SanSang), soLanMuon(0) {
    if (ma.empty() || ten.empty() || giaTri <= 0) {
        throw invalid_argument("Mã, tên không được để trống và giá trị phải lớn hơn 0");
    }
    // dấu ; ngăn cách các cột trong file nên không được nằm trong dữ liệu
    if (ma.find_first_of(";\r\n") != string::npos || ten.find_first_of(";\r\n") != string::npos) {
        throw invalid_argument("Mã và tên không được chứa dấu ;");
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

bool ThietBi::khoiPhuc(int tinhTrangCu, int soLanMuonCu) {
    if (tinhTrangCu < SanSang || tinhTrangCu > BaoTri || soLanMuonCu < 0) return false;
    // món đang mượn tạm đưa về bảo trì, khi đọc được phiếu chưa trả của nó
    // thì khoiPhucPhieu() đổi lại thành đang mượn
    tinhTrang = (tinhTrangCu == DangMuon) ? BaoTri : static_cast<TinhTrang>(tinhTrangCu);
    soLanMuon = soLanMuonCu;
    return true;
}

bool ThietBi::khoiPhucPhieu(int soPhieuCu, bool chuaTra) {
    if (chuaTra) {
        // một thiết bị không thể có hai phiếu chưa trả
        if (tinhTrang == DangMuon) return false;
        tinhTrang = DangMuon;
    }
    // số lần mượn phải lớn hơn 0 để kho không xóa thiết bị mà phiếu đang trỏ tới
    if (soLanMuon < soPhieuCu) soLanMuon = soPhieuCu;
    return true;
}

string ThietBi::tenTinhTrang() const {
    if (tinhTrang == SanSang) return "Sẵn sàng";
    if (tinhTrang == DangMuon) return "Đang mượn";
    return "Bảo trì";
}

ostream& operator<<(ostream& os, const ThietBi& tb) {
    tb.hienThi(os);
    return os;
}

bool operator<(const ThietBi& a, const ThietBi& b) {
    return a.giaTri < b.giaTri;
}