#ifndef JADWAL_H
#define JADWAL_H

#include <set>
#include <string>
#include <vector>

// Class Jadwal: satu sesi tayang (film + studio + waktu) beserta denah kursinya
class Jadwal {
private:
    int id;
    int idFilm;
    std::string studio;
    std::string tanggal;   // YYYY-MM-DD
    std::string jam;       // HH:MM
    double harga;          // harga dasar
    std::string tipe;      // "REGULER" atau "VIP"
    std::set<std::string> kursiTerisi;
    std::set<std::string> kursiTahan;   // ditahan pembeli lain (sementara, tidak disimpan)

public:
    static constexpr int BARIS = 5;   // A - E
    static constexpr int KOLOM = 8;   // 1 - 8
    static constexpr int KAPASITAS = BARIS * KOLOM;

    Jadwal(int id, int idFilm, const std::string& studio,
           const std::string& tanggal, const std::string& jam,
           double harga, const std::string& tipe);

    int getId() const;
    int getIdFilm() const;
    std::string getStudio() const;
    std::string getTanggal() const;
    std::string getJam() const;
    double getHarga() const;
    std::string getTipe() const;
    std::string waktu() const;   // "YYYY-MM-DD HH:MM"

    void setStudio(const std::string& v);
    void setTanggal(const std::string& v);
    void setJam(const std::string& v);
    void setHarga(double v);

    bool sudahLewat(const std::string& sekarang) const;

    bool kursiValid(const std::string& kursi) const;
    bool kursiTersedia(const std::string& kursi) const;
    void isiKursi(const std::string& kursi);        // throw jika tidak valid / terisi
    void kosongkanKursi(const std::string& kursi);
    void setKursiTahan(const std::set<std::string>& tahan);
    bool kursiDitahan(const std::string& kursi) const;
    int jumlahKursiKosong() const;
    int jumlahKursiTerisi() const;

    void tampilDenah() const;
    std::string toCSV() const;
    static Jadwal fromCSV(const std::vector<std::string>& kolom);
};

// Urut berdasarkan waktu tayang
bool operator<(const Jadwal& a, const Jadwal& b);

#endif
