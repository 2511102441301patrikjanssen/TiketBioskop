#ifndef UTIL_H
#define UTIL_H

#include <string>
#include <vector>

// Fungsi-fungsi bantu (utility): string, waktu, dan input pengguna
namespace Util {
    // --- string ---
    std::vector<std::string> split(const std::string& s, char delim = ',');
    std::string trim(const std::string& s);
    std::string toUpper(std::string s);
    std::string toLower(std::string s);
    std::string bersihkanCSV(std::string s);                 // buang , ; dan newline
    std::string potong(const std::string& s, size_t maks);   // potong untuk tabel
    std::string bar(double persen, int lebar = 20);          // [####......]

    // --- angka ---
    long long bulat(double nilai);
    std::string formatRupiah(double nilai);

    // --- tanggal & jam ---
    bool tanggalValid(const std::string& s);   // YYYY-MM-DD
    bool jamValid(const std::string& s);       // HH:MM
    int menitDariJam(const std::string& jam);  // "13:30" -> 810
    std::string sekarang();                    // "YYYY-MM-DD HH:MM"
    long long epoch();                         // detik sejak 1970
    std::string jamDetik(long long epoch);     // "HH:MM:SS"

    // --- input ---
    std::string bacaLine(const std::string& prompt);
    int bacaInt(const std::string& prompt, int minVal, int maxVal);
    double bacaDouble(const std::string& prompt, double minVal, double maxVal);
    bool bacaYaTidak(const std::string& prompt);
    std::string bacaTanggal(const std::string& prompt);
    std::string bacaJam(const std::string& prompt);
}

#endif
