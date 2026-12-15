#include "Tiket.h"
#include <iostream>
#include "Exceptions.h"
#include "Util.h"

Tiket::Tiket(const std::string& kode, int idJadwal, const std::string& kursi,
             const std::string& nama, double hargaDasar, const std::string& idBayar)
    : kode(kode), idJadwal(idJadwal), kursi(kursi), namaPelanggan(nama),
      hargaDasar(hargaDasar), idBayar(idBayar) {}

std::string Tiket::getKode() const { return kode; }
int Tiket::getIdJadwal() const { return idJadwal; }
std::string Tiket::getKursi() const { return kursi; }
std::string Tiket::getNama() const { return namaPelanggan; }
double Tiket::getHargaDasar() const { return hargaDasar; }
std::string Tiket::getIdBayar() const { return idBayar; }

void Tiket::setKursi(const std::string& k) { kursi = k; }
void Tiket::setIdJadwal(int id) { idJadwal = id; }

std::string Tiket::toCSV() const {
    return kode + "," + std::to_string(idJadwal) + "," + kursi + "," + namaPelanggan + "," +
           getTipe() + "," + std::to_string(Util::bulat(hargaDasar)) + "," +
           std::to_string(Util::bulat(hitungHarga())) + "," + idBayar;
}

std::unique_ptr<Tiket> Tiket::buat(const std::string& tipe, const std::string& kode,
                                   int idJadwal, const std::string& kursi,
                                   const std::string& nama, double hargaDasar,
                                   const std::string& idBayar) {
    std::string t = Util::toUpper(tipe);
    if (t == "VIP")
        return std::make_unique<TiketVIP>(kode, idJadwal, kursi, nama, hargaDasar, idBayar);
    if (t == "REGULER")
        return std::make_unique<TiketReguler>(kode, idJadwal, kursi, nama, hargaDasar, idBayar);
    throw DataRusakException("tipe tiket tidak dikenal: " + tipe);
}

std::unique_ptr<Tiket> Tiket::fromCSV(const std::vector<std::string>& k) {
    if (k.size() < 8) throw DataRusakException("kolom tiket kurang dari 8");
    return buat(k[4], k[0], std::stoi(k[1]), k[2], k[3], std::stod(k[5]), k[7]);
}

double TiketReguler::hitungHarga() const { return hargaDasar; }
std::string TiketReguler::getTipe() const { return "REGULER"; }

double TiketVIP::hitungHarga() const { return hargaDasar * 1.5 + 10000; }
std::string TiketVIP::getTipe() const { return "VIP"; }

bool operator==(const Tiket& a, const Tiket& b) {
    return a.getIdJadwal() == b.getIdJadwal() && a.getKursi() == b.getKursi();
}

std::ostream& operator<<(std::ostream& os, const Tiket& t) {
    os << t.getKode() << " | kursi " << t.getKursi() << " | " << t.getNama()
       << " | " << t.getTipe() << " | " << Util::formatRupiah(t.hitungHarga());
    return os;
}
