// Phần lưu và đọc file của QuanLyThietBi (khai báo trong QuanLyThietBi.h).
// Mỗi thiết bị là một dòng gồm 8 cột, ngăn cách bằng dấu ;
// loại;mã;tên;giá trị;tình trạng;số lần mượn;hai cột riêng của từng loại
#include "../QuanLy/QuanLyThietBi.h"
#include "../ThietBi/BoMach.h"
#include "../ThongKe/MayDo.h"
#include "../TienIch/DocFile.h"
#include "CamBien.h"

#include <fstream>
#include <iomanip>
#include <limits>
#include <stdexcept>

// tạo thiết bị đúng loại từ các cột, ném lỗi nếu dữ liệu sai
static ThietBi* taoThietBi(const std::vector<std::string>& cot) {
    double giaTri = doiSoThuc(cot[3]);
    if (cot[0] == "BM") {
        return new BoMach(cot[1], cot[2], giaTri, cot[6], doiSoNguyen(cot[7]));
    }
    if (cot[0] == "CB") {
        return new CamBien(cot[1], cot[2], giaTri, cot[6], doiSoNguyen(cot[7]));
    }
    if (cot[0] == "MD") {
        return new MayDo(cot[1], cot[2], giaTri, cot[6], doiSoThuc(cot[7]));
    }
    throw std::invalid_argument("Không có loại thiết bị này");
}

// ghi cả kho ra file, mỗi loại tự ghi theo hàm ghiFile() của nó (đa hình).
// trả về false nếu không mở hoặc không ghi được file.
bool QuanLyThietBi::ghiFile(const std::string& duongDan) const {
    std::ofstream f(duongDan);
    if (!f) {
        return false;
    }
    // ghi đủ chữ số, nếu không 1234567 sẽ thành 1.23457e+06
    f << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const ThietBi* tb : ds_) {
        tb->ghiFile(f);
    }
    f.close();
    return !f.fail();
}

// đọc file và thêm thiết bị vào kho, thiết bị đang có trong kho được giữ nguyên.
// trả về số thiết bị đã thêm, hoặc -1 nếu không mở được file.
// dòng sai hoặc trùng mã thì bỏ qua và đếm vào soDongLoi.
int QuanLyThietBi::docFile(const std::string& duongDan, int& soDongLoi) {
    soDongLoi = 0;
    std::ifstream f(duongDan);
    if (!f) {
        return -1;
    }

    int soDaThem = 0;
    std::string dong;
    while (std::getline(f, dong)) {
        if (!dong.empty() && dong.back() == '\r') {
            dong.pop_back();
        }
        if (dong.empty()) {
            continue;
        }

        ThietBi* tb = nullptr;
        bool thanhCong = false;
        try {
            std::vector<std::string> cot = tachCot(dong);
            if (cot.size() == 8) {
                int tinhTrang = doiSoNguyen(cot[4]);
                int soLanMuon = doiSoNguyen(cot[5]);
                tb = taoThietBi(cot);
                thanhCong = tb->khoiPhuc(tinhTrang, soLanMuon) && themThietBi(tb);
            }
        } catch (const std::exception&) {
            // dữ liệu trong dòng sai, đếm vào soDongLoi ở dưới
        }

        if (thanhCong) {
            soDaThem++;
        } else {
            delete tb;
            soDongLoi++;
        }
    }
    return soDaThem;
}
