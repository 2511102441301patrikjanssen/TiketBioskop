# Sistem Pemesanan Tiket Bioskop

Proyek akhir Praktikum Pemrograman Berorientasi Objek, Kelompok 15. Aplikasi konsol C++17 untuk melihat jadwal film, memilih kursi, menyimulasikan pembayaran, memindahkan tiket, dan mencetak struk.

## Menjalankan aplikasi

Gunakan terminal pada direktori utama proyek. Siapkan kompilator C++17 dan Make.

```sh
make
./bioskop --demo
```

Tanpa Make, gunakan `g++ -std=c++17 -Iinclude src/*.cpp -o bioskop`. Jalankan `./bioskop` untuk mode normal. Mode demonstrasi melewati pemeriksaan waktu tayang.

## Contoh pengujian

Gunakan salinan baru karena program memperbarui CSV. Pilih menu 5, jadwal 3, anggota 2, satu tiket, lalu kursi C5. Pilih QRIS. Periksa total Rp117.819 dan struk pada direktori struk. Menu 6 membatalkan tiket dengan pengembalian Rp117.000.

## Isi proyek

- `include/` berisi deklarasi kelas dan fungsi templat.
- `src/` berisi implementasi kelas dan program utama.
- `data_*.csv` menyimpan data simulasi.
- `struk/` berisi contoh bukti pembayaran.
- `README.txt` memuat aturan transaksi dan panduan demonstrasi.

Pembayaran bersifat simulasi. Penahanan kursi berlaku lima menit. Penyimpanan CSV tidak menjamin dua penulisan bersamaan selalu aman.

Nomor telepon dalam repositori merupakan contoh fiktif. Akun admin bawaan hanya untuk demonstrasi lokal. Gunakan salinan data untuk setiap pengujian dan jangan unggah data pelanggan nyata.
