#ifndef QUANLYTHIETBI_H
#define QUANLYTHIETBI_H

#include <iostream>
#include <string>
#include <vector>

#include "../ThietBi/ThietBi.h"

class QuanLyThietBi {
private:
    std::vector<ThietBi*> ds_;

public:
    // QuanLyThietBi.cpp (TV2)
    QuanLyThietBi();
    ~QuanLyThietBi();
    QuanLyThietBi(const QuanLyThietBi& u);
    QuanLyThietBi& operator=(const QuanLyThietBi& u);

    bool themThietBi(ThietBi* tb);
    ThietBi* timTheoMa(const std::string& ma) const;
    bool xoaThietBi(const std::string& ma);
    bool guiBaoTri(const std::string& ma);
    bool hoanTatBaoTri(const std::string& ma);

    int soLuong() const;
    const ThietBi* layTheoViTri(int i) const;
    void hienThiTatCa(std::ostream& os) const;

    // QuanLyThietBi_TimKiem.cpp (TV2)
    std::vector<const ThietBi*> tim(const std::string& tuKhoa) const;
    std::vector<const ThietBi*> tim(TinhTrang tt) const;
    std::vector<const ThietBi*> tim(double tu, double den) const;

    // QuanLyThietBi_SapXep.cpp (TV5)
    void sapXepTheoGiaTri(bool tangDan = true);
    void sapXepTheoSoLanMuon();

    // QuanLyThietBi_File.cpp (TV1)
    bool ghiFile(const std::string& duongDan) const;
    int docFile(const std::string& duongDan, int& soDongLoi);
};

#endif
