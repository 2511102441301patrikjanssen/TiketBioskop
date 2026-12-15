#ifndef CSVMANAGER_H
#define CSVMANAGER_H

#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <vector>
#include "Exceptions.h"
#include "Util.h"

// CSVManager: pembaca/penulis CSV generik (template).
// Cukup beri "cara mengubah baris -> objek" dan "objek -> baris".
class CSVManager {
public:
    // Baca file CSV (baris pertama = header) menjadi vector<T>.
    // Baris yang rusak dilewati dengan peringatan.
    template <typename T>
    static std::vector<T> muat(const std::string& namaFile,
                               const std::function<T(const std::vector<std::string>&)>& parser,
                               bool senyap = false) {
        std::vector<T> hasil;
        std::ifstream in(namaFile);
        if (!in) {
            if (senyap) return hasil;
            std::cout << "[!] File " << namaFile << " tidak ditemukan, mulai dari data kosong.\n";
            return hasil;
        }
        std::string baris;
        int no = 1;
        std::getline(in, baris);  // header
        while (std::getline(in, baris)) {
            ++no;
            if (Util::trim(baris).empty()) continue;
            try {
                hasil.push_back(parser(Util::split(baris)));
            } catch (const std::exception& e) {
                if (!senyap) std::cout << "[!] " << namaFile << " baris " << no
                          << " dilewati: " << e.what() << "\n";
            }
        }
        return hasil;
    }

    // Tulis vector<T> ke file CSV lengkap dengan header.
    template <typename T>
    static void simpan(const std::string& namaFile, const std::string& header,
                       const std::vector<T>& data,
                       const std::function<std::string(const T&)>& keBaris) {
        std::ofstream out(namaFile);
        if (!out) throw BioskopException("Gagal menulis file " + namaFile);
        out << header << "\n";
        for (const auto& item : data) out << keBaris(item) << "\n";
    }
};

#endif
