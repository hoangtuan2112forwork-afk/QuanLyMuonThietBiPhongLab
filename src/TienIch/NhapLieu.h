#ifndef NHAPLIEU_H
#define NHAPLIEU_H

#include <string>

#include "../ThongKe/Ngay.h"

// Các hàm hỏi và đọc dữ liệu từ bàn phím, dùng chung cho mọi menu.
// Gõ sai thì hỏi lại, nên giá trị trả về luôn đúng kiểu.
std::string nhapChuoi(const std::string& cauHoi);
double nhapSoThuc(const std::string& cauHoi);
int nhapSoNguyen(const std::string& cauHoi);
Ngay nhapNgay(const std::string& cauHoi);

#endif
