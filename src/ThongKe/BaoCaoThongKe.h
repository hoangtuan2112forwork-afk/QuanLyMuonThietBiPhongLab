#ifndef BAO_CAO_THONG_KE_H
#define BAO_CAO_THONG_KE_H

#include "../ThietBi/ThietBi.h"

#include <iosfwd>
#include <map>
#include <string>

class QuanLyThietBi;
class QuanLyMuonTra;

class BaoCaoThongKe {
public:
    BaoCaoThongKe(const QuanLyThietBi& qlThietBi,
                  const QuanLyMuonTra& qlMuonTra);

    std::map<std::string, int> demTheoLoai() const;
    int demTheoTinhTrang(TinhTrang tt) const;
    double tongTienCocDangGiu() const;
    double tongPhiDaThu() const;
    const ThietBi* thietBiMuonNhieuNhat() const;
    void inBaoCao(std::ostream& os) const;

private:
    const QuanLyThietBi& qlThietBi_;
    const QuanLyMuonTra& qlMuonTra_;
};

#endif
