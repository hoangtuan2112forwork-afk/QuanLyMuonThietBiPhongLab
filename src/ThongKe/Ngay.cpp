#include "Ngay.h"

#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>

const int Ngay::NAM_TOI_DA;

Ngay::Ngay() : Ngay(1, 1, 1) {}

Ngay::Ngay(int ngay, int thang, int nam)
    : ngay_(ngay), thang_(thang), nam_(nam) {
    if (!hopLe(ngay, thang, nam)) {
        throw std::invalid_argument("Ngày không hợp lệ.");
    }
}

Ngay::Ngay(const std::string& chuoi) : Ngay() {
    // Đọc dạng d/m/yyyy hoặc dd/mm/yyyy, kể cả năm có số 0 ở đầu.
    std::istringstream input(chuoi);
    input.imbue(std::locale::classic());
    int ngay = 0, thang = 0, nam = 0;
    char gach1 = '\0', gach2 = '\0';

    if (!(input >> ngay >> gach1 >> thang >> gach2 >> nam)
        || gach1 != '/' || gach2 != '/' || !(input >> std::ws).eof()) {
        throw std::invalid_argument("Ngày phải có dạng ngày/tháng/năm.");
    }
    *this = Ngay(ngay, thang, nam);
}

bool Ngay::hopLe(int ngay, int thang, int nam) {
    return nam >= 1 && nam <= NAM_TOI_DA && thang >= 1 && thang <= 12
        && ngay >= 1 && ngay <= soNgayTrongThang(thang, nam);
}

int Ngay::getNgay() const { return ngay_; }
int Ngay::getThang() const { return thang_; }
int Ngay::getNam() const { return nam_; }

int Ngay::soNgayTrongThang(int thang, int nam) {
    const int soNgay[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool namNhuan = nam % 400 == 0 || (nam % 4 == 0 && nam % 100 != 0);
    return soNgay[thang - 1] + (thang == 2 && namNhuan);
}

long Ngay::doiRaSoNgay() const {
    // Ngày 01/01/0001 có chỉ số 0.
    const long namTruoc = nam_ - 1;
    long tong = 365 * namTruoc + namTruoc / 4 - namTruoc / 100 + namTruoc / 400;
    for (int thang = 1; thang < thang_; ++thang) {
        tong += soNgayTrongThang(thang, nam_);
    }
    return tong + ngay_ - 1;
}

Ngay& Ngay::operator++() {
    *this = *this + 1;
    return *this;
}

Ngay Ngay::operator+(int soNgay) const {
    const long long dich = static_cast<long long>(doiRaSoNgay()) + soNgay;
    if (dich < 0 || dich > Ngay(31, 12, NAM_TOI_DA).doiRaSoNgay()) {
        throw std::out_of_range("Kết quả nằm ngoài khoảng năm 1–9999.");
    }

    // Tìm năm cuối cùng có ngày 1/1 không vượt quá ngày đích.
    int dau = 1;
    int cuoi = NAM_TOI_DA;
    while (dau < cuoi) {
        const int giua = dau + (cuoi - dau + 1) / 2;
        if (Ngay(1, 1, giua).doiRaSoNgay() <= dich) {
            dau = giua;
        } else {
            cuoi = giua - 1;
        }
    }

    int ngayConLai = static_cast<int>(dich - Ngay(1, 1, dau).doiRaSoNgay());
    int thang = 1;
    while (ngayConLai >= soNgayTrongThang(thang, dau)) {
        ngayConLai -= soNgayTrongThang(thang, dau);
        ++thang;
    }
    return Ngay(ngayConLai + 1, thang, dau);
}

int Ngay::operator-(const Ngay& ngayTruoc) const {
    return static_cast<int>(doiRaSoNgay() - ngayTruoc.doiRaSoNgay());
}

bool Ngay::operator<(const Ngay& khac) const {
    return doiRaSoNgay() < khac.doiRaSoNgay();
}

Ngay::operator std::string() const {
    std::ostringstream output;
    output.imbue(std::locale::classic());
    output << std::setfill('0')
           << std::setw(2) << ngay_ << '/' << std::setw(2) << thang_ << '/'
           << std::setw(4) << nam_;
    return output.str();
}

std::ostream& operator<<(std::ostream& os, const Ngay& d) {
    return os << static_cast<std::string>(d);
}

std::istream& operator>>(std::istream& is, Ngay& d) {
    std::string chuoi;
    if (is >> chuoi) {
        try {
            d = Ngay(chuoi);
        } catch (const std::invalid_argument&) {
            is.setstate(std::ios::failbit);
        }
    }
    return is;
}
