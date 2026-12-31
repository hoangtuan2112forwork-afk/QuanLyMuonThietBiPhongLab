// Phần lưu và đọc file của QuanLyMuonTra (khai báo trong QuanLyMuonTra.h).
// File ghi các dòng sinh viên (SV) trước, rồi tới các dòng phiếu mượn (PM).
#include "QuanLyMuonTra.h"

#include "../TienIch/DocFile.h"

#include <fstream>
#include <iomanip>
#include <limits>
#include <stdexcept>

// trả về false nếu không mở hoặc không ghi được file
bool QuanLyMuonTra::ghiFile(const std::string& duongDan) const {
    std::ofstream f(duongDan);
    if (!f) {
        return false;
    }
    // ghi đủ chữ số để số tiền lớn không bị làm tròn
    f << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const NguoiMuon* nm : dsNguoi_) {
        nm->ghiFile(f);
    }
    for (const PhieuMuon& p : dsPhieu_) {
        p.ghiFile(f);
    }
    f.close();
    return !f.fail();
}

// dựng lại một phiếu từ 11 cột. trả về false hoặc ném lỗi nếu dữ liệu sai,
// khi đó thiết bị và người mượn không bị thay đổi.
bool QuanLyMuonTra::themPhieuCu(const std::vector<std::string>& cot) {
    if (timPhieu(cot[1]) != nullptr || (cot[6] != "0" && cot[6] != "1")) {
        return false;
    }
    NguoiMuon* nm = timNguoi(cot[2]);
    ThietBi* tb = kho_.timTheoMa(cot[3]);
    bool daTra = cot[6] == "1";

    // constructor kiểm tra con trỏ rỗng, ngày, mức hư và số tiền
    PhieuMuon p(cot[1], nm, tb, Ngay(cot[4]), Ngay(cot[5]), daTra, Ngay(cot[7]),
                doiSoNguyen(cot[8]), doiSoThuc(cot[9]), doiSoThuc(cot[10]));

    if (!daTra && !nm->coTheMuonThem()) {
        return false;
    }
    int soPhieuCu = static_cast<int>(lichSuTheoThietBi(cot[3]).size()) + 1;
    if (!tb->khoiPhucPhieu(soPhieuCu, !daTra)) {
        return false;
    }
    if (!daTra) {
        nm->tangSoDangMuon();
    }
    dsPhieu_.push_back(p);
    return true;
}

// đọc file và thêm vào danh sách đang có, trả về false nếu không mở được file.
// dòng sai hoặc trùng mã thì bỏ qua và đếm vào soDongLoi.
bool QuanLyMuonTra::docFile(const std::string& duongDan, int& soDongLoi) {
    soDongLoi = 0;
    std::ifstream f(duongDan);
    if (!f) {
        return false;
    }

    std::string dong;
    while (std::getline(f, dong)) {
        if (!dong.empty() && dong.back() == '\r') {
            dong.pop_back();
        }
        if (dong.empty()) {
            continue;
        }

        bool thanhCong = false;
        try {
            std::vector<std::string> cot = tachCot(dong);
            if (cot[0] == "SV" && cot.size() == 4) {
                thanhCong = themNguoiMuon(cot[1], cot[2], cot[3]);
            } else if (cot[0] == "PM" && cot.size() == 11) {
                thanhCong = themPhieuCu(cot);
            }
        } catch (const std::exception&) {
            // dữ liệu trong dòng sai, đếm vào soDongLoi ở dưới
        }
        if (!thanhCong) {
            soDongLoi++;
        }
    }
    return true;
}
