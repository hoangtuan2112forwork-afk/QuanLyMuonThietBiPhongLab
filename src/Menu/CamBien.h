#ifndef CAMBIEN_H
#define CAMBIEN_H

#include "ThietBi.h"

class CamBien : public ThietBi {
private:
    string kieuDo_;
    int soLinhKien_;

public:
    CamBien(const string& ma, const string& ten, double giaTri,
            const string& kieuDo, int soLinhKien);

    string loai() const override { return "Cảm biến"; }
    double tinhTienCoc() const override;
    int soNgayMuonToiDa() const override { return 14; }
    double tinhPhiKhiTra(int soNgayTre, int mucHuHong) const override;
    bool canBaoTriSauKhiTra(int mucHuHong) const override { return mucHuHong >= 2; }
    ThietBi* nhanBan() const override { return new CamBien(*this); }

    void hienThi(ostream& os) const override;
    void ghiFile(ostream& os) const override;
};

#endif