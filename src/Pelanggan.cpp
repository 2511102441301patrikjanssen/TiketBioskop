#include "Pelanggan.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include "Exceptions.h"
#include "Util.h"

Pelanggan::Pelanggan(int id, const std::string& nama, const std::string& telepon,
                     double totalBelanja)
    : id(id), nama(nama), telepon(telepon), totalBelanja(totalBelanja) {}

double Pelanggan::hitungDiskon(double jumlah) const {
    return static_cast<double>(Util::bulat(jumlah * diskonPersen()));
}

int Pelanggan::getId() const { return id; }
std::string Pelanggan::getNama() const { return nama; }
std::string Pelanggan::getTelepon() const { return telepon; }
double Pelanggan::getTotalBelanja() const { return totalBelanja; }

void Pelanggan::tambahBelanja(double jumlah) { totalBelanja += jumlah; }
void Pelanggan::kurangiBelanja(double jumlah) {
    totalBelanja -= jumlah;
    if (totalBelanja < 0) totalBelanja = 0;
}

std::string Pelanggan::toCSV() const {
    return std::to_string(id) + "," + nama + "," + getTipe() + "," + telepon + "," +
           std::to_string(Util::bulat(totalBelanja));
}

std::string Pelanggan::tipeUntukBelanja(double total) {
    if (total >= BATAS_GOLD) return "GOLD";
    if (total >= BATAS_SILVER) return "SILVER";
    return "BIASA";
}

std::unique_ptr<Pelanggan> Pelanggan::buat(const std::string& tipe, int id,
                                           const std::string& nama, const std::string& telepon,
                                           double totalBelanja) {
    std::string t = Util::toUpper(tipe);
    if (t == "GOLD") return std::make_unique<PelangganGold>(id, nama, telepon, totalBelanja);
    if (t == "SILVER") return std::make_unique<PelangganSilver>(id, nama, telepon, totalBelanja);
    if (t == "BIASA") return std::make_unique<PelangganBiasa>(id, nama, telepon, totalBelanja);
    throw DataRusakException("tipe member tidak dikenal: " + tipe);
}

std::unique_ptr<Pelanggan> Pelanggan::fromCSV(const std::vector<std::string>& k) {
    if (k.size() < 5) throw DataRusakException("kolom pelanggan kurang dari 5");
    return buat(k[2], std::stoi(k[0]), k[1], k[3], std::stod(k[4]));
}

double PelangganBiasa::diskonPersen() const { return 0.0; }
std::string PelangganBiasa::getTipe() const { return "BIASA"; }
int PelangganBiasa::getLevel() const { return 0; }

double PelangganSilver::diskonPersen() const { return 0.05; }
std::string PelangganSilver::getTipe() const { return "SILVER"; }
int PelangganSilver::getLevel() const { return 1; }

double PelangganGold::diskonPersen() const { return 0.10; }
std::string PelangganGold::getTipe() const { return "GOLD"; }
int PelangganGold::getLevel() const { return 2; }

std::ostream& operator<<(std::ostream& os, const Pelanggan& p) {
    auto flagLama = os.flags();
    os << std::left << std::setw(5) << p.getId()
       << std::setw(20) << Util::potong(p.getNama(), 18)
       << std::setw(9) << p.getTipe()
       << std::setw(8) << (std::to_string(static_cast<int>(p.diskonPersen() * 100)) + "%")
       << std::setw(16) << p.getTelepon()
       << Util::formatRupiah(p.getTotalBelanja());
    os.flags(flagLama);
    return os;
}
