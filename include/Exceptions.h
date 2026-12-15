#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

// Hierarki exception khusus untuk sistem bioskop.
// Semua turunan dari BioskopException sehingga bisa ditangkap sekaligus.
class BioskopException : public std::runtime_error {
public:
    explicit BioskopException(const std::string& pesan) : std::runtime_error(pesan) {}
};

class DataTidakDitemukanException : public BioskopException {
public:
    DataTidakDitemukanException(const std::string& jenis, const std::string& kunci)
        : BioskopException(jenis + " '" + kunci + "' tidak ditemukan.") {}
};

class KursiTidakValidException : public BioskopException {
public:
    explicit KursiTidakValidException(const std::string& kursi)
        : BioskopException("Kode kursi '" + kursi + "' tidak valid (contoh: A1 sampai E8).") {}
};

class KursiTerisiException : public BioskopException {
public:
    explicit KursiTerisiException(const std::string& kursi)
        : BioskopException("Kursi " + kursi + " sudah terisi.") {}
};

class KursiDitahanException : public BioskopException {
public:
    explicit KursiDitahanException(const std::string& kursi)
        : BioskopException("Kursi " + kursi + " sedang ditahan pembeli lain (menunggu pembayaran). "
                           "Pilih kursi lain atau coba lagi sebentar.") {}
};

class JadwalLewatException : public BioskopException {
public:
    JadwalLewatException()
        : BioskopException("Jadwal ini sudah lewat / sudah dimulai, tidak bisa diproses.") {}
};

class PembayaranGagalException : public BioskopException {
public:
    explicit PembayaranGagalException(const std::string& pesan) : BioskopException(pesan) {}
};

class AksesDitolakException : public BioskopException {
public:
    explicit AksesDitolakException(const std::string& pesan) : BioskopException(pesan) {}
};

class OperasiDitolakException : public BioskopException {
public:
    explicit OperasiDitolakException(const std::string& pesan) : BioskopException(pesan) {}
};

class InputTidakValidException : public BioskopException {
public:
    explicit InputTidakValidException(const std::string& pesan) : BioskopException(pesan) {}
};

class DataRusakException : public BioskopException {
public:
    explicit DataRusakException(const std::string& pesan)
        : BioskopException("Data CSV rusak: " + pesan) {}
};

#endif
