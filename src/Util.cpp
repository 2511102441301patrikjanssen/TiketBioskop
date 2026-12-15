#include "Util.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>

namespace Util {

// ---------- string ----------
std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> hasil;
    std::string item;
    std::stringstream ss(s);
    while (std::getline(ss, item, delim)) hasil.push_back(trim(item));
    return hasil;
}

std::string trim(const std::string& s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == std::string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

std::string toUpper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return s;
}

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}

std::string bersihkanCSV(std::string s) {
    for (char& c : s)
        if (c == ',' || c == ';' || c == '\n' || c == '\r') c = ' ';
    return trim(s);
}

std::string potong(const std::string& s, size_t maks) {
    if (s.size() <= maks) return s;
    if (maks <= 2) return s.substr(0, maks);
    return s.substr(0, maks - 2) + "..";
}

std::string bar(double persen, int lebar) {
    if (persen < 0) persen = 0;
    if (persen > 100) persen = 100;
    int isi = static_cast<int>(std::lround(persen / 100.0 * lebar));
    return "[" + std::string(isi, '#') + std::string(lebar - isi, '.') + "]";
}

// ---------- angka ----------
long long bulat(double nilai) { return std::llround(nilai); }

std::string formatRupiah(double nilai) {
    long long n = bulat(nilai);
    bool negatif = n < 0;
    if (negatif) n = -n;
    std::string angka = std::to_string(n);
    std::string hasil;
    int hitung = 0;
    for (int i = static_cast<int>(angka.size()) - 1; i >= 0; --i) {
        hasil.insert(hasil.begin(), angka[i]);
        if (++hitung % 3 == 0 && i > 0) hasil.insert(hasil.begin(), '.');
    }
    return std::string("Rp ") + (negatif ? "-" : "") + hasil;
}

// ---------- tanggal & jam ----------
bool tanggalValid(const std::string& s) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    for (size_t i = 0; i < s.size(); ++i)
        if (i != 4 && i != 7 && !std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    int y = std::stoi(s.substr(0, 4));
    int m = std::stoi(s.substr(5, 2));
    int d = std::stoi(s.substr(8, 2));
    if (m < 1 || m > 12 || d < 1) return false;
    static const int hari[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maks = hari[m - 1];
    bool kabisat = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    if (m == 2 && kabisat) maks = 29;
    return d <= maks;
}

bool jamValid(const std::string& s) {
    if (s.size() != 5 || s[2] != ':') return false;
    for (size_t i = 0; i < s.size(); ++i)
        if (i != 2 && !std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    int h = std::stoi(s.substr(0, 2));
    int m = std::stoi(s.substr(3, 2));
    return h < 24 && m < 60;
}

int menitDariJam(const std::string& jam) {
    return std::stoi(jam.substr(0, 2)) * 60 + std::stoi(jam.substr(3, 2));
}

std::string sekarang() {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", lt);
    return buf;
}

long long epoch() { return static_cast<long long>(std::time(nullptr)); }

std::string jamDetik(long long e) {
    std::time_t t = static_cast<std::time_t>(e);
    std::tm* lt = std::localtime(&t);
    char buf[10];
    std::strftime(buf, sizeof(buf), "%H:%M:%S", lt);
    return buf;
}

// ---------- input ----------
std::string bacaLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\n[Input berakhir, program keluar]\n";
        std::exit(0);
    }
    return trim(line);
}

int bacaInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::string line = bacaLine(prompt);
        try {
            size_t pos = 0;
            int v = std::stoi(line, &pos);
            if (pos == line.size() && v >= minVal && v <= maxVal) return v;
        } catch (...) {}
        std::cout << "Input tidak valid. Masukkan angka " << minVal << " - " << maxVal << ".\n";
    }
}

double bacaDouble(const std::string& prompt, double minVal, double maxVal) {
    while (true) {
        std::string line = bacaLine(prompt);
        std::replace(line.begin(), line.end(), ',', '.');
        try {
            size_t pos = 0;
            double v = std::stod(line, &pos);
            if (pos == line.size() && v >= minVal && v <= maxVal) return v;
        } catch (...) {}
        std::cout << "Input tidak valid. Masukkan angka " << minVal << " - " << maxVal << ".\n";
    }
}

bool bacaYaTidak(const std::string& prompt) {
    while (true) {
        std::string s = toUpper(bacaLine(prompt + " (Y/N): "));
        if (s == "Y" || s == "YA") return true;
        if (s == "N" || s == "T" || s == "TIDAK") return false;
        std::cout << "Jawab Y atau N.\n";
    }
}

std::string bacaTanggal(const std::string& prompt) {
    while (true) {
        std::string s = bacaLine(prompt);
        if (tanggalValid(s)) return s;
        std::cout << "Format tanggal salah / tidak ada di kalender. Gunakan YYYY-MM-DD.\n";
    }
}

std::string bacaJam(const std::string& prompt) {
    while (true) {
        std::string s = bacaLine(prompt);
        if (jamValid(s)) return s;
        std::cout << "Format jam salah. Gunakan HH:MM (00:00 - 23:59).\n";
    }
}

} // namespace Util
