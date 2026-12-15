#include "Admin.h"
#include <algorithm>
#include <iostream>
#include "Exceptions.h"
#include "Laporan.h"
#include "Util.h"

using namespace std;

const string Admin::USERNAME = "admin";
const string Admin::PASSWORD = "admin123";

// --- helper input opsional: kosong (Enter) = pakai nilai lama ---
static string bacaOpsional(const string& label, const string& lama) {
    string s = Util::bacaLine(label + " [" + lama + "]: ");
    return s.empty() ? lama : s;
}

static int bacaIntOpsional(const string& label, int lama, int minV, int maxV) {
    while (true) {
        string s = Util::bacaLine(label + " [" + to_string(lama) + "]: ");
        if (s.empty()) return lama;
        try {
            size_t pos = 0;
            int v = stoi(s, &pos);
            if (pos == s.size() && v >= minV && v <= maxV) return v;
        } catch (...) {}
        cout << "Masukkan angka " << minV << " - " << maxV << ".\n";
    }
}

static double bacaDoubleOpsional(const string& label, double lama, double minV, double maxV) {
    while (true) {
        string lamaStr = to_string(lama);
        string s = Util::bacaLine(label + " [" + lamaStr.substr(0, lamaStr.find('.') + 2) + "]: ");
        if (s.empty()) return lama;
        replace(s.begin(), s.end(), ',', '.');
        try {
            size_t pos = 0;
            double v = stod(s, &pos);
            if (pos == s.size() && v >= minV && v <= maxV) return v;
        } catch (...) {}
        cout << "Masukkan angka " << minV << " - " << maxV << ".\n";
    }
}

static string bacaTanggalOpsional(const string& label, const string& lama) {
    while (true) {
        string s = Util::bacaLine(label + " [" + lama + "]: ");
        if (s.empty()) return lama;
        if (Util::tanggalValid(s)) return s;
        cout << "Format tanggal salah. Gunakan YYYY-MM-DD.\n";
    }
}

static string bacaJamOpsional(const string& label, const string& lama) {
    while (true) {
        string s = Util::bacaLine(label + " [" + lama + "]: ");
        if (s.empty()) return lama;
        if (Util::jamValid(s)) return s;
        cout << "Format jam salah. Gunakan HH:MM.\n";
    }
}

Admin::Admin(Bioskop& b) : bioskop(b) {}

void Admin::login() const {
    cout << "\n=== LOGIN ADMIN ===\n";
    for (int i = 0; i < 3; ++i) {
        string u = Util::bacaLine("Username: ");
        string p = Util::bacaLine("Password: ");
        if (u == USERNAME && p == PASSWORD) {
            cout << "Login berhasil.\n";
            return;
        }
        cout << "Username/password salah. Sisa percobaan: " << (2 - i) << "\n";
    }
    throw AksesDitolakException("Login gagal 3 kali. Akses admin ditolak.");
}

void Admin::menu() {
    login();
    Laporan laporan(bioskop);
    while (true) {
        bioskop.segarkanData();   // data terbaru dari CSV
        cout << "\n========== PANEL ADMIN ==========\n"
             << " 1. Tambah film\n"
             << " 2. Ubah film\n"
             << " 3. Hapus film\n"
             << " 4. Tambah jadwal\n"
             << " 5. Ubah jadwal\n"
             << " 6. Hapus jadwal\n"
             << " 7. Lihat semua member\n"
             << " 8. Laporan: ringkasan & pendapatan per film\n"
             << " 9. Laporan: pendapatan per hari\n"
             << "10. Laporan: film terlaris\n"
             << "11. Laporan: keterisian studio\n"
             << " 0. Kembali ke menu utama\n";
        int p = Util::bacaInt("Pilihan: ", 0, 11);
        if (p == 0) return;
        try {
            switch (p) {
                case 1: menuTambahFilm(); break;
                case 2: menuUbahFilm(); break;
                case 3: menuHapusFilm(); break;
                case 4: menuTambahJadwal(); break;
                case 5: menuUbahJadwal(); break;
                case 6: menuHapusJadwal(); break;
                case 7: bioskop.tampilPelanggan(); break;
                case 8: laporan.ringkasan(); laporan.pendapatanPerFilm(); break;
                case 9: laporan.pendapatanPerHari(); break;
                case 10: laporan.filmTerlaris(); break;
                case 11: laporan.keterisianStudio(); break;
            }
        } catch (const BioskopException& e) {
            cout << "[!] " << e.what() << "\n";
        }
    }
}

void Admin::menuTambahFilm() {
    string judul = Util::bacaLine("\nJudul film: ");
    string genre = Util::bacaLine("Genre: ");
    int durasi = Util::bacaInt("Durasi (menit): ", 1, 600);
    double rating = Util::bacaDouble("Rating (0-10): ", 0, 10);
    int id = bioskop.tambahFilm(judul, genre, durasi, rating);
    cout << "Film ditambahkan dengan ID " << id << ".\n";
}

void Admin::menuUbahFilm() {
    bioskop.tampilFilm();
    int id = Util::bacaInt("\nID film yang diubah (0 = batal): ", 0, 9999);
    if (id == 0) return;
    const Film* f = bioskop.cariFilm(id);
    if (!f) throw DataTidakDitemukanException("Film", to_string(id));
    cout << "(tekan Enter untuk tidak mengubah)\n";
    string judul = bacaOpsional("Judul", f->getJudul());
    string genre = bacaOpsional("Genre", f->getGenre());
    int durasi = bacaIntOpsional("Durasi (menit)", f->getDurasi(), 1, 600);
    double rating = bacaDoubleOpsional("Rating", f->getRating(), 0, 10);
    bioskop.ubahFilm(id, judul, genre, durasi, rating);
    cout << "Film diperbarui.\n";
}

void Admin::menuHapusFilm() {
    bioskop.tampilFilm();
    int id = Util::bacaInt("\nID film yang dihapus (0 = batal): ", 0, 9999);
    if (id == 0) return;
    if (!Util::bacaYaTidak("Yakin hapus film ini?")) return;
    bioskop.hapusFilm(id);
    cout << "Film dihapus.\n";
}

void Admin::menuTambahJadwal() {
    bioskop.tampilFilm();
    int idFilm = Util::bacaInt("\nID film (0 = batal): ", 0, 9999);
    if (idFilm == 0) return;
    string studio = Util::bacaLine("Nama studio (contoh Studio 1): ");
    string tanggal = Util::bacaTanggal("Tanggal (YYYY-MM-DD): ");
    string jam = Util::bacaJam("Jam (HH:MM): ");
    int harga = Util::bacaInt("Harga dasar (Rp): ", 1000, 10000000);
    int t = Util::bacaInt("Tipe: 1 = REGULER, 2 = VIP: ", 1, 2);
    int id = bioskop.tambahJadwal(idFilm, studio, tanggal, jam, harga, t == 1 ? "REGULER" : "VIP");
    cout << "Jadwal ditambahkan dengan ID " << id << ".\n";
}

void Admin::menuUbahJadwal() {
    bioskop.tampilJadwal();
    int id = Util::bacaInt("\nID jadwal yang diubah (0 = batal): ", 0, 9999);
    if (id == 0) return;
    const Jadwal* j = bioskop.cariJadwal(id);
    if (!j) throw DataTidakDitemukanException("Jadwal", to_string(id));
    cout << "(tekan Enter untuk tidak mengubah)\n";
    string studio = bacaOpsional("Studio", j->getStudio());
    string tanggal = bacaTanggalOpsional("Tanggal", j->getTanggal());
    string jam = bacaJamOpsional("Jam", j->getJam());
    int harga = bacaIntOpsional("Harga dasar", static_cast<int>(j->getHarga()), 1000, 10000000);
    bioskop.ubahJadwal(id, studio, tanggal, jam, harga);
    cout << "Jadwal diperbarui.\n";
}

void Admin::menuHapusJadwal() {
    bioskop.tampilJadwal();
    int id = Util::bacaInt("\nID jadwal yang dihapus (0 = batal): ", 0, 9999);
    if (id == 0) return;
    if (!Util::bacaYaTidak("Yakin hapus jadwal ini?")) return;
    bioskop.hapusJadwal(id);
    cout << "Jadwal dihapus.\n";
}
