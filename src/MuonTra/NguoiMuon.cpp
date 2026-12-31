#include "NguoiMuon.h"

#include <stdexcept>

NguoiMuon::NguoiMuon(const std::string& maSV, const std::string& hoTen, const std::string& lop)
    : maSV_(maSV), hoTen_(hoTen), lop_(lop), soDangMuon_(0) {
    if (!maSVHopLe(maSV)) {
        throw std::invalid_argument("Mã sinh viên phải có đúng 8 chữ số");
    }
    // Không tìm thấy ký tự nào khác khoảng trắng nghĩa là chuỗi trống.
    if (hoTen.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("Họ tên không được để trống");
    }
    if (lop.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("Lớp không được để trống");
    }
    // dấu ; ngăn cách các cột trong file nên không được nằm trong dữ liệu
    if (hoTen.find_first_of(";\r\n") != std::string::npos
        || lop.find_first_of(";\r\n") != std::string::npos) {
        throw std::invalid_argument("Họ tên và lớp không được chứa dấu ;");
    }
}

bool NguoiMuon::maSVHopLe(const std::string& maSV) {
    if (maSV.size() != 8) {
        return false;
    }
    for (char c : maSV) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

const std::string& NguoiMuon::getMaSV() const {
    return maSV_;
}

const std::string& NguoiMuon::getHoTen() const {
    return hoTen_;
}

int NguoiMuon::getSoDangMuon() const {
    return soDangMuon_;
}

bool NguoiMuon::coTheMuonThem() const {
    return soDangMuon_ < SO_THIET_BI_TOI_DA;
}

bool NguoiMuon::tangSoDangMuon() {
    if (!coTheMuonThem()) {
        return false;
    }
    soDangMuon_++;
    return true;
}

bool NguoiMuon::giamSoDangMuon() {
    if (soDangMuon_ == 0) {
        return false;
    }
    soDangMuon_--;
    return true;
}

void NguoiMuon::ghiFile(std::ostream& os) const {
    // không ghi số món đang mượn vì tính lại được từ các phiếu chưa trả
    os << "SV;" << maSV_ << ";" << hoTen_ << ";" << lop_ << "\n";
}

std::ostream& operator<<(std::ostream& os, const NguoiMuon& nm) {
    os << nm.maSV_ << " | " << nm.hoTen_ << " | " << nm.lop_
       << " | đang mượn " << nm.soDangMuon_ << "/" << NguoiMuon::SO_THIET_BI_TOI_DA;
    return os;
}
