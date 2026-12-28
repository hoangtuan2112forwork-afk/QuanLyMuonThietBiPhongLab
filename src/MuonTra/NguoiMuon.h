#ifndef NGUOI_MUON_H
#define NGUOI_MUON_H

#include <iostream>
#include <string>

// Sinh viên mượn thiết bị. Mỗi người mượn cùng lúc tối đa SO_THIET_BI_TOI_DA món.
class NguoiMuon {
public:
    static const int SO_THIET_BI_TOI_DA = 3;

    // Ném std::invalid_argument nếu MSSV sai định dạng, họ tên hoặc lớp để trống.
    NguoiMuon(const std::string& maSV, const std::string& hoTen, const std::string& lop);

    // MSSV hợp lệ khi có đúng 8 chữ số.
    static bool maSVHopLe(const std::string& maSV);

    const std::string& getMaSV() const;
    const std::string& getHoTen() const;
    int getSoDangMuon() const;
    bool coTheMuonThem() const;

    friend std::ostream& operator<<(std::ostream& os, const NguoiMuon& nm);

    // Chỉ QuanLyMuonTra được thay đổi số món đang mượn.
    friend class QuanLyMuonTra;

private:
    std::string maSV_;
    std::string hoTen_;
    std::string lop_;
    int soDangMuon_;

    bool tangSoDangMuon();
    bool giamSoDangMuon();
};

#endif
