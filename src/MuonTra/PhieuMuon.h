#ifndef PHIEU_MUON_H
#define PHIEU_MUON_H

#include <ostream>
#include <string>

#include "../ThongKe/Ngay.h"
#include "NguoiMuon.h"
#include "../ThietBi/ThietBi.h"

// Một lần mượn: một người mượn một thiết bị.
class PhieuMuon {
public:
    // Ném std::invalid_argument nếu dữ liệu sai.
    // Phải tạo phiếu TRƯỚC khi đổi thiết bị sang "đang mượn".
    PhieuMuon(const std::string& maPhieu, NguoiMuon* nguoiMuon, ThietBi* thietBi,
              const Ngay& ngayMuon, int soNgayMuon);

    // mucHuHong: 0 = không hư, 1 = hư nhẹ, 2 = hư nặng.
    // Trả về false và giữ nguyên phiếu nếu dữ liệu sai hoặc phiếu đã trả rồi.
    bool ghiNhanTra(const Ngay& ngayTra, int mucHuHong);

    const std::string& getMaPhieu() const;
    const NguoiMuon* getNguoiMuon() const;
    const ThietBi* getThietBi() const;
    const Ngay& getNgayMuon() const;
    const Ngay& getHanTra() const;
    const Ngay& getNgayTra() const;   // chỉ có ý nghĩa khi daTra() là true
    bool daTra() const;
    double getTienCoc() const;
    double getPhiPhat() const;

    double tienHoanLai() const;   // phần cọc trả lại sinh viên
    double tienThuThem() const;   // phần phí vượt quá tiền cọc
    int soNgayTre(const Ngay& homNay) const;
    bool quaHan(const Ngay& homNay) const;

    // PM;mã phiếu;mã SV;mã TB;ngày mượn;hạn trả;đã trả;ngày trả;mức hư;tiền cọc;phí phạt
    void ghiFile(std::ostream& os) const;

    friend std::ostream& operator<<(std::ostream& os, const PhieuMuon& p);

private:
    // Dựng lại phiếu cũ đọc từ file, chỉ QuanLyMuonTra dùng.
    // Giữ nguyên tiền cọc và phí đã ghi, không tính lại.
    PhieuMuon(const std::string& maPhieu, NguoiMuon* nguoiMuon, ThietBi* thietBi,
              const Ngay& ngayMuon, const Ngay& hanTra, bool daTra, const Ngay& ngayTra,
              int mucHuHong, double tienCoc, double phiPhat);
    friend class QuanLyMuonTra;

    std::string maPhieu_;
    // Hai con trỏ này chỉ trỏ tới, phiếu không new nên không delete.
    NguoiMuon* nguoiMuon_;
    ThietBi* thietBi_;
    Ngay ngayMuon_;
    Ngay hanTra_;
    Ngay ngayTra_;
    int mucHuHong_;
    double tienCoc_;
    double phiPhat_;
    bool daTra_;
};

#endif
