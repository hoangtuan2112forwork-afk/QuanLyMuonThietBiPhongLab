#ifndef THIETBI_H
#define THIETBI_H

// FILE TẠM: lớp ThietBi do TV1 viết. Khi có bản của TV1 thì thay cả file này.
// Ở đây chỉ có phần khai báo tối thiểu để BoMach và QuanLyThietBi biên dịch được.

#include <iostream>
#include <string>

enum class TinhTrang { SanSang, DangMuon, BaoTri };

class ThietBi {
protected:
    ThietBi(const std::string& ma, const std::string& ten, double giaTri) {}

public:
    virtual ~ThietBi() {}

    virtual std::string loai() const = 0;
    virtual double tinhTienCoc() const = 0;
    virtual int soNgayMuonToiDa() const = 0;
    virtual double tinhPhiKhiTra(int soNgayTre, int mucHuHong) const = 0;
    virtual bool canBaoTriSauKhiTra(int mucHuHong) const = 0;
    virtual ThietBi* nhanBan() const = 0;

    virtual void hienThi(std::ostream& os) const {}
    virtual void ghiFile(std::ostream& os) const {}
};

#endif
