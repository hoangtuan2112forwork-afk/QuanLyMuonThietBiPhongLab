#include "BoMach.h"

BoMach::BoMach(const std::string& ma, const std::string& ten, double giaTri,
               const std::string& viDieuKhien, int soChanIO)
    : ThietBi(ma, ten, giaTri), viDieuKhien_(viDieuKhien), soChanIO_(soChanIO) {
    // TODO: kiểm tra vi điều khiển không rỗng, số chân IO > 0
}

std::string BoMach::loai() const {
    // TODO
    return "";
}

double BoMach::tinhTienCoc() const {
    // TODO: 30% giá trị
    return 0;
}

int BoMach::soNgayMuonToiDa() const {
    // TODO: 7 ngày
    return 0;
}

double BoMach::tinhPhiKhiTra(int soNgayTre, int mucHuHong) const {
    // TODO: trễ 10.000đ/ngày; hư mức 1: +30% giá trị; hư mức 2: +100% giá trị
    return 0;
}

bool BoMach::canBaoTriSauKhiTra(int mucHuHong) const {
    // TODO: hư từ mức 1 trở lên
    return false;
}

ThietBi* BoMach::nhanBan() const {
    // TODO: tạo bản sao của chính đối tượng này
    return nullptr;
}

void BoMach::hienThi(std::ostream& os) const {
    // TODO
}

void BoMach::ghiFile(std::ostream& os) const {
    // TODO
}
