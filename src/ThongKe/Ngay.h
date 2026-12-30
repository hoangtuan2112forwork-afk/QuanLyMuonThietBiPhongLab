#ifndef NGAY_H
#define NGAY_H

#include <iosfwd>
#include <string>

class Ngay {
public:
    static const int NAM_TOI_DA = 9999;

    Ngay();
    Ngay(int ngay, int thang, int nam);
    Ngay(const std::string& chuoi);

    static bool hopLe(int ngay, int thang, int nam);
    int getNgay() const;
    int getThang() const;
    int getNam() const;

    Ngay& operator++();
    Ngay operator+(int soNgay) const;
    int operator-(const Ngay& ngayTruoc) const;
    bool operator<(const Ngay& khac) const;
    operator std::string() const;

    friend std::ostream& operator<<(std::ostream& os, const Ngay& d);
    friend std::istream& operator>>(std::istream& is, Ngay& d);

private:
    int ngay_;
    int thang_;
    int nam_;

    static int soNgayTrongThang(int thang, int nam);
    long doiRaSoNgay() const;
};

#endif
