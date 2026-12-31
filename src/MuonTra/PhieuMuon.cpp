#include "PhieuMuon.h"

#include <cmath>
#include <stdexcept>

// Thứ tự khởi tạo giống thứ tự khai báo trong PhieuMuon.h.
// hanTra_ và ngayTra_ tạm lấy ngày mượn để luôn là ngày hợp lệ.
PhieuMuon::PhieuMuon(const std::string& maPhieu, NguoiMuon* nguoiMuon, ThietBi* thietBi,
                     const Ngay& ngayMuon, int soNgayMuon)
    : maPhieu_(maPhieu), nguoiMuon_(nguoiMuon), thietBi_(thietBi),
      ngayMuon_(ngayMuon), hanTra_(ngayMuon), ngayTra_(ngayMuon),
      mucHuHong_(0), tienCoc_(0), phiPhat_(0), daTra_(false) {
    if (maPhieu.empty()) {
        throw std::invalid_argument("Mã phiếu không được để trống");
    }
    // Phải kiểm tra nullptr trước khi dùng dấu -> ở dưới.
    if (nguoiMuon == nullptr || thietBi == nullptr) {
        throw std::invalid_argument("Phiếu phải có người mượn và thiết bị");
    }
    if (!thietBi->coTheMuon()) {
        throw std::invalid_argument("Thiết bị đang được mượn hoặc đang bảo trì");
    }
    // Hàm ảo: mỗi loại thiết bị tự trả lời số ngày tối đa và tiền cọc.
    if (soNgayMuon < 1 || soNgayMuon > thietBi->soNgayMuonToiDa()) {
        throw std::invalid_argument("Số ngày mượn không hợp lệ với loại thiết bị này");
    }
    hanTra_ = ngayMuon + soNgayMuon;
    tienCoc_ = thietBi->tinhTienCoc();
}

PhieuMuon::PhieuMuon(const std::string& maPhieu, NguoiMuon* nguoiMuon, ThietBi* thietBi,
                     const Ngay& ngayMuon, const Ngay& hanTra, bool daTra, const Ngay& ngayTra,
                     int mucHuHong, double tienCoc, double phiPhat)
    : maPhieu_(maPhieu), nguoiMuon_(nguoiMuon), thietBi_(thietBi),
      ngayMuon_(ngayMuon), hanTra_(hanTra), ngayTra_(ngayTra),
      mucHuHong_(mucHuHong), tienCoc_(tienCoc), phiPhat_(phiPhat), daTra_(daTra) {
    if (maPhieu.empty() || nguoiMuon == nullptr || thietBi == nullptr) {
        throw std::invalid_argument("Phiếu phải có mã, người mượn và thiết bị");
    }
    if (!(ngayMuon < hanTra) || ngayTra < ngayMuon) {
        throw std::invalid_argument("Ngày trong phiếu không hợp lệ");
    }
    if (mucHuHong < 0 || mucHuHong > 2 || tienCoc < 0 || phiPhat < 0) {
        throw std::invalid_argument("Mức hư hoặc số tiền trong phiếu không hợp lệ");
    }
}

bool PhieuMuon::ghiNhanTra(const Ngay& ngayTra, int mucHuHong) {
    // Kiểm tra hết rồi mới gán, để khi trả về false thì phiếu không bị sửa dở.
    if (daTra_) {
        return false;
    }
    if (ngayTra < ngayMuon_) {
        return false;
    }
    if (mucHuHong < 0 || mucHuHong > 2) {
        return false;
    }
    phiPhat_ = thietBi_->tinhPhiKhiTra(soNgayTre(ngayTra), mucHuHong);
    ngayTra_ = ngayTra;
    mucHuHong_ = mucHuHong;
    daTra_ = true;
    return true;
}

const std::string& PhieuMuon::getMaPhieu() const {
    return maPhieu_;
}

const NguoiMuon* PhieuMuon::getNguoiMuon() const {
    return nguoiMuon_;
}

const ThietBi* PhieuMuon::getThietBi() const {
    return thietBi_;
}

const Ngay& PhieuMuon::getNgayMuon() const {
    return ngayMuon_;
}

const Ngay& PhieuMuon::getHanTra() const {
    return hanTra_;
}

const Ngay& PhieuMuon::getNgayTra() const {
    return ngayTra_;
}

bool PhieuMuon::daTra() const {
    return daTra_;
}

double PhieuMuon::getTienCoc() const {
    return tienCoc_;
}

double PhieuMuon::getPhiPhat() const {
    return phiPhat_;
}

double PhieuMuon::tienHoanLai() const {
    if (!daTra_ || phiPhat_ >= tienCoc_) {
        return 0;
    }
    return tienCoc_ - phiPhat_;
}

double PhieuMuon::tienThuThem() const {
    if (!daTra_ || phiPhat_ <= tienCoc_) {
        return 0;
    }
    return phiPhat_ - tienCoc_;
}

int PhieuMuon::soNgayTre(const Ngay& homNay) const {
    // Đã trả thì số ngày trễ dừng ở ngày trả, không tăng theo hôm nay nữa.
    int soNgay = daTra_ ? ngayTra_ - hanTra_ : homNay - hanTra_;
    return soNgay > 0 ? soNgay : 0;
}

bool PhieuMuon::quaHan(const Ngay& homNay) const {
    return !daTra_ && soNgayTre(homNay) > 0;
}

void PhieuMuon::ghiFile(std::ostream& os) const {
    os << "PM;" << maPhieu_ << ";" << nguoiMuon_->getMaSV() << ";" << thietBi_->getMa()
       << ";" << ngayMuon_ << ";" << hanTra_ << ";" << (daTra_ ? 1 : 0) << ";" << ngayTra_
       << ";" << mucHuHong_ << ";" << tienCoc_ << ";" << phiPhat_ << "\n";
}

std::ostream& operator<<(std::ostream& os, const PhieuMuon& p) {
    // llround làm tròn thành số nguyên, vì cout in double lớn thành dạng 1.25e+06.
    os << p.maPhieu_ << " | " << p.nguoiMuon_->getMaSV() << " " << p.nguoiMuon_->getHoTen()
       << " | " << p.thietBi_->getMa() << " " << p.thietBi_->getTen()
       << " | mượn " << p.ngayMuon_ << ", hạn " << p.hanTra_
       << " | cọc " << std::llround(p.tienCoc_) << "đ";
    if (p.daTra_) {
        os << " | đã trả " << p.ngayTra_ << ", mức hư " << p.mucHuHong_
           << ", phí " << std::llround(p.phiPhat_) << "đ"
           << ", hoàn " << std::llround(p.tienHoanLai()) << "đ"
           << ", thu thêm " << std::llround(p.tienThuThem()) << "đ";
    } else {
        os << " | chưa trả";
    }
    return os;
}
