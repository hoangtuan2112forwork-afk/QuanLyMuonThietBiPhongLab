#include "BoMach.h"

#include <stdexcept>

// đổi tình trạng của thiết bị thành chữ để in ra màn hình
static std::string tenTinhTrang(TinhTrang tt) {
    if (tt == TinhTrang::SanSang) {
        return "Sẵn sàng";
    }
    if (tt == TinhTrang::DangMuon) {
        return "Đang mượn";
    }
    return "Bảo trì";
}

// tạo bo mạch mới, báo lỗi nếu vi điều khiển để trống hoặc số chân IO không dương.
// mã, tên, giá trị đã được lớp cha ThietBi kiểm tra.
BoMach::BoMach(const std::string& ma, const std::string& ten, double giaTri,
               const std::string& viDieuKhien, int soChanIO)
    : ThietBi(ma, ten, giaTri), viDieuKhien_(viDieuKhien), soChanIO_(soChanIO) {
    // không tìm thấy ký tự nào khác khoảng trắng nghĩa là chuỗi trống
    if (viDieuKhien.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("Vi điều khiển không được để trống");
    }
    // dấu ; dùng để ngăn cách các cột trong file nên không được nằm trong dữ liệu
    if (viDieuKhien.find(';') != std::string::npos) {
        throw std::invalid_argument("Vi điều khiển không được chứa dấu ;");
    }
    if (soChanIO <= 0) {
        throw std::invalid_argument("Số chân IO phải lớn hơn 0");
    }
}

// trả về tên loại thiết bị
std::string BoMach::loai() const {
    return "Bo mạch";
}

// tiền cọc của bo mạch bằng 30% giá trị
double BoMach::tinhTienCoc() const {
    return getGiaTri() * 0.3;
}

// bo mạch được mượn tối đa 7 ngày
int BoMach::soNgayMuonToiDa() const {
    return 7;
}

// tính phí khi trả = phí trễ hạn + phí hư hỏng.
// mức hư hỏng: 0 là không hư, 1 là hư nhẹ, 2 là hư nặng.
double BoMach::tinhPhiKhiTra(int soNgayTre, int mucHuHong) const {
    double phi = 0;

    // trễ mỗi ngày 10.000đ
    if (soNgayTre > 0) {
        phi += soNgayTre * 10000.0;
    }

    // hư nhẹ đền 30% giá trị, hư nặng đền 100% giá trị
    if (mucHuHong == 1) {
        phi += getGiaTri() * 0.3;
    } else if (mucHuHong >= 2) {
        phi += getGiaTri();
    }

    return phi;
}

// bo mạch hư nhẹ trở lên là phải đưa đi bảo trì
bool BoMach::canBaoTriSauKhiTra(int mucHuHong) const {
    return mucHuHong >= 1;
}

// tạo một bản sao mới của bo mạch này, nơi gọi hàm phải tự delete bản sao
ThietBi* BoMach::nhanBan() const {
    return new BoMach(*this);
}

// in thông tin bo mạch trên một dòng
void BoMach::hienThi(std::ostream& os) const {
    // đổi giá trị sang số nguyên để số lớn không bị in thành dạng 1.5e+06
    long long giaTri = static_cast<long long>(getGiaTri());

    os << loai() << " | " << getMa() << " | " << getTen()
       << " | " << giaTri << " đồng"
       << " | " << tenTinhTrang(getTinhTrang())
       << " | Vi điều khiển: " << viDieuKhien_
       << " | Số chân IO: " << soChanIO_ << "\n";
}

// ghi bo mạch thành một dòng trong file, thứ tự cột giống CamBien của TV1:
// BM;mã;tên;giá trị;tình trạng;số lần mượn;vi điều khiển;số chân IO
void BoMach::ghiFile(std::ostream& os) const {
    os << "BM;" << getMa() << ";" << getTen() << ";"
       << std::to_string(getGiaTri()) << ";"
       << static_cast<int>(getTinhTrang()) << ";" << getSoLanMuon() << ";"
       << viDieuKhien_ << ";" << soChanIO_ << "\n";
}
