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
    if (!chuoiHopLe(daiDo_) || daiDo_.find_first_of("|\r\n") != std::string::npos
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
    ThietBi::hienThi(os);
    os << " | Dải đo: " << daiDo_
       << " | Phí hiệu chuẩn: " << phiHieuChuan_ << " đồng";
}

void MayDo::ghiFile(std::ostream& os) const {
    // TV1 ghi các trường chung trước, sau đó TV3 nối hai trường của MayDo.
    ThietBi::ghiFile(os);
    std::ostringstream phi;
    phi.imbue(std::locale::classic());
    phi << std::setprecision(std::numeric_limits<double>::max_digits10)
        << phiHieuChuan_;
    os << '|' << daiDo_ << '|' << phi.str();
}
