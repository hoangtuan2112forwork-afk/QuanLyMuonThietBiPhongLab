#ifndef DOCFILE_H
#define DOCFILE_H

#include <string>
#include <vector>

// Các hàm tách và đổi dữ liệu đọc từ file, dùng chung cho mọi lớp có docFile().
// Hai hàm đổi số ném lỗi nếu chuỗi không phải là số hoặc có ký tự thừa.
std::vector<std::string> tachCot(const std::string& dong);
double doiSoThuc(const std::string& s);
int doiSoNguyen(const std::string& s);

#endif
