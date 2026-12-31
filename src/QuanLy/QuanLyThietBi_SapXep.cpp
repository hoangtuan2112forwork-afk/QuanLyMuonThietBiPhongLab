#include "QuanLyThietBi.h"

#include <algorithm>

// Chỉ đổi thứ tự các con trỏ trong kho, không tạo hay xóa thiết bị,
// nên phiếu mượn đang trỏ tới thiết bị vẫn đúng.
// stable_sort giữ nguyên thứ tự cũ của các thiết bị bằng nhau.

// so sánh hai thiết bị theo giá trị, dùng operator< của ThietBi
static bool reHon(const ThietBi* a, const ThietBi* b) {
    return *a < *b;
}

static bool datHon(const ThietBi* a, const ThietBi* b) {
    return *b < *a;
}

static bool muonNhieuHon(const ThietBi* a, const ThietBi* b) {
    return a->getSoLanMuon() > b->getSoLanMuon();
}

// sắp xếp theo giá trị, mặc định từ rẻ đến đắt
void QuanLyThietBi::sapXepTheoGiaTri(bool tangDan) {
    std::stable_sort(ds_.begin(), ds_.end(), tangDan ? reHon : datHon);
}

// sắp xếp theo số lần mượn, mượn nhiều nhất đứng đầu
void QuanLyThietBi::sapXepTheoSoLanMuon() {
    std::stable_sort(ds_.begin(), ds_.end(), muonNhieuHon);
}
