#include "MayDo.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <locale>
#include <ostream>
#include <sstream>
#include <stdexcept>

MayDo::MayDo(const std::string& ma, const std::string& ten, double giaTri,
             const std::string& daiDo, double phiHieuChuan)
    : ThietBi(ma, ten, giaTri), daiDo_(daiDo), phiHieuChuan_(phiHieuChuan) {
    // dấu ; dùng để ngăn cách các cột trong file nên không được nằm trong dữ liệu
    if (daiDo_.find_first_of(";\r\n") != std::string::npos
        || daiDo_.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("Dải đo không hợp lệ.");
    }
    if (!std::isfinite(phiHieuChuan_) || phiHieuChuan_ < 0) {
        throw std::invalid_argument("Phí hiệu chuẩn phải hữu hạn và không âm.");
    }
}

std::string MayDo::loai() const {
    return "Máy đo";
}

double MayDo::tinhTienCoc() const {
    return getGiaTri() * 0.5;
}

int MayDo::soNgayMuonToiDa() const {
    return 3;
}

double MayDo::tinhPhiKhiTra(int soNgayTre, int mucHuHong) const {
    if (mucHuHong < 0 || mucHuHong > 2) {
        throw std::invalid_argument("Mức hư hỏng phải là 0, 1 hoặc 2.");
    }

    double phi = std::max(0, soNgayTre) * 20000.0;
    if (mucHuHong == 1) {
        phi += phiHieuChuan_;
    } else if (mucHuHong == 2) {
        phi += getGiaTri();
    }
    return phi;
}

bool MayDo::canBaoTriSauKhiTra(int mucHuHong) const {
    if (mucHuHong < 0 || mucHuHong > 2) {
        throw std::invalid_argument("Mức hư hỏng phải là 0, 1 hoặc 2.");
    }
    // TV5 tăng số lần mượn khi lập phiếu, trước lúc nhận trả.
    const int soLanMuon = getSoLanMuon();
    return mucHuHong > 0 || (soLanMuon > 0 && soLanMuon % 5 == 0);
}

ThietBi* MayDo::nhanBan() const {
    return new MayDo(*this);
}

void MayDo::hienThi(std::ostream& os) const {
    // đổi tiền sang số nguyên để số lớn không bị in thành dạng 1.5e+06
    os << loai() << " | " << getMa() << " | " << getTen()
       << " | " << static_cast<long long>(getGiaTri()) << " đồng"
       << " | " << tenTinhTrang()
       << " | Dải đo: " << daiDo_
       << " | Phí hiệu chuẩn: " << static_cast<long long>(phiHieuChuan_) << " đồng\n";
}

void MayDo::ghiFile(std::ostream& os) const {
    // Thứ tự cột giống CamBien và BoMach:
    // MD;mã;tên;giá trị;tình trạng;số lần mượn;dải đo;phí hiệu chuẩn
    std::ostringstream dong;
    dong.imbue(std::locale::classic());
    dong << std::setprecision(std::numeric_limits<double>::max_digits10)
         << "MD;" << getMa() << ';' << getTen() << ';' << getGiaTri() << ';'
         << static_cast<int>(getTinhTrang()) << ';' << getSoLanMuon() << ';'
         << daiDo_ << ';' << phiHieuChuan_ << '\n';
    os << dong.str();
}
