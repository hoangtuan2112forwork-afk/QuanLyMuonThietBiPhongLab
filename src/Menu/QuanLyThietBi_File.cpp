#include "ThietBi.h"
#include "CamBien.h"
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

bool ghiFileThietBi(const string& duongDan, const vector<ThietBi*>& ds) {
    ofstream f(duongDan);
    if (!f.is_open()) return false;
    for (const ThietBi* tb : ds) {
        if (tb != nullptr) tb->ghiFile(f);
    }
    f.close();
    return true;
}

int docFileThietBi(const string& duongDan, vector<ThietBi*>& ds, int& soDongLoi) {
    ifstream f(duongDan);
    if (!f.is_open()) return -1;

    soDongLoi = 0;
    int soDoc = 0;
    string line;
    while (getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        stringstream ss(line);
        string loai, ma, ten, sGia, sTT, sLan, kieuDo, sSoLK, extra;
        if (!getline(ss, loai, ';') || !getline(ss, ma, ';') || !getline(ss, ten, ';') ||
            !getline(ss, sGia, ';') || !getline(ss, sTT, ';') || !getline(ss, sLan, ';') ||
            !getline(ss, kieuDo, ';') || !getline(ss, sSoLK, ';')) {
            // Cho phep dong hop le khong co ';' o cuoi
            ss.clear();
        }
        // Doc lai dung 8 cot
        ss.clear();
        ss.str(line);
        if (!getline(ss, loai, ';') || !getline(ss, ma, ';') || !getline(ss, ten, ';') ||
            !getline(ss, sGia, ';') || !getline(ss, sTT, ';') || !getline(ss, sLan, ';') ||
            !getline(ss, kieuDo, ';') || !getline(ss, sSoLK)) {
            soDongLoi++;
            continue;
        }
        if (getline(ss, extra)) { // du cot
            soDongLoi++;
            continue;
        }

        try {
            size_t idx = 0;
            double gia = stod(sGia, &idx);
            if (idx != sGia.size()) { soDongLoi++; continue; }

            int tt = stoi(sTT, &idx);
            if (idx != sTT.size() || tt < ThietBi::SanSang || tt > ThietBi::BaoTri) {
                soDongLoi++;
                continue;
            }

            int lan = stoi(sLan, &idx);
            if (idx != sLan.size() || lan < 0) { soDongLoi++; continue; }

            int soLK = stoi(sSoLK, &idx);
            if (idx != sSoLK.size()) { soDongLoi++; continue; }

            ThietBi* tb = nullptr;
            if (loai == "CB") tb = new CamBien(ma, ten, gia, kieuDo, soLK);
            if (tb == nullptr) {
                soDongLoi++;
                continue;
            }

            if (tt == ThietBi::DangMuon || tt == ThietBi::BaoTri) {
                tb->guiBaoTri();
            }
            ds.push_back(tb);
            soDoc++;
        } catch (...) {
            soDongLoi++;
        }
    }
    f.close();
    return soDoc;
}