#include "../ThietBi/BoMach.h"
#include "../QuanLy/QuanLyThietBi.h"
#include "CamBien.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// file này chỉ nhập, in kết quả và gọi QuanLyThietBi; không xử lý nghiệp vụ ở đây.

// in câu hỏi rồi đọc một dòng người dùng gõ
static std::string nhapChuoi(const std::string& cauHoi) {
    std::string dong;
    std::cout << cauHoi;
    std::getline(std::cin, dong);
    return dong;
}

// nhập số thực, gõ sai thì hỏi lại. hết dữ liệu nhập thì trả về 0.
static double nhapSoThuc(const std::string& cauHoi) {
    while (std::cin) {
        std::string dong = nhapChuoi(cauHoi);
        try {
            size_t soKyTuDaDoc = 0;
            double so = std::stod(dong, &soKyTuDaDoc);
            // phải đọc hết cả dòng, để "12abc" không bị hiểu thành 12
            if (soKyTuDaDoc == dong.size()) {
                return so;
            }
        } catch (const std::exception&) {
            // dòng vừa nhập không phải là số, xuống dưới báo lỗi rồi hỏi lại
        }
        std::cout << "Phải nhập một số, mời nhập lại.\n";
    }
    return 0;
}

// nhập số nguyên, gõ sai thì hỏi lại. hết dữ liệu nhập thì trả về 0.
static int nhapSoNguyen(const std::string& cauHoi) {
    while (std::cin) {
        std::string dong = nhapChuoi(cauHoi);
        try {
            size_t soKyTuDaDoc = 0;
            int so = std::stoi(dong, &soKyTuDaDoc);
            if (soKyTuDaDoc == dong.size()) {
                return so;
            }
        } catch (const std::exception&) {
            // dòng vừa nhập không phải là số, xuống dưới báo lỗi rồi hỏi lại
        }
        std::cout << "Phải nhập một số nguyên, mời nhập lại.\n";
    }
    return 0;
}

// in thông báo tùy theo việc vừa làm thành công hay thất bại
static void inKetQua(bool thanhCong, const std::string& loiNhanThatBai) {
    if (thanhCong) {
        std::cout << "Thành công.\n";
    } else {
        std::cout << loiNhanThatBai << "\n";
    }
}

// in danh sách thiết bị tìm được
static void inDanhSach(const std::vector<const ThietBi*>& ds) {
    if (ds.empty()) {
        std::cout << "Không tìm thấy thiết bị nào.\n";
        return;
    }
    for (const ThietBi* tb : ds) {
        tb->hienThi(std::cout);
    }
}

// hỏi thông tin rồi thêm một thiết bị mới vào kho
static void themThietBiMoi(QuanLyThietBi& ql) {
    // khi MayDo của TV3 dùng được thì thêm lựa chọn 3 ở đây
    int loai = nhapSoNguyen("Loại (1. Bo mạch, 2. Cảm biến): ");
    if (loai != 1 && loai != 2) {
        std::cout << "Không có loại này.\n";
        return;
    }

    std::string ma = nhapChuoi("Mã: ");
    std::string ten = nhapChuoi("Tên: ");
    double giaTri = nhapSoThuc("Giá trị (đồng): ");

    // constructor sẽ báo lỗi nếu thông tin nhập vào không hợp lệ
    ThietBi* tb = nullptr;
    try {
        if (loai == 1) {
            std::string viDieuKhien = nhapChuoi("Vi điều khiển: ");
            int soChanIO = nhapSoNguyen("Số chân IO: ");
            tb = new BoMach(ma, ten, giaTri, viDieuKhien, soChanIO);
        } else {
            std::string kieuDo = nhapChuoi("Kiểu đo: ");
            int soLinhKien = nhapSoNguyen("Số linh kiện: ");
            tb = new CamBien(ma, ten, giaTri, kieuDo, soLinhKien);
        }
    } catch (const std::invalid_argument& loi) {
        std::cout << "Không tạo được thiết bị: " << loi.what() << "\n";
        return;
    }

    bool daThem = ql.themThietBi(tb);
    if (!daThem) {
        // kho không nhận thì phải tự delete
        delete tb;
    }
    inKetQua(daThem, "Mã này đã có trong kho.");
}

// hỏi mã rồi in ra thiết bị có mã đó
static void timThietBiTheoMa(const QuanLyThietBi& ql) {
    const ThietBi* tb = ql.timTheoMa(nhapChuoi("Mã cần tìm: "));
    if (tb == nullptr) {
        std::cout << "Không có thiết bị mang mã này.\n";
    } else {
        tb->hienThi(std::cout);
    }
}

// hỏi tình trạng rồi in các thiết bị đang ở tình trạng đó
static void locTheoTinhTrang(const QuanLyThietBi& ql) {
    int chon = nhapSoNguyen("Tình trạng (1. Sẵn sàng, 2. Đang mượn, 3. Bảo trì): ");
    if (chon == 1) {
        inDanhSach(ql.tim(TinhTrang::SanSang));
    } else if (chon == 2) {
        inDanhSach(ql.tim(TinhTrang::DangMuon));
    } else if (chon == 3) {
        inDanhSach(ql.tim(TinhTrang::BaoTri));
    } else {
        std::cout << "Không có tình trạng này.\n";
    }
}

// hỏi khoảng giá rồi in các thiết bị nằm trong khoảng đó
static void locTheoKhoangGia(const QuanLyThietBi& ql) {
    double tu = nhapSoThuc("Giá từ: ");
    double den = nhapSoThuc("Giá đến: ");
    if (tu > den) {
        std::cout << "Khoảng giá sai: giá đầu phải nhỏ hơn hoặc bằng giá cuối.\n";
        return;
    }
    inDanhSach(ql.tim(tu, den));
}

// in các lựa chọn của menu
static void inMenu() {
    std::cout << "\n--- Quản lý thiết bị ---\n"
              << "1. Thêm thiết bị\n"
              << "2. Xóa thiết bị\n"
              << "3. Tìm theo mã\n"
              << "4. Gửi bảo trì\n"
              << "5. Hoàn tất bảo trì\n"
              << "6. Hiển thị tất cả\n"
              << "7. Tìm theo tên\n"
              << "8. Lọc theo tình trạng\n"
              << "9. Lọc theo khoảng giá\n"
              << "0. Quay lại\n";
}

// chạy menu thiết bị, lặp lại cho tới khi người dùng chọn 0
void menuThietBi(QuanLyThietBi& ql) {
    int chon = -1;
    while (chon != 0) {
        inMenu();
        chon = nhapSoNguyen("Chọn: ");

        switch (chon) {
            case 0:
                break;
            case 1:
                themThietBiMoi(ql);
                break;
            case 2:
                inKetQua(ql.xoaThietBi(nhapChuoi("Mã cần xóa: ")),
                         "Không xóa được: mã không tồn tại, thiết bị không sẵn sàng "
                         "hoặc đã từng được mượn.");
                break;
            case 3:
                timThietBiTheoMa(ql);
                break;
            case 4:
                inKetQua(ql.guiBaoTri(nhapChuoi("Mã cần gửi bảo trì: ")),
                         "Không gửi được: mã không tồn tại hoặc thiết bị đang được mượn.");
                break;
            case 5:
                inKetQua(ql.hoanTatBaoTri(nhapChuoi("Mã đã bảo trì xong: ")),
                         "Không cập nhật được: mã không tồn tại hoặc thiết bị không đang bảo trì.");
                break;
            case 6:
                ql.hienThiTatCa(std::cout);
                break;
            case 7:
                inDanhSach(ql.tim(nhapChuoi("Tên cần tìm: ")));
                break;
            case 8:
                locTheoTinhTrang(ql);
                break;
            case 9:
                locTheoKhoangGia(ql);
                break;
            default:
                std::cout << "Không có lựa chọn này.\n";
        }
    }
}
