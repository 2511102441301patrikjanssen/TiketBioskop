#include "Jadwal.h"
#include <iostream>
#include "Exceptions.h"
#include "Util.h"

Jadwal::Jadwal(int id, int idFilm, const std::string& studio,
               const std::string& tanggal, const std::string& jam,
               double harga, const std::string& tipe)
    : id(id), idFilm(idFilm), studio(studio), tanggal(tanggal),
      jam(jam), harga(harga), tipe(tipe) {}

int Jadwal::getId() const { return id; }
int Jadwal::getIdFilm() const { return idFilm; }
std::string Jadwal::getStudio() const { return studio; }
std::string Jadwal::getTanggal() const { return tanggal; }
std::string Jadwal::getJam() const { return jam; }
double Jadwal::getHarga() const { return harga; }
std::string Jadwal::getTipe() const { return tipe; }
std::string Jadwal::waktu() const { return tanggal + " " + jam; }

void Jadwal::setStudio(const std::string& v) { studio = v; }
void Jadwal::setTanggal(const std::string& v) { tanggal = v; }
void Jadwal::setJam(const std::string& v) { jam = v; }
void Jadwal::setHarga(double v) { harga = v; }

bool Jadwal::sudahLewat(const std::string& sekarang) const {
    // format YYYY-MM-DD HH:MM bisa dibandingkan sebagai string
    return waktu() <= sekarang;
}

bool Jadwal::kursiValid(const std::string& k) const {
    if (k.size() < 2 || k.size() > 3) return false;
    char baris = k[0];
    if (baris < 'A' || baris >= 'A' + BARIS) return false;
    try {
        size_t pos = 0;
        int kol = std::stoi(k.substr(1), &pos);
        return pos == k.size() - 1 && kol >= 1 && kol <= KOLOM;
    } catch (...) {
        return false;
    }
}

bool Jadwal::kursiTersedia(const std::string& k) const {
    return kursiValid(k) && kursiTerisi.find(k) == kursiTerisi.end() &&
           kursiTahan.find(k) == kursiTahan.end();
}

void Jadwal::isiKursi(const std::string& k) {
    if (!kursiValid(k)) throw KursiTidakValidException(k);
    if (!kursiTerisi.insert(k).second) throw KursiTerisiException(k);
}

void Jadwal::kosongkanKursi(const std::string& k) { kursiTerisi.erase(k); }

int Jadwal::jumlahKursiTerisi() const { return static_cast<int>(kursiTerisi.size()); }
void Jadwal::setKursiTahan(const std::set<std::string>& tahan) { kursiTahan = tahan; }

bool Jadwal::kursiDitahan(const std::string& k) const {
    return kursiTahan.count(k) && !kursiTerisi.count(k);
}

int Jadwal::jumlahKursiKosong() const {
    int tahan = 0;
    for (const auto& k : kursiTahan) if (!kursiTerisi.count(k)) ++tahan;
    return KAPASITAS - jumlahKursiTerisi() - tahan;
}

void Jadwal::tampilDenah() const {
    std::cout << "\n          [ L A Y A R ]\n    ";
    for (int c = 1; c <= KOLOM; ++c) std::cout << " " << c << "  ";
    std::cout << "\n";
    for (int r = 0; r < BARIS; ++r) {
        char huruf = static_cast<char>('A' + r);
        std::cout << " " << huruf << "  ";
        for (int c = 1; c <= KOLOM; ++c) {
            std::string k = std::string(1, huruf) + std::to_string(c);
            std::cout << (kursiTerisi.count(k) ? "[X] " : kursiTahan.count(k) ? "[~] " : "[ ] ");
        }
        std::cout << "\n";
    }
    std::cout << "\n [ ] kosong   [X] terisi   [~] ditahan pembeli lain   (tersedia " << jumlahKursiKosong() << " kursi)\n";
}

std::string Jadwal::toCSV() const {
    return std::to_string(id) + "," + std::to_string(idFilm) + "," + studio + "," +
           tanggal + "," + jam + "," + std::to_string(Util::bulat(harga)) + "," + tipe;
}

Jadwal Jadwal::fromCSV(const std::vector<std::string>& k) {
    if (k.size() < 7) throw DataRusakException("kolom jadwal kurang dari 7");
    if (!Util::tanggalValid(k[3])) throw DataRusakException("tanggal jadwal tidak valid: " + k[3]);
    if (!Util::jamValid(k[4])) throw DataRusakException("jam jadwal tidak valid: " + k[4]);
    return Jadwal(std::stoi(k[0]), std::stoi(k[1]), k[2], k[3], k[4],
                  std::stod(k[5]), Util::toUpper(k[6]));
}

bool operator<(const Jadwal& a, const Jadwal& b) { return a.waktu() < b.waktu(); }
