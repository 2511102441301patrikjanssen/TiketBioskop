#ifndef TIKET_H
#define TIKET_H

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

// Class abstrak Tiket (base class) -> polimorfisme lewat hitungHarga()
class Tiket {
protected:
    std::string kode;
    int idJadwal;
    std::string kursi;
    std::string namaPelanggan;
    double hargaDasar;
    std::string idBayar;   // transaksi pembayaran yang membeli tiket ini

public:
    Tiket(const std::string& kode, int idJadwal, const std::string& kursi,
          const std::string& nama, double hargaDasar, const std::string& idBayar);
    virtual ~Tiket() = default;

    virtual double hitungHarga() const = 0;      // pure virtual
    virtual std::string getTipe() const = 0;     // pure virtual

    std::string getKode() const;
    int getIdJadwal() const;
    std::string getKursi() const;
    std::string getNama() const;
    double getHargaDasar() const;
    std::string getIdBayar() const;

    void setKursi(const std::string& k);
    void setIdJadwal(int id);

    std::string toCSV() const;

    // Factory: tipe ("REGULER"/"VIP") menentukan subclass yang dibuat
    static std::unique_ptr<Tiket> buat(const std::string& tipe, const std::string& kode,
                                       int idJadwal, const std::string& kursi,
                                       const std::string& nama, double hargaDasar,
                                       const std::string& idBayar);
    static std::unique_ptr<Tiket> fromCSV(const std::vector<std::string>& kolom);
};

// Tiket reguler: harga = harga dasar
class TiketReguler : public Tiket {
public:
    using Tiket::Tiket;
    double hitungHarga() const override;
    std::string getTipe() const override;
};

// Tiket VIP: harga dasar x 1.5 + biaya layanan Rp10.000
class TiketVIP : public Tiket {
public:
    using Tiket::Tiket;
    double hitungHarga() const override;
    std::string getTipe() const override;
};

// Operator overloading
bool operator==(const Tiket& a, const Tiket& b);              // jadwal & kursi sama = bentrok
std::ostream& operator<<(std::ostream& os, const Tiket& t);   // ringkasan satu baris

#endif
