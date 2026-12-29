#include "QuanLyThietBi.h"

// Tìm theo tên
std::vector<const ThietBi*> QuanLyThietBi::tim(const std::string& tuKhoa) const {
    std::vector<const ThietBi*> ketQua;
    // TODO
    return ketQua;
}

// Lọc theo tình trạng
std::vector<const ThietBi*> QuanLyThietBi::tim(TinhTrang tt) const {
    std::vector<const ThietBi*> ketQua;
    // TODO
    return ketQua;
}

// Lọc theo khoảng giá
std::vector<const ThietBi*> QuanLyThietBi::tim(double tu, double den) const {
    std::vector<const ThietBi*> ketQua;
    // TODO: xử lý khoảng giá sai (tu > den)
    return ketQua;
}
