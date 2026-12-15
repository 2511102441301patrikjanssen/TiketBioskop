#include <iostream>
#include <string>
#include "Admin.h"
#include "Bioskop.h"
#include "Exceptions.h"
#include "Util.h"

using namespace std;

int main(int argc, char* argv[]) {
    Bioskop bioskop("data_film.csv", "data_jadwal.csv", "data_tiket.csv",
                    "data_pembayaran.csv", "data_pelanggan.csv", "data_hold.csv");

    // Opsi --demo: matikan validasi waktu (jadwal lewat tetap bisa dipesan)
    for (int i = 1; i < argc; ++i)
        if (string(argv[i]) == "--demo") bioskop.setValidasiWaktu(false);

    cout << "==============================\n"
         << "   SISTEM TIKET BIOSKOP (OOP)\n"
         << "==============================\n";
    bioskop.muatSemuaData();
    cout << "Waktu sekarang: " << Util::sekarang() << "\n";
    if (bioskop.jumlahJadwalAktif() == 0)
        cout << "[!] Semua jadwal sudah lewat. Masuk Panel Admin (menu 12) untuk ubah/tambah jadwal,\n"
             << "    atau jalankan program dengan opsi --demo.\n";

    Admin admin(bioskop);

    while (true) {
        cout << "\n----------- MENU -----------\n"
             << " 1. Lihat daftar film\n"
             << " 2. Cari film (judul / genre)\n"
             << " 3. Lihat jadwal tayang\n"
             << " 4. Lihat denah kursi\n"
             << " 5. Pesan tiket\n"
             << " 6. Batalkan tiket (refund)\n"
             << " 7. Pindah kursi / jadwal tiket\n"
             << " 8. Cari tiket saya\n"
             << " 9. Cetak ulang struk\n"
             << "10. Daftar member baru\n"
             << "11. Cek member\n"
             << "12. Panel admin\n"
             << " 0. Keluar\n";
        int pilih = Util::bacaInt("Pilihan: ", 0, 12);
        if (pilih == 0) {
            cout << "Terima kasih, selamat menonton!\n";
            return 0;
        }
        try {
            bioskop.segarkanData();   // selalu pakai data terbaru dari CSV
            switch (pilih) {
                case 1: bioskop.tampilFilm(); break;
                case 2: bioskop.cariFilmByKeyword(); break;
                case 3: bioskop.tampilJadwal(); break;
                case 4: bioskop.tampilDenahKursi(); break;
                case 5: bioskop.pesanTiket(); break;
                case 6: bioskop.batalkanTiket(); break;
                case 7: bioskop.pindahTiket(); break;
                case 8: bioskop.cariTiketSaya(); break;
                case 9: bioskop.cetakUlangStruk(); break;
                case 10: bioskop.daftarMember(); break;
                case 11: bioskop.cekMember(); break;
                case 12: admin.menu(); break;
            }
        } catch (const BioskopException& e) {
            cout << "[!] " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "[!] Terjadi kesalahan tak terduga: " << e.what() << "\n";
        }
    }
}
