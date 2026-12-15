#include "Laporan.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include "Util.h"

using namespace std;

Laporan::Laporan(const Bioskop& b) : bioskop(b) {}

void Laporan::ringkasan() const {
    double pendapatan = 0;
    for (const auto& p : bioskop.getPembayaran()) pendapatan += p->getNetto();
    double isi = 0, kapasitas = 0;
    for (const auto& j : bioskop.getJadwal()) {
        isi += j.jumlahKursiTerisi();
        kapasitas += Jadwal::KAPASITAS;
    }
    cout << "\n=== RINGKASAN ===\n"
         << "Film                : " << bioskop.getFilm().size() << "\n"
         << "Jadwal              : " << bioskop.getJadwal().size() << "\n"
         << "Tiket aktif         : " << bioskop.getTiket().size() << "\n"
         << "Transaksi           : " << bioskop.getPembayaran().size() << "\n"
         << "Member              : " << bioskop.getPelanggan().size() << "\n"
         << "Pendapatan bersih   : " << Util::formatRupiah(pendapatan) << "\n"
         << "Rata-rata keterisian: " << fixed << setprecision(1)
         << (kapasitas > 0 ? isi / kapasitas * 100 : 0) << "%\n";
}

void Laporan::pendapatanPerFilm() const {
    map<int, double> netto;
    map<int, int> jumlah;
    for (const auto& t : bioskop.getTiket()) {
        const Jadwal* j = bioskop.cariJadwal(t->getIdJadwal());
        if (!j) continue;
        const Pembayaran* b = bioskop.cariPembayaran(t->getIdBayar());
        double rasio = b ? b->rasioNetto() : 1.0;   // harga tiket setelah diskon member
        netto[j->getIdFilm()] += t->hitungHarga() * rasio;
        jumlah[j->getIdFilm()]++;
    }
    cout << "\n=== PENDAPATAN TIKET PER FILM (setelah diskon) ===\n";
    cout << left << setw(30) << "Film" << setw(8) << "Tiket" << "Pendapatan\n";
    cout << string(55, '-') << "\n";
    double total = 0;
    for (const auto& f : bioskop.getFilm()) {
        cout << left << setw(30) << Util::potong(f.getJudul(), 28) << setw(8) << jumlah[f.getId()]
             << Util::formatRupiah(netto[f.getId()]) << "\n";
        total += netto[f.getId()];
    }
    cout << string(55, '-') << "\n" << left << setw(38) << "TOTAL" << Util::formatRupiah(total) << "\n";
}

void Laporan::pendapatanPerHari() const {
    map<string, double> perHari;
    map<string, int> transaksi;
    for (const auto& p : bioskop.getPembayaran()) {
        string tgl = p->getTanggal().substr(0, 10);
        perHari[tgl] += p->getNetto();
        transaksi[tgl]++;
    }
    cout << "\n=== PENDAPATAN BERSIH PER HARI TRANSAKSI (termasuk biaya layanan, setelah refund) ===\n";
    cout << left << setw(14) << "Tanggal" << setw(12) << "Transaksi" << "Pendapatan\n";
    cout << string(50, '-') << "\n";
    if (perHari.empty()) cout << "(belum ada transaksi)\n";
    double total = 0;
    for (const auto& [tgl, nilai] : perHari) {
        cout << left << setw(14) << tgl << setw(12) << transaksi[tgl] << Util::formatRupiah(nilai) << "\n";
        total += nilai;
    }
    cout << string(50, '-') << "\n" << left << setw(26) << "TOTAL" << Util::formatRupiah(total) << "\n";
}

void Laporan::filmTerlaris() const {
    map<int, int> jumlah;
    for (const auto& t : bioskop.getTiket()) {
        const Jadwal* j = bioskop.cariJadwal(t->getIdJadwal());
        if (j) jumlah[j->getIdFilm()]++;
    }
    vector<pair<const Film*, int>> urut;
    for (const auto& f : bioskop.getFilm()) urut.push_back({&f, jumlah[f.getId()]});
    sort(urut.begin(), urut.end(), [](const auto& a, const auto& b) {
        return a.second != b.second ? a.second > b.second : *a.first < *b.first;
    });
    int maks = urut.empty() ? 0 : urut.front().second;

    cout << "\n=== FILM TERLARIS (berdasarkan tiket aktif) ===\n";
    int no = 1;
    for (const auto& [film, n] : urut) {
        cout << right << setw(2) << no++ << ". " << left << setw(28) << Util::potong(film->getJudul(), 26)
             << Util::bar(maks > 0 ? 100.0 * n / maks : 0, 20) << " " << n << " tiket\n";
    }
}

void Laporan::keterisianStudio() const {
    cout << "\n=== KETERISIAN STUDIO PER JADWAL ===\n";
    cout << left << setw(4) << "ID" << setw(24) << "Film" << setw(13) << "Studio"
         << setw(18) << "Waktu" << setw(9) << "Terisi" << "Persentase\n";
    cout << string(90, '-') << "\n";
    for (const auto& j : bioskop.getJadwal()) {
        const Film* f = bioskop.cariFilm(j.getIdFilm());
        double persen = 100.0 * j.jumlahKursiTerisi() / Jadwal::KAPASITAS;
        cout << left << setw(4) << j.getId() << setw(24) << (f ? Util::potong(f->getJudul(), 22) : "-")
             << setw(13) << j.getStudio() << setw(18) << j.waktu()
             << setw(9) << (to_string(j.jumlahKursiTerisi()) + "/" + to_string(Jadwal::KAPASITAS))
             << Util::bar(persen, 20) << " " << fixed << setprecision(0) << persen << "%\n";
    }
}
