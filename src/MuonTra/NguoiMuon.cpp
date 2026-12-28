#include "MuonTra/NguoiMuon.h"

#include <stdexcept>

namespace {
bool chuoiTrong(const std::string& s) {
    return s.find_first_not_of(" \t\r\n") == std::string::npos;
}
}

NguoiMuon::NguoiMuon(const std::string& maSV, const std::string& hoTen, const std::string& lop)
    : maSV_(maSV), hoTen_(hoTen), lop_(lop), soDangMuon_(0) {
    if (!maSVHopLe(maSV)) {
        throw std::invalid_argument("MSSV phai co dung 8 chu so");
    }
    if (chuoiTrong(hoTen)) {
        throw std::invalid_argument("Ho ten khong duoc de trong");
    }
    if (chuoiTrong(lop)) {
        throw std::invalid_argument("Lop khong duoc de trong");
    }
}

bool NguoiMuon::maSVHopLe(const std::string& maSV) {
    return maSV.size() == 8 && maSV.find_first_not_of("0123456789") == std::string::npos;
}

const std::string& NguoiMuon::getMaSV() const { return maSV_; }
const std::string& NguoiMuon::getHoTen() const { return hoTen_; }
int NguoiMuon::getSoDangMuon() const { return soDangMuon_; }

bool NguoiMuon::coTheMuonThem() const {
    return soDangMuon_ < SO_THIET_BI_TOI_DA;
}

bool NguoiMuon::tangSoDangMuon() {
    if (!coTheMuonThem()) {
        return false;
    }
    ++soDangMuon_;
    return true;
}

bool NguoiMuon::giamSoDangMuon() {
    if (soDangMuon_ == 0) {
        return false;
    }
    --soDangMuon_;
    return true;
}

std::ostream& operator<<(std::ostream& os, const NguoiMuon& nm) {
    return os << nm.maSV_ << " | " << nm.hoTen_ << " | " << nm.lop_
              << " | dang muon " << nm.soDangMuon_ << "/" << NguoiMuon::SO_THIET_BI_TOI_DA;
}
