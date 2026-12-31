#ifndef QUANLYMUONTRA_H
#define QUANLYMUONTRA_H

#include <string>
#include <vector>

#include "../MuonTra/NguoiMuon.h"
#include "../MuonTra/PhieuMuon.h"
#include "../ThongKe/Ngay.h"
#include "QuanLyThietBi.h"

// Quản lý người mượn và phiếu mượn.
// Đây là lớp duy nhất được đổi tình trạng mượn của thiết bị và số món đang mượn.
class QuanLyMuonTra {
private:
    QuanLyThietBi& kho_;              // chỉ dùng chung, kho phải tồn tại lâu hơn lớp này
    std::vector<NguoiMuon*> dsNguoi_; // sở hữu, phải delete; phiếu trỏ tới các đối tượng này
    std::vector<PhieuMuon> dsPhieu_;

    NguoiMuon* timNguoi(const std::string& maSV) const;
    bool themPhieuCu(const std::vector<std::string>& cot);

public:
    // QuanLyMuonTra.cpp
    explicit QuanLyMuonTra(QuanLyThietBi& kho);
    ~QuanLyMuonTra();

    // Cấm sao chép: phiếu của bản sao sẽ trỏ nhầm sang người mượn của bản gốc.
    QuanLyMuonTra(const QuanLyMuonTra&) = delete;
    QuanLyMuonTra& operator=(const QuanLyMuonTra&) = delete;

    // Trả về false nếu mã sinh viên đã có, ném std::invalid_argument nếu dữ liệu sai.
    bool themNguoiMuon(const std::string& maSV, const std::string& hoTen, const std::string& lop);
    const NguoiMuon* timNguoiMuon(const std::string& maSV) const;
    int soNguoiMuon() const;
    const NguoiMuon* layNguoiMuon(int i) const;

    // Lập phiếu và trả về mã phiếu mới (P1, P2, ...).
    // Ném std::invalid_argument kèm lý do nếu không mượn được, khi đó không có gì thay đổi.
    std::string lapPhieu(const std::string& maSV, const std::string& maTB,
                         const Ngay& ngayMuon, int soNgayMuon);

    // mucHuHong: 0 = không hư, 1 = hư nhẹ, 2 = hư nặng.
    // Trả về false nếu không có phiếu, phiếu đã trả hoặc dữ liệu sai.
    bool nhanTra(const std::string& maPhieu, const Ngay& ngayTra, int mucHuHong);

    int soPhieu() const;
    const PhieuMuon* layPhieu(int i) const;
    const PhieuMuon* timPhieu(const std::string& maPhieu) const;

    // QuanLyMuonTra_LichSu.cpp (TV4)
    std::vector<const PhieuMuon*> lichSuTheoSV(const std::string& maSV) const;
    std::vector<const PhieuMuon*> lichSuTheoThietBi(const std::string& maTB) const;
    std::vector<const PhieuMuon*> danhSachQuaHan(const Ngay& homNay) const;

    // QuanLyMuonTra_File.cpp
    // Phải đọc kho trước, vì phiếu cần tìm được thiết bị trong kho.
    bool ghiFile(const std::string& duongDan) const;
    bool docFile(const std::string& duongDan, int& soDongLoi);
};

#endif
