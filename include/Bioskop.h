#ifndef BIOSKOP_H
#define BIOSKOP_H

#include <memory>
#include <string>
#include <vector>
#include "Film.h"
#include "Jadwal.h"
#include "KursiHold.h"
#include "Pelanggan.h"
#include "Pembayaran.h"
#include "Tiket.h"

// Class Bioskop: pusat data dan logika sistem.
// Implementasi dipecah dua file:
//   Bioskop.cpp          -> load/save CSV, pencarian data, tampilan, CRUD film & jadwal
//   BioskopTransaksi.cpp -> pesan, batal, pindah tiket, member, struk
class Bioskop {
private:
    std::string fileFilm, fileJadwal, fileTiket, filePembayaran, filePelanggan, fileHold;
    std::string sesi;                    // pengenal unik tiap program yang berjalan
    std::vector<KursiHold> daftarHold;   // kursi yang sedang ditahan (semua sesi)

    std::vector<Film> daftarFilm;
    std::vector<Jadwal> daftarJadwal;
    std::vector<std::unique_ptr<Tiket>> daftarTiket;
    std::vector<std::unique_ptr<Pembayaran>> daftarPembayaran;
    std::vector<std::unique_ptr<Pelanggan>> daftarPelanggan;
    bool validasiWaktu;

    // --- Penahanan kursi (anti double-booking) ---
    void muatHold(bool senyap);
    void terapkanHold();
    void simpanHold() const;
    long long durasiHold() const;
    void tahanKursi(int idJadwal, const std::vector<std::string>& kursi);
    void lepasHoldSaya();

    // --- Bioskop.cpp ---
    void simpanFilm() const;
    void simpanJadwal() const;
    void simpanTiket() const;
    void simpanPembayaran() const;
    void simpanPelanggan() const;
    bool bentrok(const std::string& studio, const std::string& tanggal, const std::string& jam,
                 int durasi, int abaikanIdJadwal) const;

    // --- BioskopTransaksi.cpp ---
    int cariIndexTiket(const std::string& kode) const;
    std::string buatKodeTiket() const;
    std::string buatIdBayar() const;
    void pastikanBisaDiproses(const Jadwal& j) const;
    std::string bacaKursi(const Jadwal& j, const std::string& prompt,
                          const std::vector<std::string>& sudahDipilih) const;
    void cetakTiket(const Tiket& t) const;
    std::string susunStruk(const Pembayaran& b) const;
    std::string simpanStruk(const Pembayaran& b) const;
    void naikLevelJikaPerlu(int idPelanggan);

public:
    Bioskop(const std::string& fFilm, const std::string& fJadwal, const std::string& fTiket,
            const std::string& fPembayaran, const std::string& fPelanggan,
            const std::string& fHold);

    void setValidasiWaktu(bool aktif);
    void muatSemuaData(bool senyap = false);
    void segarkanData();   // muat ulang semua data dari CSV (selalu data terbaru)
    int jumlahJadwalAktif() const;

    // Akses data (dipakai Laporan & Admin)
    const std::vector<Film>& getFilm() const;
    const std::vector<Jadwal>& getJadwal() const;
    const std::vector<std::unique_ptr<Tiket>>& getTiket() const;
    const std::vector<std::unique_ptr<Pembayaran>>& getPembayaran() const;
    const std::vector<std::unique_ptr<Pelanggan>>& getPelanggan() const;

    Film* cariFilm(int id);
    const Film* cariFilm(int id) const;
    Jadwal* cariJadwal(int id);
    const Jadwal* cariJadwal(int id) const;
    Pelanggan* cariPelanggan(int id);
    Pembayaran* cariPembayaran(const std::string& id);
    const Pembayaran* cariPembayaran(const std::string& id) const;

    // Fitur pelanggan
    void tampilFilm() const;
    void cariFilmByKeyword() const;
    void tampilJadwal() const;
    void tampilDenahKursi() const;
    void pesanTiket();
    void batalkanTiket();
    void pindahTiket();
    void cariTiketSaya() const;
    void cetakUlangStruk() const;
    void daftarMember();
    void cekMember() const;

    // Fitur admin
    void tampilPelanggan() const;
    int tambahFilm(const std::string& judul, const std::string& genre, int durasi, double rating);
    void ubahFilm(int id, const std::string& judul, const std::string& genre, int durasi,
                  double rating);
    void hapusFilm(int id);
    int tambahJadwal(int idFilm, const std::string& studio, const std::string& tanggal,
                     const std::string& jam, double harga, const std::string& tipe);
    void ubahJadwal(int id, const std::string& studio, const std::string& tanggal,
                    const std::string& jam, double harga);
    void hapusJadwal(int id);
};

#endif
