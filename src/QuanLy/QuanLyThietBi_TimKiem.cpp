#include "QuanLyThietBi.h"

#include <cctype>

// đổi chuỗi sang chữ thường để tìm kiếm không phân biệt hoa thường.
// chỉ đổi được chữ không dấu, chữ có dấu như "Đ" vẫn giữ nguyên.
static std::string doiSangChuThuong(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

// tìm các thiết bị có tên chứa từ khóa
std::vector<const ThietBi*> QuanLyThietBi::tim(const std::string& tuKhoa) const {
    std::vector<const ThietBi*> ketQua;
    std::string tuKhoaThuong = doiSangChuThuong(tuKhoa);

    for (const ThietBi* tb : ds_) {
        std::string tenThuong = doiSangChuThuong(tb->getTen());
        if (tenThuong.find(tuKhoaThuong) != std::string::npos) {
            ketQua.push_back(tb);
        }
    }
    return ketQua;
}

// lọc các thiết bị đang ở tình trạng tt
std::vector<const ThietBi*> QuanLyThietBi::tim(TinhTrang tt) const {
    std::vector<const ThietBi*> ketQua;
    for (const ThietBi* tb : ds_) {
        if (tb->getTinhTrang() == tt) {
            ketQua.push_back(tb);
        }
    }
    return ketQua;
}

// lọc các thiết bị có giá trị từ "tu" đến "den", tính cả hai đầu.
// khoảng giá sai (tu > den) thì trả về danh sách rỗng.
std::vector<const ThietBi*> QuanLyThietBi::tim(double tu, double den) const {
    std::vector<const ThietBi*> ketQua;
    if (tu > den) {
        return ketQua;
    }

    for (const ThietBi* tb : ds_) {
        if (tb->getGiaTri() >= tu && tb->getGiaTri() <= den) {
            ketQua.push_back(tb);
        }
    }
    return ketQua;
}
