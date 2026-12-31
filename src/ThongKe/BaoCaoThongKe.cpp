#include "BaoCaoThongKe.h"

#include "../MuonTra/PhieuMuon.h"
#include "../QuanLy/QuanLyMuonTra.h"
#include "../QuanLy/QuanLyThietBi.h"

#include <ostream>

BaoCaoThongKe::BaoCaoThongKe(const QuanLyThietBi& qlThietBi,
                             const QuanLyMuonTra& qlMuonTra)
    : qlThietBi_(qlThietBi), qlMuonTra_(qlMuonTra) {}

std::map<std::string, int> BaoCaoThongKe::demTheoLoai() const {
    std::map<std::string, int> ketQua;
    for (int i = 0; i < qlThietBi_.soLuong(); ++i) {
        const ThietBi* tb = qlThietBi_.layTheoViTri(i);
        ++ketQua[tb->loai()];
    }
    return ketQua;
}

int BaoCaoThongKe::demTheoTinhTrang(TinhTrang tt) const {
    int soLuong = 0;
    for (int i = 0; i < qlThietBi_.soLuong(); ++i) {
        const ThietBi* tb = qlThietBi_.layTheoViTri(i);
        if (tb->getTinhTrang() == tt) {
            ++soLuong;
        }
    }
    return soLuong;
}

double BaoCaoThongKe::tongTienCocDangGiu() const {
    double tong = 0;
    for (int i = 0; i < qlMuonTra_.soPhieu(); ++i) {
        const PhieuMuon* phieu = qlMuonTra_.layPhieu(i);
        if (!phieu->daTra()) {
            tong += phieu->getTienCoc();
        }
    }
    return tong;
}

double BaoCaoThongKe::tongPhiDaThu() const {
    double tong = 0;
    for (int i = 0; i < qlMuonTra_.soPhieu(); ++i) {
        const PhieuMuon* phieu = qlMuonTra_.layPhieu(i);
        if (phieu->daTra()) {
            // Phí gồm tiền giữ từ khoản cọc và phần thu thêm (nếu có).
            tong += phieu->getPhiPhat();
        }
    }
    return tong;
}

const ThietBi* BaoCaoThongKe::thietBiMuonNhieuNhat() const {
    const ThietBi* nhieuNhat = nullptr;
    for (int i = 0; i < qlThietBi_.soLuong(); ++i) {
        const ThietBi* tb = qlThietBi_.layTheoViTri(i);
        if (!nhieuNhat || tb->getSoLanMuon() > nhieuNhat->getSoLanMuon()) {
            nhieuNhat = tb;
        }
    }
    return nhieuNhat;
}

void BaoCaoThongKe::inBaoCao(std::ostream& os) const {
    os << "BÁO CÁO THIẾT BỊ PHÒNG LAB\n"
       << "Tổng thiết bị: " << qlThietBi_.soLuong() << '\n';
    for (const auto& muc : demTheoLoai()) {
        os << "  " << muc.first << ": " << muc.second << '\n';
    }

    os << "Sẵn sàng: " << demTheoTinhTrang(TinhTrang::SanSang) << '\n'
       << "Đang mượn: " << demTheoTinhTrang(TinhTrang::DangMuon) << '\n'
       << "Bảo trì: " << demTheoTinhTrang(TinhTrang::BaoTri) << '\n'
       << "Tiền cọc đang giữ: " << tongTienCocDangGiu() << " đồng\n"
       << "Phí đã thu: " << tongPhiDaThu() << " đồng\n";

    const ThietBi* tb = thietBiMuonNhieuNhat();
    if (tb && tb->getSoLanMuon() > 0) {
        os << "Thiết bị mượn nhiều nhất: " << tb->getMa() << " - "
           << tb->getTen() << " (" << tb->getSoLanMuon() << " lượt)\n";
    } else {
        os << "Chưa có lượt mượn thiết bị trong kho.\n";
    }
}
