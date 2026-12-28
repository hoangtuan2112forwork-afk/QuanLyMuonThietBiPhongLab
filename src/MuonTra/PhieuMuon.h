#ifndef PHIEU_MUON_H
#define PHIEU_MUON_H

#include <iostream>
#include <string>

#include "MuonTra/Ngay.h"

class NguoiMuon;
class ThietBi;

// Phiếu ghi ai mượn món gì, từ ngày nào, hạn trả ngày nào.
// Phiếu chỉ trỏ tới người mượn và thiết bị, không sở hữu nên không delete.
class PhieuMuon {
public:
    // Phải tạo phiếu TRƯỚC khi đổi thiết bị sang "đang mượn".
    // Ném std::invalid_argument nếu dữ liệu sai, thiết bị không sẵn sàng
    // hoặc số ngày mượn vượt mức cho phép của loại thiết bị.
    PhieuMuon(const std::string& maPhieu, NguoiMuon* nguoiMuon, ThietBi* thietBi,
              const Ngay& ngayMuon, int soNgayMuon);

    // mucHuHong: 0 = không hư, 1 = hư nhẹ, 2 = hư nặng.
    // Trả về false nếu phiếu đã trả, ngày trả trước ngày mượn hoặc mức hư sai.
    bool ghiNhanTra(const Ngay& ngayTra, int mucHuHong);

    const std::string& getMaPhieu() const;
    const NguoiMuon* getNguoiMuon() const;
    const ThietBi* getThietBi() const;
    const Ngay& getNgayMuon() const;
    const Ngay& getHanTra() const;
    const Ngay& getNgayTra() const;  // chỉ có nghĩa khi daTra() là true
    bool daTra() const;
    double getTienCoc() const;
    double getPhiPhat() const;

    // Cả hai đều bằng 0 khi phiếu chưa trả.
    double tienHoanLai() const;
    double tienThuThem() const;

    // Phiếu đã trả thì tính theo ngày trả, bỏ qua homNay.
    int soNgayTre(const Ngay& homNay) const;
    bool quaHan(const Ngay& homNay) const;

    friend std::ostream& operator<<(std::ostream& os, const PhieuMuon& p);

private:
    std::string maPhieu_;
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
