#include "Pembayaran.h"
#include <algorithm>
#include <iostream>
#include "Exceptions.h"
#include "Util.h"

Pembayaran::Pembayaran(const std::string& id, const std::string& tanggal, int idPelanggan,
                       const std::string& nama, double subtotal, double diskon)
    : id(id), tanggal(tanggal), idPelanggan(idPelanggan), namaPelanggan(nama),
      subtotal(subtotal), diskon(diskon), biayaAdmin(0), total(subtotal - diskon),
      refund(0), status("LUNAS") {}

void Pembayaran::hitungTotal() {
    biayaAdmin = hitungBiaya(subtotal - diskon);
    total = subtotal - diskon + biayaAdmin;
}

void Pembayaran::tambahKodeTiket(const std::string& kode) { kodeTiket.push_back(kode); }

double Pembayaran::rasioNetto() const {
    return subtotal > 0 ? (subtotal - diskon) / subtotal : 0.0;
}

double Pembayaran::hitungRefund(double hargaTiket) const {
    // Refund = harga tiket setelah diskon. Biaya layanan tidak dikembalikan.
    return static_cast<double>(Util::bulat(hargaTiket * rasioNetto()));
}

double Pembayaran::terapkanRefund(const std::string& kode, double hargaTiket) {
    double r = hitungRefund(hargaTiket);
    refund += r;
    kodeTiket.erase(std::remove(kodeTiket.begin(), kodeTiket.end(), kode), kodeTiket.end());
    status = kodeTiket.empty() ? "DIBATALKAN" : "REFUND_SEBAGIAN";
    return r;
}

double Pembayaran::getNetto() const { return total - refund; }

void Pembayaran::setRincian(double biaya, double t, double r, const std::string& s,
                            const std::vector<std::string>& kode) {
    biayaAdmin = biaya;
    total = t;
    refund = r;
    status = s;
    kodeTiket = kode;
}

std::string Pembayaran::getId() const { return id; }
std::string Pembayaran::getTanggal() const { return tanggal; }
int Pembayaran::getIdPelanggan() const { return idPelanggan; }
std::string Pembayaran::getNama() const { return namaPelanggan; }
const std::vector<std::string>& Pembayaran::getKodeTiket() const { return kodeTiket; }
double Pembayaran::getSubtotal() const { return subtotal; }
double Pembayaran::getDiskon() const { return diskon; }
double Pembayaran::getBiayaAdmin() const { return biayaAdmin; }
double Pembayaran::getTotal() const { return total; }
double Pembayaran::getRefund() const { return refund; }
std::string Pembayaran::getStatus() const { return status; }

std::string Pembayaran::toCSV() const {
    std::string kode;
    for (size_t i = 0; i < kodeTiket.size(); ++i) kode += (i ? ";" : "") + kodeTiket[i];
    return id + "," + tanggal + "," + std::to_string(idPelanggan) + "," + namaPelanggan + "," +
           getMetode() + "," + kode + "," + std::to_string(Util::bulat(subtotal)) + "," +
           std::to_string(Util::bulat(diskon)) + "," + std::to_string(Util::bulat(biayaAdmin)) +
           "," + std::to_string(Util::bulat(total)) + "," +
           std::to_string(Util::bulat(refund)) + "," + status;
}

std::unique_ptr<Pembayaran> Pembayaran::buat(const std::string& metode, const std::string& id,
                                             const std::string& tanggal, int idPelanggan,
                                             const std::string& nama, double subtotal,
                                             double diskon) {
    std::string m = Util::toUpper(metode);
    if (m == "TUNAI")
        return std::make_unique<PembayaranTunai>(id, tanggal, idPelanggan, nama, subtotal, diskon);
    if (m == "QRIS")
        return std::make_unique<PembayaranQRIS>(id, tanggal, idPelanggan, nama, subtotal, diskon);
    if (m == "TRANSFER")
        return std::make_unique<PembayaranTransfer>(id, tanggal, idPelanggan, nama, subtotal, diskon);
    throw DataRusakException("metode pembayaran tidak dikenal: " + metode);
}

std::unique_ptr<Pembayaran> Pembayaran::fromCSV(const std::vector<std::string>& k) {
    if (k.size() < 12) throw DataRusakException("kolom pembayaran kurang dari 12");
    auto p = buat(k[4], k[0], k[1], std::stoi(k[2]), k[3], std::stod(k[6]), std::stod(k[7]));
    p->setRincian(std::stod(k[8]), std::stod(k[9]), std::stod(k[10]), k[11], Util::split(k[5], ';'));
    return p;
}

// ---------- Tunai ----------
double PembayaranTunai::hitungBiaya(double) const { return 0; }
std::string PembayaranTunai::getMetode() const { return "TUNAI"; }

void PembayaranTunai::proses() const {
    std::cout << "\n[TUNAI] Total yang harus dibayar: " << Util::formatRupiah(total) << "\n";
    while (true) {
        int uang = Util::bacaInt("Uang diterima (0 = batal): ", 0, 1000000000);
        if (uang == 0) throw PembayaranGagalException("Pembayaran tunai dibatalkan.");
        if (uang < total) {
            std::cout << "Uang kurang " << Util::formatRupiah(total - uang) << ".\n";
            continue;
        }
        std::cout << "Kembalian: " << Util::formatRupiah(uang - total) << "\n";
        return;
    }
}

// ---------- QRIS ----------
double PembayaranQRIS::hitungBiaya(double jumlah) const {
    return static_cast<double>(Util::bulat(jumlah * 0.007));
}
std::string PembayaranQRIS::getMetode() const { return "QRIS"; }

void PembayaranQRIS::proses() const {
    std::cout << "\n[QRIS] Scan kode berikut untuk membayar " << Util::formatRupiah(total) << "\n"
              << "  +--------------------+\n"
              << "  | ##  ##  ####  ##   |\n"
              << "  | ##  ##  #  #  ##   |\n"
              << "  | ####    ####  ###  |\n"
              << "  | ##  ##  ##  # ##   |\n"
              << "  | ##  ##  ####  ##   |\n"
              << "  +--------------------+\n";
    std::string s = Util::bacaLine("Setelah membayar tekan Enter (ketik B untuk batal): ");
    if (Util::toUpper(s) == "B") throw PembayaranGagalException("Pembayaran QRIS dibatalkan.");
    std::cout << "Pembayaran QRIS diterima.\n";
}

// ---------- Transfer ----------
double PembayaranTransfer::hitungBiaya(double) const { return 2500; }
std::string PembayaranTransfer::getMetode() const { return "TRANSFER"; }

void PembayaranTransfer::proses() const {
    std::string va = "8808" + std::string(8, '0') + id.substr(3);
    std::cout << "\n[TRANSFER] Transfer " << Util::formatRupiah(total)
              << " ke Virtual Account: " << va << "\n";
    if (!Util::bacaYaTidak("Sudah transfer?"))
        throw PembayaranGagalException("Pembayaran transfer dibatalkan.");
    std::cout << "Transfer terkonfirmasi.\n";
}

void Pembayaran::setId(const std::string& v) { id = v; }
