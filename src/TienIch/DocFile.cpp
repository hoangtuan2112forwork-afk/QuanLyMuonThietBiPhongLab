#include "DocFile.h"

#include <cmath>
#include <stdexcept>

// tách một dòng thành các cột
std::vector<std::string> tachCot(const std::string& dong) {
    std::vector<std::string> cot;
    size_t dau = 0;
    size_t viTri = dong.find(';');
    while (viTri != std::string::npos) {
        cot.push_back(dong.substr(dau, viTri - dau));
        dau = viTri + 1;
        viTri = dong.find(';', dau);
    }
    cot.push_back(dong.substr(dau));
    return cot;
}

// đổi cả chuỗi thành số, ném lỗi nếu có ký tự thừa như "12abc"
double doiSoThuc(const std::string& s) {
    size_t soKyTuDaDoc = 0;
    double so = std::stod(s, &soKyTuDaDoc);
    if (soKyTuDaDoc != s.size() || !std::isfinite(so)) {
        throw std::invalid_argument("Không phải là số");
    }
    return so;
}

int doiSoNguyen(const std::string& s) {
    size_t soKyTuDaDoc = 0;
    int so = std::stoi(s, &soKyTuDaDoc);
    if (soKyTuDaDoc != s.size()) {
        throw std::invalid_argument("Không phải là số nguyên");
    }
    return so;
}
