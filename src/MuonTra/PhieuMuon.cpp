#include "MuonTra/PhieuMuon.h"

#include <algorithm>
#include <iomanip>
#include <stdexcept>

#include "MuonTra/NguoiMuon.h"
#include "ThietBi/ThietBi.h"

PhieuMuon::PhieuMuon(const std::string& maPhieu, NguoiMuon* nguoiMuon, ThietBi* thietBi,
                     const Ngay& ngayMuon, int soNgayMuon)
    : maPhieu_(maPhieu), nguoiMuon_(nguoiMuon), thietBi_(thietBi),
      ngayMuon_(ngayMuon), hanTra_(ngayMuon), ngayTra_(ngayMuon),
      mucHuHong_(0), tienCoc_(0), phiPhat_(0), daTra_(false) {
    if (maPhieu.empty()) {
        throw std::invalid_argument("Ma phieu khong duoc de trong");
    }
    if (nguoiMuon == nullptr || thietBi == nullptr) {
        throw std::invalid_argument("Phieu phai co nguoi muon va thiet bi");
    }
    if (!thietBi->coTheMuon()) {
        throw std::invalid_argument("Thiet bi dang duoc muon hoac dang bao tri");
    }
    if (soNgayMuon < 1 || soNgayMuon > thietBi->soNgayMuonToiDa()) {
        throw std::invalid_argument("So ngay muon phai tu 1 den " +
                                    std::to_string(thietBi->soNgayMuonToiDa()));
    }
    hanTra_ = ngayMuon + soNgayMuon;
    tienCoc_ = thietBi->tinhTienCoc();
}

bool PhieuMuon::ghiNhanTra(const Ngay& ngayTra, int mucHuHong) {
    if (daTra_ || ngayTra < ngayMuon_ || mucHuHong < 0 || mucHuHong > 2) {
        return false;
    }
    phiPhat_ = thietBi_->tinhPhiKhiTra(soNgayTre(ngayTra), mucHuHong);
    ngayTra_ = ngayTra;
    mucHuHong_ = mucHuHong;
    daTra_ = true;
    return true;
}

const std::string& PhieuMuon::getMaPhieu() const { return maPhieu_; }
const NguoiMuon* PhieuMuon::getNguoiMuon() const { return nguoiMuon_; }
const ThietBi* PhieuMuon::getThietBi() const { return thietBi_; }
const Ngay& PhieuMuon::getNgayMuon() const { return ngayMuon_; }
const Ngay& PhieuMuon::getHanTra() const { return hanTra_; }
const Ngay& PhieuMuon::getNgayTra() const { return ngayTra_; }
bool PhieuMuon::daTra() const { return daTra_; }
double PhieuMuon::getTienCoc() const { return tienCoc_; }
double PhieuMuon::getPhiPhat() const { return phiPhat_; }

double PhieuMuon::tienHoanLai() const {
    return daTra_ ? std::max(0.0, tienCoc_ - phiPhat_) : 0.0;
}

double PhieuMuon::tienThuThem() const {
    return daTra_ ? std::max(0.0, phiPhat_ - tienCoc_) : 0.0;
}

int PhieuMuon::soNgayTre(const Ngay& homNay) const {
    const Ngay& moc = daTra_ ? ngayTra_ : homNay;
    return hanTra_ < moc ? moc - hanTra_ : 0;
}

bool PhieuMuon::quaHan(const Ngay& homNay) const {
    return !daTra_ && hanTra_ < homNay;
}

std::ostream& operator<<(std::ostream& os, const PhieuMuon& p) {
    // Lưu định dạng cũ để không ảnh hưởng những chỗ in số khác.
    const std::ios::fmtflags coCu = os.flags();
    const std::streamsize doChinhXacCu = os.precision();

    os << std::fixed << std::setprecision(0)
       << p.maPhieu_ << " | " << p.nguoiMuon_->getMaSV() << " - " << p.nguoiMuon_->getHoTen()
       << " | " << p.thietBi_->getMa() << " - " << p.thietBi_->getTen()
       << " | muon " << p.ngayMuon_ << " | han " << p.hanTra_
       << " | coc " << p.tienCoc_;
    if (p.daTra_) {
        os << " | da tra " << p.ngayTra_ << " | muc hu " << p.mucHuHong_
           << " | phi " << p.phiPhat_ << " | hoan lai " << p.tienHoanLai()
           << " | thu them " << p.tienThuThem();
    } else {
        os << " | chua tra";
    }

    os.flags(coCu);
    os.precision(doChinhXacCu);
    return os;
}
