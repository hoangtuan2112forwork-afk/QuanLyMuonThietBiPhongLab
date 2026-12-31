#ifndef THIETBI_H
#define THIETBI_H

#include <iostream>
#include <string>
using namespace std;

class QuanLyMuonTra;
class QuanLyThietBi;

class ThietBi {
public:
    enum TinhTrang {
        SanSang,
        DangMuon,
        BaoTri
    };

private:
    const string ma;
    string ten;
    double giaTri;
    TinhTrang tinhTrang;
    int soLanMuon;
    static int soDoiTuong;

    bool danhDauDaMuon();
    bool danhDauDaTra(bool canBaoTri);
    // đặt lại tình trạng và số lần mượn đọc từ file, chỉ QuanLyThietBi gọi
    bool khoiPhuc(int tinhTrangCu, int soLanMuonCu);
    // báo thiết bị có phiếu cũ đọc từ file, chỉ QuanLyMuonTra gọi
    bool khoiPhucPhieu(int soPhieuCu, bool chuaTra);

protected:
    ThietBi(const string& ma, const string& ten, double giaTri);
    ThietBi(const ThietBi& u);
    string tenTinhTrang() const;  // tình trạng bằng chữ, để các lớp con in ra

public:
    virtual ~ThietBi() {}

    const string& getMa() const { return ma; }
    const string& getTen() const { return ten; }
    double getGiaTri() const { return giaTri; }
    TinhTrang getTinhTrang() const { return tinhTrang; }
    int getSoLanMuon() const { return soLanMuon; }
    static int demDoiTuong() { return soDoiTuong; }

    bool coTheMuon() const { return tinhTrang == SanSang; }
    bool guiBaoTri();
    bool hoanTatBaoTri();

    virtual string loai() const = 0;
    virtual double tinhTienCoc() const = 0;
    virtual int soNgayMuonToiDa() const = 0;
    virtual double tinhPhiKhiTra(int soNgayTre, int mucHuHong) const = 0;
    virtual bool canBaoTriSauKhiTra(int mucHuHong) const = 0;
    virtual ThietBi* nhanBan() const = 0;

    virtual void hienThi(ostream& os) const = 0;
    virtual void ghiFile(ostream& os) const = 0;

    friend ostream& operator<<(ostream& os, const ThietBi& tb);
    friend bool operator<(const ThietBi& a, const ThietBi& b);
    friend class QuanLyMuonTra;
    friend class QuanLyThietBi;
};

#endif