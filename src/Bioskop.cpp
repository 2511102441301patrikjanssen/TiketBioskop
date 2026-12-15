#include "Bioskop.h"
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
#include "CSVManager.h"
#include "Exceptions.h"
#include "Util.h"

using namespace std;

Bioskop::Bioskop(const string& fFilm, const string& fJadwal, const string& fTiket,
                 const string& fPembayaran, const string& fPelanggan, const string& fHold)
    : fileFilm(fFilm), fileJadwal(fJadwal), fileTiket(fTiket), filePembayaran(fPembayaran),
      filePelanggan(fPelanggan), fileHold(fHold), validasiWaktu(true) {
    random_device rd;
    sesi = "S" + to_string(Util::epoch()) + "-" + to_string(rd() % 100000);
}

void Bioskop::setValidasiWaktu(bool aktif) { validasiWaktu = aktif; }

// ---------- Load / Save (memakai CSVManager generik) ----------
void Bioskop::muatSemuaData(bool senyap) {
    daftarFilm = CSVManager::muat<Film>(
        fileFilm, [](const vector<string>& k) { return Film::fromCSV(k); }, senyap);
    daftarJadwal = CSVManager::muat<Jadwal>(
        fileJadwal, [](const vector<string>& k) { return Jadwal::fromCSV(k); }, senyap);
    daftarPelanggan = CSVManager::muat<unique_ptr<Pelanggan>>(
        filePelanggan, [](const vector<string>& k) { return Pelanggan::fromCSV(k); }, senyap);
    daftarPembayaran = CSVManager::muat<unique_ptr<Pembayaran>>(
        filePembayaran, [](const vector<string>& k) { return Pembayaran::fromCSV(k); }, senyap);

    daftarTiket.clear();
    auto semuaTiket = CSVManager::muat<unique_ptr<Tiket>>(
        fileTiket, [](const vector<string>& k) { return Tiket::fromCSV(k); }, senyap);
    for (auto& t : semuaTiket) {
        Jadwal* j = cariJadwal(t->getIdJadwal());
        if (!j) {
            if (!senyap) cout << "[!] Tiket " << t->getKode() << " dilewati: jadwal "
                              << t->getIdJadwal() << " tidak ada.\n";
            continue;
        }
        // operator== : jadwal & kursi sama berarti tiket ganda
        bool ganda = any_of(daftarTiket.begin(), daftarTiket.end(),
                            [&](const unique_ptr<Tiket>& x) { return *x == *t; });
        if (ganda) {
            if (!senyap) cout << "[!] Tiket " << t->getKode() << " dilewati: kursi ganda.\n";
            continue;
        }
        try {
            j->isiKursi(t->getKursi());
        } catch (const BioskopException& e) {
            if (!senyap) cout << "[!] Tiket " << t->getKode() << " dilewati: " << e.what() << "\n";
            continue;
        }
        daftarTiket.push_back(move(t));
    }

    muatHold(senyap);
    terapkanHold();

    if (!senyap)
        cout << "Data dimuat: " << daftarFilm.size() << " film, " << daftarJadwal.size()
             << " jadwal, " << daftarTiket.size() << " tiket, " << daftarPembayaran.size()
             << " pembayaran, " << daftarPelanggan.size() << " member.\n";
}

void Bioskop::segarkanData() { muatSemuaData(true); }

// ---------- Penahanan kursi ----------
void Bioskop::muatHold(bool senyap) {
    daftarHold = CSVManager::muat<KursiHold>(
        fileHold, [](const vector<string>& k) { return KursiHold::fromCSV(k); }, senyap);
    long long now = Util::epoch();
    daftarHold.erase(remove_if(daftarHold.begin(), daftarHold.end(),
                               [now](const KursiHold& h) { return !h.aktif(now); }),
                     daftarHold.end());   // buang hold yang sudah kadaluarsa
}

void Bioskop::terapkanHold() {
    // Kursi yang ditahan SESI LAIN diberi tanda di jadwal; hold milik sendiri tidak.
    for (auto& j : daftarJadwal) {
        set<string> lain;
        for (const auto& h : daftarHold)
            if (h.getIdJadwal() == j.getId() && h.getSesi() != sesi) lain.insert(h.getKursi());
        j.setKursiTahan(lain);
    }
}

void Bioskop::simpanHold() const {
    CSVManager::simpan<KursiHold>(fileHold, "id_jadwal,kursi,sesi,kadaluarsa", daftarHold,
                                  [](const KursiHold& h) { return h.toCSV(); });
}

long long Bioskop::durasiHold() const {
    // Default 5 menit. Bisa diubah lewat variabel lingkungan BIOSKOP_HOLD_DETIK (untuk demo).
    if (const char* env = getenv("BIOSKOP_HOLD_DETIK")) {
        try { long long v = stoll(env); if (v > 0) return v; } catch (...) {}
    }
    return 300;
}

void Bioskop::simpanFilm() const {
    CSVManager::simpan<Film>(fileFilm, "id,judul,genre,durasi,rating", daftarFilm,
                             [](const Film& f) { return f.toCSV(); });
}
void Bioskop::simpanJadwal() const {
    CSVManager::simpan<Jadwal>(fileJadwal, "id,id_film,studio,tanggal,jam,harga,tipe",
                               daftarJadwal, [](const Jadwal& j) { return j.toCSV(); });
}
void Bioskop::simpanTiket() const {
    CSVManager::simpan<unique_ptr<Tiket>>(
        fileTiket, "kode,id_jadwal,kursi,nama,tipe,harga_dasar,harga_total,id_bayar",
        daftarTiket, [](const unique_ptr<Tiket>& t) { return t->toCSV(); });
}
void Bioskop::simpanPembayaran() const {
    CSVManager::simpan<unique_ptr<Pembayaran>>(
        filePembayaran,
        "id_bayar,tanggal,id_pelanggan,nama,metode,kode_tiket,subtotal,diskon,biaya,total,refund,status",
        daftarPembayaran, [](const unique_ptr<Pembayaran>& p) { return p->toCSV(); });
}
void Bioskop::simpanPelanggan() const {
    CSVManager::simpan<unique_ptr<Pelanggan>>(
        filePelanggan, "id,nama,tipe,telepon,total_belanja", daftarPelanggan,
        [](const unique_ptr<Pelanggan>& p) { return p->toCSV(); });
}

// ---------- Akses & pencarian ----------
const vector<Film>& Bioskop::getFilm() const { return daftarFilm; }
const vector<Jadwal>& Bioskop::getJadwal() const { return daftarJadwal; }
const vector<unique_ptr<Tiket>>& Bioskop::getTiket() const { return daftarTiket; }
const vector<unique_ptr<Pembayaran>>& Bioskop::getPembayaran() const { return daftarPembayaran; }
const vector<unique_ptr<Pelanggan>>& Bioskop::getPelanggan() const { return daftarPelanggan; }

Film* Bioskop::cariFilm(int id) {
    for (auto& f : daftarFilm) if (f.getId() == id) return &f;
    return nullptr;
}
const Film* Bioskop::cariFilm(int id) const {
    for (const auto& f : daftarFilm) if (f.getId() == id) return &f;
    return nullptr;
}
Jadwal* Bioskop::cariJadwal(int id) {
    for (auto& j : daftarJadwal) if (j.getId() == id) return &j;
    return nullptr;
}
const Jadwal* Bioskop::cariJadwal(int id) const {
    for (const auto& j : daftarJadwal) if (j.getId() == id) return &j;
    return nullptr;
}
Pelanggan* Bioskop::cariPelanggan(int id) {
    for (auto& p : daftarPelanggan) if (p->getId() == id) return p.get();
    return nullptr;
}
Pembayaran* Bioskop::cariPembayaran(const string& id) {
    for (auto& p : daftarPembayaran)
        if (Util::toUpper(p->getId()) == Util::toUpper(id)) return p.get();
    return nullptr;
}
const Pembayaran* Bioskop::cariPembayaran(const string& id) const {
    for (const auto& p : daftarPembayaran)
        if (Util::toUpper(p->getId()) == Util::toUpper(id)) return p.get();
    return nullptr;
}

int Bioskop::jumlahJadwalAktif() const {
    string now = Util::sekarang();
    int n = 0;
    for (const auto& j : daftarJadwal)
        if (!validasiWaktu || !j.sudahLewat(now)) ++n;
    return n;
}

// ---------- Tampilan ----------
void Bioskop::tampilFilm() const {
    cout << "\n=== DAFTAR FILM ===\n";
    cout << left << setw(4) << "ID" << setw(30) << "Judul" << setw(12) << "Genre"
         << setw(8) << "Durasi" << "Rating\n";
    cout << string(60, '-') << "\n";
    for (const auto& f : daftarFilm) cout << f << "\n";   // operator<<
}

void Bioskop::cariFilmByKeyword() const {
    string kata = Util::toLower(Util::bacaLine("\nCari film (judul / genre): "));
    if (kata.empty()) throw InputTidakValidException("Kata kunci tidak boleh kosong.");

    vector<const Film*> hasil;
    for (const auto& f : daftarFilm) {
        if (Util::toLower(f.getJudul()).find(kata) != string::npos ||
            Util::toLower(f.getGenre()).find(kata) != string::npos)
            hasil.push_back(&f);
    }
    if (hasil.empty()) {
        cout << "Tidak ada film yang cocok dengan '" << kata << "'.\n";
        return;
    }
    // urut judul memakai operator<
    sort(hasil.begin(), hasil.end(), [](const Film* a, const Film* b) { return *a < *b; });

    cout << "\nDitemukan " << hasil.size() << " film:\n";
    cout << left << setw(4) << "ID" << setw(30) << "Judul" << setw(12) << "Genre"
         << setw(8) << "Durasi" << "Rating\n";
    cout << string(60, '-') << "\n";
    for (const Film* f : hasil) cout << *f << "\n";
}

void Bioskop::tampilJadwal() const {
    string now = Util::sekarang();
    cout << "\n=== JADWAL TAYANG === (sekarang: " << now << ")\n";
    cout << left << setw(4) << "ID" << setw(24) << "Film" << setw(13) << "Studio"
         << setw(12) << "Tanggal" << setw(7) << "Jam" << setw(9) << "Tipe"
         << setw(12) << "Harga" << setw(6) << "Sisa" << "Status\n";
    cout << string(95, '-') << "\n";

    vector<const Jadwal*> urut;
    for (const auto& j : daftarJadwal) urut.push_back(&j);
    sort(urut.begin(), urut.end(), [](const Jadwal* a, const Jadwal* b) { return *a < *b; });

    for (const Jadwal* j : urut) {
        const Film* f = cariFilm(j->getIdFilm());
        string status = (validasiWaktu && j->sudahLewat(now)) ? "LEWAT"
                        : (j->jumlahKursiKosong() == 0 ? "PENUH" : "BUKA");
        cout << left << setw(4) << j->getId()
             << setw(24) << (f ? Util::potong(f->getJudul(), 22) : "-")
             << setw(13) << j->getStudio() << setw(12) << j->getTanggal()
             << setw(7) << j->getJam() << setw(9) << j->getTipe()
             << setw(12) << Util::formatRupiah(j->getHarga())
             << setw(6) << j->jumlahKursiKosong() << status << "\n";
    }
}

void Bioskop::tampilDenahKursi() const {
    tampilJadwal();
    int id = Util::bacaInt("\nMasukkan ID jadwal (0 = batal): ", 0, 9999);
    if (id == 0) return;
    const Jadwal* j = cariJadwal(id);
    if (!j) throw DataTidakDitemukanException("Jadwal", to_string(id));
    j->tampilDenah();
}

void Bioskop::tampilPelanggan() const {
    cout << "\n=== DAFTAR MEMBER ===\n";
    cout << left << setw(5) << "ID" << setw(20) << "Nama" << setw(9) << "Level"
         << setw(8) << "Diskon" << setw(16) << "Telepon" << "Total belanja\n";
    cout << string(72, '-') << "\n";
    if (daftarPelanggan.empty()) cout << "(belum ada member)\n";
    for (const auto& p : daftarPelanggan) cout << *p << "\n";   // operator<<
}

// ---------- CRUD Film ----------
int Bioskop::tambahFilm(const string& judulIn, const string& genreIn, int durasi, double rating) {
    string judul = Util::bersihkanCSV(judulIn), genre = Util::bersihkanCSV(genreIn);
    if (judul.empty() || genre.empty())
        throw InputTidakValidException("Judul dan genre tidak boleh kosong.");
    if (durasi <= 0) throw InputTidakValidException("Durasi harus lebih dari 0 menit.");
    if (rating < 0 || rating > 10) throw InputTidakValidException("Rating harus 0 - 10.");

    int id = 0;
    for (const auto& f : daftarFilm) id = max(id, f.getId());
    ++id;
    daftarFilm.emplace_back(id, judul, genre, durasi, rating);
    simpanFilm();
    return id;
}

void Bioskop::ubahFilm(int id, const string& judulIn, const string& genreIn, int durasi,
                       double rating) {
    Film* f = cariFilm(id);
    if (!f) throw DataTidakDitemukanException("Film", to_string(id));
    string judul = Util::bersihkanCSV(judulIn), genre = Util::bersihkanCSV(genreIn);
    if (judul.empty() || genre.empty())
        throw InputTidakValidException("Judul dan genre tidak boleh kosong.");
    if (durasi <= 0) throw InputTidakValidException("Durasi harus lebih dari 0 menit.");
    if (rating < 0 || rating > 10) throw InputTidakValidException("Rating harus 0 - 10.");
    f->setJudul(judul);
    f->setGenre(genre);
    f->setDurasi(durasi);
    f->setRating(rating);
    simpanFilm();
}

void Bioskop::hapusFilm(int id) {
    if (!cariFilm(id)) throw DataTidakDitemukanException("Film", to_string(id));
    int n = (int)count_if(daftarJadwal.begin(), daftarJadwal.end(),
                          [id](const Jadwal& j) { return j.getIdFilm() == id; });
    if (n > 0)
        throw OperasiDitolakException("Film masih punya " + to_string(n) +
                                      " jadwal. Hapus jadwalnya dulu.");
    daftarFilm.erase(remove_if(daftarFilm.begin(), daftarFilm.end(),
                               [id](const Film& f) { return f.getId() == id; }),
                     daftarFilm.end());
    simpanFilm();
}

// ---------- CRUD Jadwal ----------
bool Bioskop::bentrok(const string& studio, const string& tanggal, const string& jam,
                      int durasi, int abaikanId) const {
    int mulai = Util::menitDariJam(jam);
    int selesai = mulai + durasi + 15;   // +15 menit untuk bersih-bersih studio
    for (const auto& j : daftarJadwal) {
        if (j.getId() == abaikanId || j.getStudio() != studio || j.getTanggal() != tanggal)
            continue;
        const Film* f = cariFilm(j.getIdFilm());
        int m2 = Util::menitDariJam(j.getJam());
        int s2 = m2 + (f ? f->getDurasi() : 120) + 15;
        if (mulai < s2 && m2 < selesai) return true;
    }
    return false;
}

int Bioskop::tambahJadwal(int idFilm, const string& studioIn, const string& tanggal,
                          const string& jam, double harga, const string& tipeIn) {
    const Film* f = cariFilm(idFilm);
    if (!f) throw DataTidakDitemukanException("Film", to_string(idFilm));
    string studio = Util::bersihkanCSV(studioIn);
    string tipe = Util::toUpper(tipeIn);
    if (studio.empty()) throw InputTidakValidException("Nama studio tidak boleh kosong.");
    if (!Util::tanggalValid(tanggal)) throw InputTidakValidException("Tanggal tidak valid.");
    if (!Util::jamValid(jam)) throw InputTidakValidException("Jam tidak valid.");
    if (harga <= 0) throw InputTidakValidException("Harga harus lebih dari 0.");
    if (tipe != "REGULER" && tipe != "VIP")
        throw InputTidakValidException("Tipe harus REGULER atau VIP.");
    if (bentrok(studio, tanggal, jam, f->getDurasi(), -1))
        throw OperasiDitolakException(studio + " pada " + tanggal + " " + jam +
                                      " bentrok dengan jadwal lain.");
    int id = 0;
    for (const auto& j : daftarJadwal) id = max(id, j.getId());
    ++id;
    daftarJadwal.emplace_back(id, idFilm, studio, tanggal, jam, harga, tipe);
    simpanJadwal();
    return id;
}

void Bioskop::ubahJadwal(int id, const string& studioIn, const string& tanggal,
                         const string& jam, double harga) {
    Jadwal* j = cariJadwal(id);
    if (!j) throw DataTidakDitemukanException("Jadwal", to_string(id));
    string studio = Util::bersihkanCSV(studioIn);
    if (studio.empty()) throw InputTidakValidException("Nama studio tidak boleh kosong.");
    if (!Util::tanggalValid(tanggal)) throw InputTidakValidException("Tanggal tidak valid.");
    if (!Util::jamValid(jam)) throw InputTidakValidException("Jam tidak valid.");
    if (harga <= 0) throw InputTidakValidException("Harga harus lebih dari 0.");
    const Film* f = cariFilm(j->getIdFilm());
    if (bentrok(studio, tanggal, jam, f ? f->getDurasi() : 120, id))
        throw OperasiDitolakException(studio + " pada " + tanggal + " " + jam +
                                      " bentrok dengan jadwal lain.");
    j->setStudio(studio);
    j->setTanggal(tanggal);
    j->setJam(jam);
    j->setHarga(harga);
    simpanJadwal();
}

void Bioskop::hapusJadwal(int id) {
    if (!cariJadwal(id)) throw DataTidakDitemukanException("Jadwal", to_string(id));
    int n = (int)count_if(daftarTiket.begin(), daftarTiket.end(),
                          [id](const unique_ptr<Tiket>& t) { return t->getIdJadwal() == id; });
    if (n > 0)
        throw OperasiDitolakException("Jadwal masih punya " + to_string(n) +
                                      " tiket aktif. Batalkan tiketnya dulu.");
    daftarJadwal.erase(remove_if(daftarJadwal.begin(), daftarJadwal.end(),
                                 [id](const Jadwal& j) { return j.getId() == id; }),
                       daftarJadwal.end());
    simpanJadwal();
}
