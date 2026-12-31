#include "QuanLyThietBi.h"

// tạo kho rỗng, chưa có thiết bị nào
QuanLyThietBi::QuanLyThietBi() {
}

// hủy kho: kho sở hữu các thiết bị nên phải delete từng cái
QuanLyThietBi::~QuanLyThietBi() {
    for (ThietBi* tb : ds_) {
        delete tb;
    }
}

// sao chép sâu: tạo bản sao riêng của từng thiết bị,
// để hai kho không cùng trỏ tới một thiết bị rồi delete hai lần
QuanLyThietBi::QuanLyThietBi(const QuanLyThietBi& u) {
    for (const ThietBi* tb : u.ds_) {
        ds_.push_back(tb->nhanBan());
    }
}

// gán kho u cho kho này: xóa thiết bị cũ rồi sao chép sâu từ u
QuanLyThietBi& QuanLyThietBi::operator=(const QuanLyThietBi& u) {
    // tự gán cho chính mình thì không làm gì, nếu không sẽ xóa mất dữ liệu
    if (this == &u) {
        return *this;
    }

    for (ThietBi* tb : ds_) {
        delete tb;
    }
    ds_.clear();

    for (const ThietBi* tb : u.ds_) {
        ds_.push_back(tb->nhanBan());
    }
    return *this;
}

// thêm thiết bị vào kho, không nhận con trỏ rỗng hoặc mã đã có.
// trả về true: kho giữ thiết bị và sẽ tự delete.
// trả về false: kho không giữ, nơi gọi hàm phải tự delete.
bool QuanLyThietBi::themThietBi(ThietBi* tb) {
    if (tb == nullptr) {
        return false;
    }
    if (timTheoMa(tb->getMa()) != nullptr) {
        return false;
    }
    ds_.push_back(tb);
    return true;
}

// tìm thiết bị theo mã, không thấy thì trả về nullptr
ThietBi* QuanLyThietBi::timTheoMa(const std::string& ma) const {
    for (ThietBi* tb : ds_) {
        if (tb->getMa() == ma) {
            return tb;
        }
    }
    return nullptr;
}

// xóa thiết bị theo mã, chỉ xóa khi đang sẵn sàng và chưa từng được mượn.
// thiết bị từng được mượn thì phiếu mượn cũ vẫn còn trỏ tới nên không được xóa.
bool QuanLyThietBi::xoaThietBi(const std::string& ma) {
    for (int i = 0; i < soLuong(); i++) {
        if (ds_[i]->getMa() == ma) {
            if (!ds_[i]->coTheMuon() || ds_[i]->getSoLanMuon() > 0) {
                return false;
            }
            delete ds_[i];
            ds_.erase(ds_.begin() + i);
            return true;
        }
    }
    return false;
}

// gửi thiết bị đi bảo trì, trả về false nếu không có mã này hoặc đang được mượn
bool QuanLyThietBi::guiBaoTri(const std::string& ma) {
    ThietBi* tb = timTheoMa(ma);
    if (tb == nullptr) {
        return false;
    }
    return tb->guiBaoTri();
}

// đưa thiết bị bảo trì xong về sẵn sàng, trả về false nếu không có mã này
// hoặc thiết bị không ở trong tình trạng bảo trì
bool QuanLyThietBi::hoanTatBaoTri(const std::string& ma) {
    ThietBi* tb = timTheoMa(ma);
    if (tb == nullptr) {
        return false;
    }
    return tb->hoanTatBaoTri();
}

// đếm số thiết bị trong kho
int QuanLyThietBi::soLuong() const {
    return static_cast<int>(ds_.size());
}

// lấy thiết bị ở vị trí i (tính từ 0), vị trí sai thì trả về nullptr
const ThietBi* QuanLyThietBi::layTheoViTri(int i) const {
    if (i < 0 || i >= soLuong()) {
        return nullptr;
    }
    return ds_[i];
}

// in tất cả thiết bị, mỗi loại tự in theo hàm hienThi() của nó (đa hình)
void QuanLyThietBi::hienThiTatCa(std::ostream& os) const {
    if (ds_.empty()) {
        os << "Kho chưa có thiết bị nào.\n";
        return;
    }
    for (const ThietBi* tb : ds_) {
        tb->hienThi(os);
    }
}
