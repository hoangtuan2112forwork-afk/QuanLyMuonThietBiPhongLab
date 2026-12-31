#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <iomanip>
#include <iostream>

#include "src/Menu/Menu.h"
#include "src/QuanLy/QuanLyMuonTra.h"
#include "src/QuanLy/QuanLyThietBi.h"
#include "src/ThongKe/BaoCaoThongKe.h"
#include "src/TienIch/NhapLieu.h"

// đường dẫn tính từ thư mục chạy chương trình
static const char* const FILE_THIET_BI = "data/thietbi.txt";
static const char* const FILE_MUON_TRA = "data/muontra.txt";

static void baoDongLoi(int soDongLoi) {
    if (soDongLoi > 0) {
        std::cout << "Bỏ qua " << soDongLoi << " dòng lỗi. Các dòng này sẽ mất nếu lưu lại.\n";
    }
}

// đọc thiết bị trước, vì phiếu mượn phải trỏ tới thiết bị có trong kho
static void docDuLieu(QuanLyThietBi& kho, QuanLyMuonTra& muonTra) {
    int soDongLoi = 0;
    int soDaThem = kho.docFile(FILE_THIET_BI, soDongLoi);
    if (soDaThem < 0) {
        std::cout << "Chưa đọc được " << FILE_THIET_BI << ", bắt đầu với kho rỗng.\n";
    } else {
        std::cout << "Đã đọc " << soDaThem << " thiết bị từ " << FILE_THIET_BI << ".\n";
        baoDongLoi(soDongLoi);
    }

    if (!muonTra.docFile(FILE_MUON_TRA, soDongLoi)) {
        std::cout << "Chưa đọc được " << FILE_MUON_TRA << ", chưa có sinh viên và phiếu mượn.\n";
    } else {
        std::cout << "Đã đọc " << muonTra.soNguoiMuon() << " sinh viên và " << muonTra.soPhieu()
                  << " phiếu từ " << FILE_MUON_TRA << ".\n";
        baoDongLoi(soDongLoi);
    }
}

static void luuDuLieu(const QuanLyThietBi& kho, const QuanLyMuonTra& muonTra) {
    // gọi cả hai hàm trước, để file này lỗi thì file kia vẫn được lưu
    bool luuKho = kho.ghiFile(FILE_THIET_BI);
    bool luuMuonTra = muonTra.ghiFile(FILE_MUON_TRA);
    if (luuKho && luuMuonTra) {
        std::cout << "Đã lưu " << kho.soLuong() << " thiết bị, " << muonTra.soNguoiMuon()
                  << " sinh viên và " << muonTra.soPhieu() << " phiếu.\n";
    }
    if (!luuKho) {
        std::cout << "Không ghi được " << FILE_THIET_BI << ".\n";
    }
    if (!luuMuonTra) {
        std::cout << "Không ghi được " << FILE_MUON_TRA << ".\n";
    }
}

int main() {
#ifdef _WIN32
    // để console Windows hiện và nhận được tiếng Việt có dấu
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    // in tiền dạng 1500000 thay vì 1.5e+06
    std::cout << std::fixed << std::setprecision(0);

    // kho phải khai báo trước: mượn trả và báo cáo đều dùng chung kho này
    QuanLyThietBi kho;
    QuanLyMuonTra muonTra(kho);
    BaoCaoThongKe baoCao(kho, muonTra);
    docDuLieu(kho, muonTra);

    int chon = -1;
    while (chon != 0) {
        std::cout << "\n=== QUẢN LÝ MƯỢN THIẾT BỊ PHÒNG LAB ===\n"
                  << "1. Quản lý thiết bị\n"
                  << "2. Quản lý mượn trả\n"
                  << "3. Báo cáo thống kê\n"
                  << "4. Lưu dữ liệu ra file\n"
                  << "0. Thoát\n";
        chon = nhapSoNguyen("Chọn: ");

        switch (chon) {
            case 0:
                if (nhapSoNguyen("Lưu dữ liệu trước khi thoát? (1. Có, 0. Không): ") == 1) {
                    luuDuLieu(kho, muonTra);
                }
                break;
            case 1:
                menuThietBi(kho);
                break;
            case 2:
                menuMuonTra(muonTra);
                break;
            case 3:
                baoCao.inBaoCao(std::cout);
                break;
            case 4:
                luuDuLieu(kho, muonTra);
                break;
            default:
                std::cout << "Không có lựa chọn này.\n";
        }
    }
    return 0;
}
