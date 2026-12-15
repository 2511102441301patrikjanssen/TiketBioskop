#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include "Bioskop.h"
#include "Exceptions.h"
#include "Util.h"

using namespace std;

// ---------- Helper ----------
int Bioskop::cariIndexTiket(const string& kode) const {
    for (size_t i = 0; i < daftarTiket.size(); ++i)
        if (Util::toUpper(daftarTiket[i]->getKode()) == Util::toUpper(kode))
            return static_cast<int>(i);
    return -1;
}

string Bioskop::buatKodeTiket() const {
    int maks = 0;
    for (const auto& t : daftarTiket) {
        try { maks = max(maks, stoi(t->getKode().substr(3))); } catch (...) {}
    }
    ostringstream ss;
    ss << "TKT" << setw(4) << setfill('0') << (maks + 1);
    return ss.str();
}

string Bioskop::buatIdBayar() const {
    int maks = 0;
    for (const auto& p : daftarPembayaran) {
        try { maks = max(maks, stoi(p->getId().substr(3))); } catch (...) {}
    }
    ostringstream ss;
    ss << "BYR" << setw(4) << setfill('0') << (maks + 1);
    return ss.str();
}

void Bioskop::pastikanBisaDiproses(const Jadwal& j) const {
    if (validasiWaktu && j.sudahLewat(Util::sekarang())) throw JadwalLewatException();
}

string Bioskop::bacaKursi(const Jadwal& j, const string& prompt,
                          const vector<string>& sudahDipilih) const {
    while (true) {
        string k = Util::toUpper(Util::bacaLine(prompt));
        if (k == "0") return "";
        try {
            if (!j.kursiValid(k)) throw KursiTidakValidException(k);
            if (j.kursiDitahan(k)) throw KursiDitahanException(k);
            if (!j.kursiTersedia(k)) throw KursiTerisiException(k);
            if (find(sudahDipilih.begin(), sudahDipilih.end(), k) != sudahDipilih.end())
                throw OperasiDitolakException("Kursi " + k + " sudah Anda pilih.");
            return k;
        } catch (const BioskopException& e) {
            cout << "  " << e.what() << "\n";
        }
    }
}

void Bioskop::cetakTiket(const Tiket& t) const {
    const Jadwal* j = cariJadwal(t.getIdJadwal());
    const Film* f = j ? cariFilm(j->getIdFilm()) : nullptr;
    cout << "  +----------------------------------------+\n"
         << "  | Kode    : " << t.getKode() << "\n"
         << "  | Nama    : " << t.getNama() << "\n"
         << "  | Film    : " << (f ? f->getJudul() : "-") << "\n";
    if (j) {
        cout << "  | Studio  : " << j->getStudio() << " (" << t.getTipe() << ")\n"
             << "  | Waktu   : " << j->getTanggal() << " " << j->getJam() << "\n";
    }
    cout << "  | Kursi   : " << t.getKursi() << "\n"
         << "  | Harga   : " << Util::formatRupiah(t.hitungHarga()) << "\n"
         << "  | Bayar   : " << t.getIdBayar() << "\n"
         << "  +----------------------------------------+\n";
}

// ---------- Struk ----------
static string barisStruk(const string& label, const string& nilai, size_t lebar = 42) {
    size_t sp = lebar > label.size() + nilai.size() ? lebar - label.size() - nilai.size() : 1;
    return label + string(sp, ' ') + nilai + "\n";
}

string Bioskop::susunStruk(const Pembayaran& b) const {
    ostringstream os;
    string dobel(42, '='), tunggal(42, '-');
    os << dobel << "\n"
       << "            BIOSKOP NUSANTARA\n"
       << "           STRUK PEMBAYARAN\n"
       << dobel << "\n"
       << "ID Bayar : " << b.getId() << "\n"
       << "Tanggal  : " << b.getTanggal() << "\n"
       << "Pemesan  : " << b.getNama()
       << (b.getIdPelanggan() ? " (member #" + to_string(b.getIdPelanggan()) + ")" : "") << "\n"
       << "Metode   : " << b.getMetode() << "\n"
       << tunggal << "\n";

    for (const string& kode : b.getKodeTiket()) {
        int idx = cariIndexTiket(kode);
        if (idx < 0) continue;
        const Tiket& t = *daftarTiket[idx];
        const Jadwal* j = cariJadwal(t.getIdJadwal());
        const Film* f = j ? cariFilm(j->getIdFilm()) : nullptr;
        os << kode << "  " << (f ? f->getJudul() : "-") << "\n";
        if (j) os << "         " << j->getStudio() << " | " << j->waktu() << "\n";
        os << barisStruk("         Kursi " + t.getKursi() + " (" + t.getTipe() + ")",
                         Util::formatRupiah(t.hitungHarga()));
    }
    os << tunggal << "\n"
       << barisStruk("Subtotal", Util::formatRupiah(b.getSubtotal()))
       << barisStruk("Diskon member", "-" + Util::formatRupiah(b.getDiskon()))
       << barisStruk("Biaya layanan", Util::formatRupiah(b.getBiayaAdmin()))
       << barisStruk("TOTAL", Util::formatRupiah(b.getTotal()));
    if (b.getRefund() > 0) os << barisStruk("Refund", "-" + Util::formatRupiah(b.getRefund()));
    os << tunggal << "\n"
       << "Status   : " << b.getStatus() << "\n"
       << dobel << "\n"
       << "     Terima kasih, selamat menonton!\n";
    return os.str();
}

string Bioskop::simpanStruk(const Pembayaran& b) const {
    namespace fs = std::filesystem;
    try {
        fs::create_directories("struk");
    } catch (const exception& e) {
        throw BioskopException(string("Gagal membuat folder struk: ") + e.what());
    }
    string path = "struk/STRUK_" + b.getId() + ".txt";
    ofstream out(path);
    if (!out) throw BioskopException("Gagal menulis " + path);
    out << susunStruk(b);
    return path;
}

void Bioskop::cetakUlangStruk() const {
    string id = Util::bacaLine("\nMasukkan ID pembayaran (contoh BYR0001): ");
    const Pembayaran* b = cariPembayaran(id);
    if (!b) throw DataTidakDitemukanException("Pembayaran", id);
    cout << "\n" << susunStruk(*b);
    cout << "Struk disimpan ke: " << simpanStruk(*b) << "\n";
}

// ---------- Member ----------
void Bioskop::naikLevelJikaPerlu(int idPelanggan) {
    for (auto& p : daftarPelanggan) {
        if (p->getId() != idPelanggan) continue;
        auto baru = Pelanggan::buat(Pelanggan::tipeUntukBelanja(p->getTotalBelanja()), p->getId(),
                                    p->getNama(), p->getTelepon(), p->getTotalBelanja());
        if (baru->getLevel() > p->getLevel()) {
            cout << "\n*** Selamat! Level member naik: " << p->getTipe() << " -> "
                 << baru->getTipe() << " (diskon "
                 << static_cast<int>(baru->diskonPersen() * 100) << "%) ***\n";
            p = move(baru);   // ganti objek: pemanggilan diskon otomatis ikut level baru
        }
        return;
    }
}

void Bioskop::daftarMember() {
    string nama = Util::bersihkanCSV(Util::bacaLine("\nNama lengkap: "));
    if (nama.empty()) throw InputTidakValidException("Nama tidak boleh kosong.");
    string telp = Util::bersihkanCSV(Util::bacaLine("No. telepon: "));
    if (telp.empty()) throw InputTidakValidException("No. telepon tidak boleh kosong.");

    int id = 0;
    for (const auto& p : daftarPelanggan) id = max(id, p->getId());
    ++id;
    daftarPelanggan.push_back(Pelanggan::buat("BIASA", id, nama, telp, 0));
    simpanPelanggan();
    cout << "Member terdaftar! ID Anda: " << id << " (level BIASA).\n"
         << "Level naik otomatis: SILVER >= " << Util::formatRupiah(Pelanggan::BATAS_SILVER)
         << " (diskon 5%), GOLD >= " << Util::formatRupiah(Pelanggan::BATAS_GOLD)
         << " (diskon 10%).\n";
}

void Bioskop::cekMember() const {
    int id = Util::bacaInt("\nMasukkan ID member: ", 1, 99999);
    for (const auto& p : daftarPelanggan) {
        if (p->getId() != id) continue;
        cout << "\n  Nama           : " << p->getNama()
             << "\n  Level          : " << p->getTipe() << " (diskon "
             << static_cast<int>(p->diskonPersen() * 100) << "%)"
             << "\n  Telepon        : " << p->getTelepon()
             << "\n  Total belanja  : " << Util::formatRupiah(p->getTotalBelanja()) << "\n";
        if (p->getLevel() == 0)
            cout << "  Menuju SILVER  : kurang "
                 << Util::formatRupiah(Pelanggan::BATAS_SILVER - p->getTotalBelanja()) << "\n";
        else if (p->getLevel() == 1)
            cout << "  Menuju GOLD    : kurang "
                 << Util::formatRupiah(Pelanggan::BATAS_GOLD - p->getTotalBelanja()) << "\n";
        return;
    }
    throw DataTidakDitemukanException("Member", to_string(id));
}

// ---------- Tahan kursi ----------
void Bioskop::tahanKursi(int idJadwal, const vector<string>& kursi) {
    segarkanData();   // lihat kondisi terbaru: tiket dan hold dari pembeli lain
    Jadwal* j = cariJadwal(idJadwal);
    if (!j) throw DataTidakDitemukanException("Jadwal", to_string(idJadwal));
    pastikanBisaDiproses(*j);
    for (const string& k : kursi) {
        if (j->kursiDitahan(k)) throw KursiDitahanException(k);
        if (!j->kursiTersedia(k)) throw KursiTerisiException(k);
    }
    daftarHold.erase(remove_if(daftarHold.begin(), daftarHold.end(),
                               [this](const KursiHold& h) { return h.getSesi() == sesi; }),
                     daftarHold.end());
    long long kadaluarsa = Util::epoch() + durasiHold();
    for (const string& k : kursi) daftarHold.emplace_back(idJadwal, k, sesi, kadaluarsa);
    simpanHold();
}

void Bioskop::lepasHoldSaya() {
    muatHold(true);   // baca hold terbaru agar hold pembeli lain tidak tertimpa
    daftarHold.erase(remove_if(daftarHold.begin(), daftarHold.end(),
                               [this](const KursiHold& h) { return h.getSesi() == sesi; }),
                     daftarHold.end());
    simpanHold();
}

// ---------- Pesan tiket ----------
void Bioskop::pesanTiket() {
    segarkanData();
    tampilJadwal();
    int idJ = Util::bacaInt("\nMasukkan ID jadwal (0 = batal): ", 0, 9999);
    if (idJ == 0) return;
    Jadwal* j = cariJadwal(idJ);
    if (!j) throw DataTidakDitemukanException("Jadwal", to_string(idJ));
    pastikanBisaDiproses(*j);
    if (j->jumlahKursiKosong() == 0)
        throw OperasiDitolakException("Tidak ada kursi tersedia (penuh atau sedang ditahan pembeli lain).");

    // Identitas pemesan
    string nama;
    int idPel = Util::bacaInt("ID member (0 = bukan member): ", 0, 99999);
    if (idPel != 0) {
        Pelanggan* pel = cariPelanggan(idPel);
        if (!pel) throw DataTidakDitemukanException("Member", to_string(idPel));
        nama = pel->getNama();
        cout << "Halo, " << nama << "! Level " << pel->getTipe() << " (diskon "
             << static_cast<int>(pel->diskonPersen() * 100) << "%).\n";
    } else {
        nama = Util::bersihkanCSV(Util::bacaLine("Nama pemesan: "));
        if (nama.empty()) throw InputTidakValidException("Nama tidak boleh kosong.");
    }

    // Pilih kursi
    j->tampilDenah();
    int jumlah = Util::bacaInt("\nJumlah tiket (1-6): ", 1, 6);
    if (jumlah > j->jumlahKursiKosong())
        throw OperasiDitolakException("Kursi tersedia tidak cukup.");

    vector<string> dipilih;
    while (static_cast<int>(dipilih.size()) < jumlah) {
        string k = bacaKursi(*j, "Pilih kursi ke-" + to_string(dipilih.size() + 1) +
                                     " (contoh A1, 0 = batal): ", dipilih);
        if (k.empty()) { cout << "Pemesanan dibatalkan.\n"; return; }
        dipilih.push_back(k);
    }

    // TAHAN kursi: muat ulang data, pastikan masih bebas, lalu tandai ditahan.
    // Gagal jika kursi baru saja diambil / ditahan pembeli lain.
    tahanKursi(idJ, dipilih);

    try {
        j = cariJadwal(idJ);   // pointer baru setelah data dimuat ulang
        Pelanggan* pel = idPel ? cariPelanggan(idPel) : nullptr;

        string daftarKursi;
        for (size_t i = 0; i < dipilih.size(); ++i) daftarKursi += (i ? ", " : "") + dipilih[i];
        cout << "\nKursi " << daftarKursi << " ditahan untuk Anda sampai "
             << Util::jamDetik(Util::epoch() + durasiHold()) << ". Selesaikan pembayaran sebelum itu.\n";

        double hargaSatuan = Tiket::buat(j->getTipe(), "", j->getId(), dipilih[0], nama,
                                         j->getHarga(), "")->hitungHarga();
        double subtotal = hargaSatuan * jumlah;
        double diskon = pel ? pel->hitungDiskon(subtotal) : 0;

        cout << "\nMetode pembayaran:\n  1. Tunai\n  2. QRIS (biaya 0,7%)\n"
             << "  3. Transfer (biaya Rp2.500)\n";
        int m = Util::bacaInt("Pilih metode (1-3): ", 1, 3);
        const char* namaMetode[] = {"TUNAI", "QRIS", "TRANSFER"};

        string idBayar = buatIdBayar();
        auto bayar = Pembayaran::buat(namaMetode[m - 1], idBayar, Util::sekarang(), idPel, nama,
                                      subtotal, diskon);
        bayar->hitungTotal();

        cout << "\n--- RINCIAN ---\n"
             << "Tiket          : " << jumlah << " x " << Util::formatRupiah(hargaSatuan) << "\n"
             << "Subtotal       : " << Util::formatRupiah(bayar->getSubtotal()) << "\n"
             << "Diskon member  : -" << Util::formatRupiah(bayar->getDiskon()) << "\n"
             << "Biaya layanan  : " << Util::formatRupiah(bayar->getBiayaAdmin()) << "\n"
             << "TOTAL          : " << Util::formatRupiah(bayar->getTotal()) << "\n";
        if (!Util::bacaYaTidak("Lanjut ke pembayaran?")) {
            lepasHoldSaya();
            cout << "Pesanan dibatalkan. Kursi dilepas.\n";
            return;
        }

        bayar->proses();   // polimorfik; throw PembayaranGagalException jika gagal

        // ---- Komit: muat ulang lagi, pastikan kursi MASIH milik kita ----
        segarkanData();
        j = cariJadwal(idJ);
        pel = idPel ? cariPelanggan(idPel) : nullptr;
        if (!j) throw DataTidakDitemukanException("Jadwal", to_string(idJ));
        for (const string& k : dipilih) {
            if (!j->kursiTersedia(k))   // terisi atau ditahan orang lain (waktu tahan kita habis)
                throw PembayaranGagalException(
                    "Kursi " + k + " sudah diambil pembeli lain karena waktu penahanan habis. "
                    "Pembayaran dibatalkan dan dana dikembalikan.");
        }
        if (cariPembayaran(idBayar)) bayar->setId(buatIdBayar());   // hindari ID bentrok
        string idFinal = bayar->getId();

        cout << "\nPesanan berhasil! Tiket Anda:\n";
        for (const string& k : dipilih) {
            string kode = buatKodeTiket();
            auto t = Tiket::buat(j->getTipe(), kode, j->getId(), k, nama, j->getHarga(), idFinal);
            j->isiKursi(k);
            bayar->tambahKodeTiket(kode);
            cetakTiket(*t);
            daftarTiket.push_back(move(t));
        }
        double totalBayar = bayar->getTotal();
        daftarPembayaran.push_back(move(bayar));
        const Pembayaran& tersimpan = *daftarPembayaran.back();

        if (pel) {
            pel->tambahBelanja(totalBayar);
            naikLevelJikaPerlu(idPel);
            simpanPelanggan();
        }
        simpanTiket();
        simpanPembayaran();
        lepasHoldSaya();   // hold tidak diperlukan lagi
        cout << "Struk disimpan ke: " << simpanStruk(tersimpan) << "\n";
    } catch (...) {
        lepasHoldSaya();   // gagal / dibatalkan di tengah jalan -> kursi dilepas
        throw;
    }
}

// ---------- Batal tiket ----------
void Bioskop::batalkanTiket() {
    segarkanData();
    string kode = Util::bacaLine("\nMasukkan kode tiket (contoh TKT0001): ");
    int idx = cariIndexTiket(kode);
    if (idx < 0) throw DataTidakDitemukanException("Tiket", kode);
    {
        Tiket& t = *daftarTiket[idx];
        Jadwal* j = cariJadwal(t.getIdJadwal());
        if (j) pastikanBisaDiproses(*j);   // tidak bisa dibatalkan setelah film mulai
        cetakTiket(t);
        Pembayaran* b = cariPembayaran(t.getIdBayar());
        double refund = b ? b->hitungRefund(t.hitungHarga()) : 0;
        cout << "Refund yang akan diterima: " << Util::formatRupiah(refund)
             << " (biaya layanan tidak dikembalikan)\n";
        if (!Util::bacaYaTidak("Batalkan tiket ini?")) {
            cout << "Pembatalan dibatalkan.\n";
            return;
        }
    }

    // Data bisa berubah selama menunggu konfirmasi -> muat ulang sebelum menerapkan
    segarkanData();
    idx = cariIndexTiket(kode);
    if (idx < 0)
        throw OperasiDitolakException("Tiket ini sudah tidak ada (mungkin sudah dibatalkan dari program lain).");
    Tiket& t = *daftarTiket[idx];
    Jadwal* j = cariJadwal(t.getIdJadwal());
    Pembayaran* b = cariPembayaran(t.getIdBayar());
    double refund = b ? b->hitungRefund(t.hitungHarga()) : 0;

    if (b) {
        int idPel = b->getIdPelanggan();
        b->terapkanRefund(t.getKode(), t.hitungHarga());
        if (idPel != 0) {
            if (Pelanggan* p = cariPelanggan(idPel)) {
                p->kurangiBelanja(refund);
                simpanPelanggan();
            }
        }
    }
    if (j) j->kosongkanKursi(t.getKursi());
    daftarTiket.erase(daftarTiket.begin() + idx);
    simpanTiket();
    simpanPembayaran();
    cout << "Tiket dibatalkan. Refund " << Util::formatRupiah(refund) << " dikembalikan.\n";
}

// ---------- Pindah kursi / jadwal ----------
void Bioskop::pindahTiket() {
    segarkanData();
    string kode = Util::bacaLine("\nMasukkan kode tiket (contoh TKT0001): ");
    int idx = cariIndexTiket(kode);
    if (idx < 0) throw DataTidakDitemukanException("Tiket", kode);

    int idAsal, idTujuan;
    string kursiLama, kursiBaru;
    {
        Tiket& t = *daftarTiket[idx];
        Jadwal* asal = cariJadwal(t.getIdJadwal());
        if (!asal) throw DataTidakDitemukanException("Jadwal", to_string(t.getIdJadwal()));
        pastikanBisaDiproses(*asal);

        cetakTiket(t);
        cout << "1. Pindah kursi (jadwal sama)\n"
             << "2. Pindah jadwal (film, tipe, dan harga dasar harus sama)\n"
             << "0. Batal\n";
        int pil = Util::bacaInt("Pilihan: ", 0, 2);
        if (pil == 0) return;
        kursiLama = t.getKursi();
        idAsal = idTujuan = asal->getId();

        if (pil == 1) {
            asal->tampilDenah();
            kursiBaru = bacaKursi(*asal, "Kursi baru (0 = batal): ", {});
        } else {
            string now = Util::sekarang();
            vector<Jadwal*> alt;
            for (auto& jd : daftarJadwal) {
                if (jd.getId() == asal->getId() || jd.getIdFilm() != asal->getIdFilm() ||
                    jd.getTipe() != asal->getTipe() || jd.getHarga() != asal->getHarga() ||
                    jd.jumlahKursiKosong() == 0)
                    continue;
                if (validasiWaktu && jd.sudahLewat(now)) continue;
                alt.push_back(&jd);
            }
            if (alt.empty())
                throw OperasiDitolakException("Tidak ada jadwal pengganti yang cocok untuk tiket ini.");

            cout << "\nJadwal pengganti:\n";
            for (const Jadwal* jd : alt)
                cout << "  ID " << jd->getId() << " | " << jd->getStudio() << " | " << jd->waktu()
                     << " | tersedia " << jd->jumlahKursiKosong() << " kursi\n";
            int idBaru = Util::bacaInt("ID jadwal baru (0 = batal): ", 0, 9999);
            if (idBaru == 0) return;
            Jadwal* tujuan = nullptr;
            for (Jadwal* jd : alt) if (jd->getId() == idBaru) tujuan = jd;
            if (!tujuan) throw OperasiDitolakException("ID jadwal tidak ada dalam daftar pengganti.");
            idTujuan = tujuan->getId();
            tujuan->tampilDenah();
            kursiBaru = bacaKursi(*tujuan, "Kursi baru (0 = batal): ", {});
        }
        if (kursiBaru.empty()) { cout << "Dibatalkan.\n"; return; }
    }

    // Muat ulang lalu validasi lagi: kursi bisa saja diambil orang lain saat kita memilih
    segarkanData();
    idx = cariIndexTiket(kode);
    if (idx < 0) throw OperasiDitolakException("Tiket ini sudah tidak ada (dibatalkan dari program lain).");
    Tiket& t = *daftarTiket[idx];
    if (t.getIdJadwal() != idAsal || t.getKursi() != kursiLama)
        throw OperasiDitolakException("Tiket berubah dari program lain. Silakan ulangi.");
    Jadwal* asal = cariJadwal(idAsal);
    Jadwal* tujuan = cariJadwal(idTujuan);
    if (!asal || !tujuan) throw DataTidakDitemukanException("Jadwal", to_string(idTujuan));
    pastikanBisaDiproses(*tujuan);
    if (tujuan->kursiDitahan(kursiBaru)) throw KursiDitahanException(kursiBaru);
    if (!tujuan->kursiTersedia(kursiBaru)) throw KursiTerisiException(kursiBaru);

    asal->kosongkanKursi(kursiLama);
    tujuan->isiKursi(kursiBaru);
    t.setIdJadwal(idTujuan);
    t.setKursi(kursiBaru);
    simpanTiket();
    cout << "\nTiket berhasil dipindah:\n";
    cetakTiket(t);
}

// ---------- Cari tiket ----------
void Bioskop::cariTiketSaya() const {
    string nama = Util::toLower(Util::bacaLine("\nCari berdasarkan nama pemesan: "));
    if (nama.empty()) throw InputTidakValidException("Nama tidak boleh kosong.");
    bool ada = false;
    for (const auto& t : daftarTiket) {
        if (Util::toLower(t->getNama()).find(nama) != string::npos) {
            cetakTiket(*t);
            ada = true;
        }
    }
    if (!ada) cout << "Tidak ada tiket atas nama tersebut.\n";
}
