#include "QuanLyThietBi.h"

QuanLyThietBi::QuanLyThietBi() {
}

QuanLyThietBi::~QuanLyThietBi() {
    // TODO: delete hết thiết bị trong ds_
}

QuanLyThietBi::QuanLyThietBi(const QuanLyThietBi& u) {
    // TODO: sao chép sâu, dùng nhanBan()
}

QuanLyThietBi& QuanLyThietBi::operator=(const QuanLyThietBi& u) {
    // TODO: kiểm tra tự gán, xóa dữ liệu cũ, sao chép sâu
    return *this;
}

bool QuanLyThietBi::themThietBi(ThietBi* tb) {
    // TODO: không cho trùng mã
    return false;
}

ThietBi* QuanLyThietBi::timTheoMa(const std::string& ma) const {
    // TODO
    return nullptr;
}

bool QuanLyThietBi::xoaThietBi(const std::string& ma) {
    // TODO: chỉ xóa khi đang sẵn sàng và chưa từng được mượn
    return false;
}

bool QuanLyThietBi::guiBaoTri(const std::string& ma) {
    // TODO
    return false;
}

bool QuanLyThietBi::hoanTatBaoTri(const std::string& ma) {
    // TODO
    return false;
}

int QuanLyThietBi::soLuong() const {
    // TODO
    return 0;
}

const ThietBi* QuanLyThietBi::layTheoViTri(int i) const {
    // TODO: kiểm tra i nằm trong phạm vi
    return nullptr;
}

void QuanLyThietBi::hienThiTatCa(std::ostream& os) const {
    // TODO
}
