#include "CamBien.h"
#include <stdexcept>

CamBien::CamBien(const string& ma, const string& ten, double giaTri,
                 const string& kieuDo, int soLinhKien)
    : ThietBi(ma, ten, giaTri), kieuDo_(kieuDo), soLinhKien_(soLinhKien) {
    if (kieuDo_.empty() || kieuDo_.find_first_of(";\r\n") != string::npos || soLinhKien_ < 1) {
        throw invalid_argument("Kiểu đo không được để trống hay chứa dấu ; và số linh kiện phải lớn hơn 0");
    }
}

double CamBien::tinhTienCoc() const {
    double gia = getGiaTri();
    return (gia < 50000) ? gia : 50000;
}

double CamBien::tinhPhiKhiTra(int soNgayTre, int mucHuHong) const {
    double gia = getGiaTri();
    double phi = 0;
    if (soNgayTre > 0) phi += soNgayTre * 5000.0;
    if (mucHuHong == 1) phi += gia * 0.2;
    else if (mucHuHong >= 2) phi += gia;
    return phi;
}

void CamBien::hienThi(ostream& os) const {
    // đổi giá trị sang số nguyên để số lớn không bị in thành dạng 1.5e+06
    os << loai() << " | " << getMa() << " | " << getTen()
       << " | " << static_cast<long long>(getGiaTri()) << " đồng"
       << " | " << tenTinhTrang()
       << " | Kiểu đo: " << kieuDo_
       << " | Số linh kiện: " << soLinhKien_ << "\n";
}

void CamBien::ghiFile(ostream& os) const {
    os << "CB;" << getMa() << ";" << getTen() << ";" << getGiaTri() << ";"
       << getTinhTrang() << ";" << getSoLanMuon() << ";"
       << kieuDo_ << ";" << soLinhKien_ << "\n";
}