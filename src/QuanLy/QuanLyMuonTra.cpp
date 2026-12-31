#include "QuanLyMuonTra.h"

#include <stdexcept>

QuanLyMuonTra::QuanLyMuonTra(QuanLyThietBi& kho) : kho_(kho) {
}

// chỉ delete người mượn, còn thiết bị do kho sở hữu
QuanLyMuonTra::~QuanLyMuonTra() {
    for (NguoiMuon* nm : dsNguoi_) {
        delete nm;
    }
}

// tìm người mượn để sửa, chỉ dùng bên trong lớp. không thấy thì trả về nullptr
NguoiMuon* QuanLyMuonTra::timNguoi(const std::string& maSV) const {
    for (NguoiMuon* nm : dsNguoi_) {
        if (nm->getMaSV() == maSV) {
            return nm;
        }
    }
    return nullptr;
}

bool QuanLyMuonTra::themNguoiMuon(const std::string& maSV, const std::string& hoTen,
                                  const std::string& lop) {
    if (timNguoi(maSV) != nullptr) {
        return false;
    }
    dsNguoi_.push_back(new NguoiMuon(maSV, hoTen, lop));
    return true;
}

const NguoiMuon* QuanLyMuonTra::timNguoiMuon(const std::string& maSV) const {
    return timNguoi(maSV);
}

int QuanLyMuonTra::soNguoiMuon() const {
    return static_cast<int>(dsNguoi_.size());
}

// lấy người mượn ở vị trí i (tính từ 0), vị trí sai thì trả về nullptr
const NguoiMuon* QuanLyMuonTra::layNguoiMuon(int i) const {
    if (i < 0 || i >= soNguoiMuon()) {
        return nullptr;
    }
    return dsNguoi_[i];
}

std::string QuanLyMuonTra::lapPhieu(const std::string& maSV, const std::string& maTB,
                                    const Ngay& ngayMuon, int soNgayMuon) {
    NguoiMuon* nm = timNguoi(maSV);
    if (nm == nullptr) {
        throw std::invalid_argument("Không có sinh viên mang mã này");
    }
    ThietBi* tb = kho_.timTheoMa(maTB);
    if (tb == nullptr) {
        throw std::invalid_argument("Không có thiết bị mang mã này");
    }
    if (!nm->coTheMuonThem()) {
        throw std::invalid_argument("Sinh viên đã mượn đủ số thiết bị tối đa");
    }

    // tìm số chưa dùng, vì file có dòng lỗi thì mã phiếu đọc lên có thể bị nhảy số
    int so = soPhieu() + 1;
    while (timPhieu("P" + std::to_string(so)) != nullptr) {
        so++;
    }
    std::string maPhieu = "P" + std::to_string(so);

    // constructor của phiếu kiểm tra tình trạng thiết bị và số ngày mượn.
    // phải tạo phiếu trước, thành công rồi mới đổi thiết bị và người mượn.
    dsPhieu_.push_back(PhieuMuon(maPhieu, nm, tb, ngayMuon, soNgayMuon));
    tb->danhDauDaMuon();
    nm->tangSoDangMuon();
    return maPhieu;
}

bool QuanLyMuonTra::nhanTra(const std::string& maPhieu, const Ngay& ngayTra, int mucHuHong) {
    for (PhieuMuon& p : dsPhieu_) {
        if (p.getMaPhieu() != maPhieu) {
            continue;
        }
        // phiếu tự kiểm tra dữ liệu và tính phí
        if (!p.ghiNhanTra(ngayTra, mucHuHong)) {
            return false;
        }
        // hàm ảo: mỗi loại thiết bị tự quyết định có cần bảo trì hay không
        ThietBi* tb = kho_.timTheoMa(p.getThietBi()->getMa());
        tb->danhDauDaTra(tb->canBaoTriSauKhiTra(mucHuHong));
        timNguoi(p.getNguoiMuon()->getMaSV())->giamSoDangMuon();
        return true;
    }
    return false;
}

int QuanLyMuonTra::soPhieu() const {
    return static_cast<int>(dsPhieu_.size());
}

// lấy phiếu ở vị trí i (tính từ 0), vị trí sai thì trả về nullptr
const PhieuMuon* QuanLyMuonTra::layPhieu(int i) const {
    if (i < 0 || i >= soPhieu()) {
        return nullptr;
    }
    return &dsPhieu_[i];
}

// tìm phiếu theo mã, không thấy thì trả về nullptr
const PhieuMuon* QuanLyMuonTra::timPhieu(const std::string& maPhieu) const {
    for (const PhieuMuon& p : dsPhieu_) {
        if (p.getMaPhieu() == maPhieu) {
            return &p;
        }
    }
    return nullptr;
}
