#ifndef NGUOI_MUON_H
#define NGUOI_MUON_H

#include <ostream>
#include <string>

// Một sinh viên có thể mượn thiết bị.
class NguoiMuon {
public:
    static const int SO_THIET_BI_TOI_DA = 3;   // chung cho mọi sinh viên

    // Ném std::invalid_argument nếu dữ liệu sai.
    NguoiMuon(const std::string& maSV, const std::string& hoTen, const std::string& lop);

    static bool maSVHopLe(const std::string& maSV);   // đúng 8 chữ số

    const std::string& getMaSV() const;
    const std::string& getHoTen() const;
    int getSoDangMuon() const;
    bool coTheMuonThem() const;
    void ghiFile(std::ostream& os) const;   // SV;mã;họ tên;lớp

    friend std::ostream& operator<<(std::ostream& os, const NguoiMuon& nm);

private:
    std::string maSV_;
    std::string hoTen_;
    std::string lop_;
    int soDangMuon_;   // luôn từ 0 đến SO_THIET_BI_TOI_DA

    // Private để menu không tự đổi được số món đang mượn.
    // Chỉ QuanLyMuonTra (lớp bạn) gọi khi lập phiếu hoặc nhận trả.
    bool tangSoDangMuon();
    bool giamSoDangMuon();
    friend class QuanLyMuonTra;
};

#endif
