#ifndef MAY_DO_H
#define MAY_DO_H

#include "../ThietBi/ThietBi.h"

#include <iosfwd>
#include <string>

class MayDo : public ThietBi {
public:
    MayDo(const std::string& ma, const std::string& ten, double giaTri,
          const std::string& daiDo, double phiHieuChuan);

    std::string loai() const override;
    double tinhTienCoc() const override;
    int soNgayMuonToiDa() const override;
    double tinhPhiKhiTra(int soNgayTre, int mucHuHong) const override;
    bool canBaoTriSauKhiTra(int mucHuHong) const override;
    ThietBi* nhanBan() const override;
    void hienThi(std::ostream& os) const override;
    void ghiFile(std::ostream& os) const override;

private:
    std::string daiDo_;
    double phiHieuChuan_;
};

#endif
