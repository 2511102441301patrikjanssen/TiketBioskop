SISTEM TIKET BIOSKOP (C++ OOP)
==============================

STRUKTUR
  include/   semua file .h
  src/       semua file .cpp
  data_*.csv data film, jadwal, tiket, pembayaran, pelanggan, hold (kursi ditahan)
  struk/     dibuat otomatis, berisi struk .txt tiap transaksi

COMPILE (dari folder proj, butuh C++17)
  g++ -std=c++17 -Iinclude src/*.cpp -o bioskop
  atau: make

JALANKAN (dari folder proj, supaya data_*.csv terbaca)
  ./bioskop            (Windows: bioskop.exe)
  ./bioskop --demo     (matikan validasi waktu, jadwal lewat tetap bisa dipesan)

LOGIN ADMIN (menu 12)
  username: admin
  password: admin123

HIERARKI CLASS
  Tiket (abstrak)       -> TiketReguler, TiketVIP
  Pembayaran (abstrak)  -> PembayaranTunai, PembayaranQRIS, PembayaranTransfer
  Pelanggan (abstrak)   -> PelangganBiasa, PelangganSilver, PelangganGold
  BioskopException      -> DataTidakDitemukan, KursiTerisi, KursiTidakValid,
                           JadwalLewat, PembayaranGagal, AksesDitolak,
                           OperasiDitolak, InputTidakValid, DataRusak, KursiDitahan
  Lainnya: Film, Jadwal, KursiHold, Bioskop, Admin, Laporan, CSVManager (template), Util

ATURAN HARGA
  Tiket VIP         : harga dasar x 1,5 + Rp10.000
  Diskon member     : BIASA 0%, SILVER 5% (belanja >= Rp300.000), GOLD 10% (>= Rp1.000.000)
  Biaya pembayaran  : Tunai Rp0, QRIS 0,7%, Transfer Rp2.500
  Refund pembatalan : harga tiket setelah diskon (biaya layanan tidak dikembalikan)
  Pindah jadwal     : hanya ke jadwal dengan film, tipe, dan harga dasar yang sama

CATATAN
  - Jangan pakai tanda koma / titik koma pada nama atau judul (program otomatis
    menggantinya dengan spasi agar CSV tidak rusak).
  - Tiket tidak bisa dipesan / dibatalkan / dipindah setelah film dimulai.

TAHAN KURSI (anti double-booking)
  - Setelah memilih kursi, kursi DITAHAN 5 menit (data_hold.csv) selama pembeli membayar.
    Pembeli lain yang memilih kursi itu ditolak, di denah tampil [~].
  - Pembayaran batal / gagal / waktu habis -> kursi dilepas otomatis.
  - Sebelum menyimpan, program memuat ulang CSV dan mengecek kursi sekali lagi. Jika kursi
    sudah diambil orang lain (waktu tahan habis), pembayaran dibatalkan dan data
    pembeli lain tidak tertimpa.
  - Untuk demo, ubah durasi tahan lewat variabel lingkungan (detik):
      Linux/Mac : BIOSKOP_HOLD_DETIK=20 ./bioskop
      PowerShell: $env:BIOSKOP_HOLD_DETIK=20; ./bioskop
  - Batasan: tetap berbasis file CSV tanpa kunci file, jadi dua program yang menyimpan
    di milidetik yang sama masih bisa bentrok. Solusi penuh: database dengan transaksi.
