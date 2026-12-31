#include "NhapLieu.h"

#include <iostream>
#include <stdexcept>

// in câu hỏi rồi đọc một dòng người dùng gõ
std::string nhapChuoi(const std::string& cauHoi) {
    std::string dong;
    std::cout << cauHoi;
    std::getline(std::cin, dong);
    return dong;
}

// nhập số thực, gõ sai thì hỏi lại. hết dữ liệu nhập thì trả về 0.
double nhapSoThuc(const std::string& cauHoi) {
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
int nhapSoNguyen(const std::string& cauHoi) {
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

// nhập ngày dạng ngày/tháng/năm, gõ sai thì hỏi lại. hết dữ liệu nhập thì trả về 01/01/0001.
Ngay nhapNgay(const std::string& cauHoi) {
    while (std::cin) {
        try {
            return Ngay(nhapChuoi(cauHoi));
        } catch (const std::invalid_argument& loi) {
            std::cout << loi.what() << " Mời nhập lại.\n";
        }
    }
    return Ngay();
}
