// Phần lịch sử và quá hạn của QuanLyMuonTra (khai báo trong QuanLyMuonTra.h).
// Con trỏ trả về trỏ vào dsPhieu_, chỉ dùng ngay, không giữ lại sau khi lập phiếu mới.
#include "QuanLyMuonTra.h"

#include "../MuonTra/NguoiMuon.h"
#include "../MuonTra/PhieuMuon.h"
#include "../ThietBi/ThietBi.h"

std::vector<const PhieuMuon*> QuanLyMuonTra::lichSuTheoSV(const std::string& maSV) const {
    std::vector<const PhieuMuon*> ketQua;
    for (const PhieuMuon& p : dsPhieu_) {
        if (p.getNguoiMuon()->getMaSV() == maSV) {
            ketQua.push_back(&p);
        }
    }
    return ketQua;
}

std::vector<const PhieuMuon*> QuanLyMuonTra::lichSuTheoThietBi(const std::string& maTB) const {
    std::vector<const PhieuMuon*> ketQua;
    for (const PhieuMuon& p : dsPhieu_) {
        if (p.getThietBi()->getMa() == maTB) {
            ketQua.push_back(&p);
        }
    }
    return ketQua;
}

std::vector<const PhieuMuon*> QuanLyMuonTra::danhSachQuaHan(const Ngay& homNay) const {
    std::vector<const PhieuMuon*> ketQua;
    for (const PhieuMuon& p : dsPhieu_) {
        if (p.quaHan(homNay)) {
            ketQua.push_back(&p);
        }
    }
    return ketQua;
}
