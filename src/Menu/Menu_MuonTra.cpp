#include "../QuanLy/QuanLyMuonTra.h"
#include "../TienIch/NhapLieu.h"
#include "Menu.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// file này chỉ nhập, in kết quả và gọi QuanLyMuonTra; không xử lý nghiệp vụ ở đây.

// in danh sách phiếu tìm được
static void inDanhSachPhieu(const std::vector<const PhieuMuon*>& ds) {
    if (ds.empty()) {
        std::cout << "Không có phiếu nào.\n";
        return;
    }
    for (const PhieuMuon* p : ds) {
        std::cout << *p << "\n";
    }
}

// hỏi thông tin rồi thêm một sinh viên
static void themSinhVien(QuanLyMuonTra& ql) {
    std::string maSV = nhapChuoi("Mã sinh viên (8 chữ số): ");
    std::string hoTen = nhapChuoi("Họ tên: ");
    std::string lop = nhapChuoi("Lớp: ");
    try {
        if (ql.themNguoiMuon(maSV, hoTen, lop)) {
            std::cout << "Thành công.\n";
        } else {
            std::cout << "Mã sinh viên này đã có.\n";
        }
    } catch (const std::invalid_argument& loi) {
        std::cout << "Không thêm được: " << loi.what() << "\n";
    }
}

static void inDanhSachSinhVien(const QuanLyMuonTra& ql) {
    if (ql.soNguoiMuon() == 0) {
        std::cout << "Chưa có sinh viên nào.\n";
        return;
    }
    for (int i = 0; i < ql.soNguoiMuon(); i++) {
        std::cout << *ql.layNguoiMuon(i) << "\n";
    }
}

// hỏi thông tin rồi lập phiếu mượn, không mượn được thì in lý do
static void lapPhieuMuon(QuanLyMuonTra& ql) {
    std::string maSV = nhapChuoi("Mã sinh viên: ");
    std::string maTB = nhapChuoi("Mã thiết bị: ");
    Ngay ngayMuon = nhapNgay("Ngày mượn (ngày/tháng/năm): ");
    int soNgayMuon = nhapSoNguyen("Số ngày mượn: ");
    try {
        std::string maPhieu = ql.lapPhieu(maSV, maTB, ngayMuon, soNgayMuon);
        std::cout << "Đã lập phiếu: " << *ql.timPhieu(maPhieu) << "\n";
    } catch (const std::exception& loi) {
        // gồm dữ liệu sai và trường hợp hạn trả vượt quá năm 9999
        std::cout << "Không lập được phiếu: " << loi.what() << "\n";
    }
}

// hỏi mã phiếu rồi nhận trả, in ra phí và tiền hoàn lại
static void nhanTraThietBi(QuanLyMuonTra& ql) {
    std::string maPhieu = nhapChuoi("Mã phiếu: ");
    const PhieuMuon* p = ql.timPhieu(maPhieu);
    if (p == nullptr) {
        std::cout << "Không có phiếu mang mã này.\n";
        return;
    }
    std::cout << *p << "\n";
    if (p->daTra()) {
        std::cout << "Phiếu này đã trả rồi.\n";
        return;
    }

    Ngay ngayTra = nhapNgay("Ngày trả (ngày/tháng/năm): ");
    int mucHuHong = nhapSoNguyen("Mức hư hỏng (0. Không hư, 1. Hư nhẹ, 2. Hư nặng): ");
    if (ql.nhanTra(maPhieu, ngayTra, mucHuHong)) {
        std::cout << "Đã nhận trả: " << *p << "\n";
    } else {
        std::cout << "Không nhận trả được: ngày trả trước ngày mượn "
                     "hoặc mức hư hỏng không phải 0, 1, 2.\n";
    }
}

static void inTatCaPhieu(const QuanLyMuonTra& ql) {
    std::vector<const PhieuMuon*> ds;
    for (int i = 0; i < ql.soPhieu(); i++) {
        ds.push_back(ql.layPhieu(i));
    }
    inDanhSachPhieu(ds);
}

// in các lựa chọn của menu
static void inMenu() {
    std::cout << "\n--- Quản lý mượn trả ---\n"
              << "1. Thêm sinh viên\n"
              << "2. Danh sách sinh viên\n"
              << "3. Lập phiếu mượn\n"
              << "4. Nhận trả thiết bị\n"
              << "5. Tất cả phiếu\n"
              << "6. Lịch sử theo sinh viên\n"
              << "7. Lịch sử theo thiết bị\n"
              << "8. Danh sách quá hạn\n"
              << "0. Quay lại\n";
}

// chạy menu mượn trả, lặp lại cho tới khi người dùng chọn 0
void menuMuonTra(QuanLyMuonTra& ql) {
    int chon = -1;
    while (chon != 0) {
        inMenu();
        chon = nhapSoNguyen("Chọn: ");

        switch (chon) {
            case 0:
                break;
            case 1:
                themSinhVien(ql);
                break;
            case 2:
                inDanhSachSinhVien(ql);
                break;
            case 3:
                lapPhieuMuon(ql);
                break;
            case 4:
                nhanTraThietBi(ql);
                break;
            case 5:
                inTatCaPhieu(ql);
                break;
            case 6:
                inDanhSachPhieu(ql.lichSuTheoSV(nhapChuoi("Mã sinh viên: ")));
                break;
            case 7:
                inDanhSachPhieu(ql.lichSuTheoThietBi(nhapChuoi("Mã thiết bị: ")));
                break;
            case 8:
                inDanhSachPhieu(ql.danhSachQuaHan(nhapNgay("Hôm nay là (ngày/tháng/năm): ")));
                break;
            default:
                std::cout << "Không có lựa chọn này.\n";
        }
    }
}
