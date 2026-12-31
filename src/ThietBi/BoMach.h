#ifndef BOMACH_H
#define BOMACH_H

#include <iostream>
#include <string>

#include "ThietBi.h"

class BoMach : public ThietBi {
private:
    std::string viDieuKhien_;
    int soChanIO_;

public:
    BoMach(const std::string& ma, const std::string& ten, double giaTri,
           const std::string& viDieuKhien, int soChanIO);

    std::string loai() const override;
    double tinhTienCoc() const override;
    int soNgayMuonToiDa() const override;
    double tinhPhiKhiTra(int soNgayTre, int mucHuHong) const override;
    bool canBaoTriSauKhiTra(int mucHuHong) const override;
    ThietBi* nhanBan() const override;

    void hienThi(std::ostream& os) const override;
    void ghiFile(std::ostream& os) const override;
};

#endif
