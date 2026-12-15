#ifndef PELANGGAN_H
#define PELANGGAN_H

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

// Class abstrak Pelanggan (member). Level menentukan diskon (polimorfisme).
//   BIASA  : diskon 0%    (total belanja < Rp300.000)
//   SILVER : diskon 5%    (total belanja >= Rp300.000)
//   GOLD   : diskon 10%   (total belanja >= Rp1.000.000)
class Pelanggan {
protected:
    int id;
    std::string nama;
    std::string telepon;
    double totalBelanja;

public:
    static constexpr double BATAS_SILVER = 300000;
    static constexpr double BATAS_GOLD = 1000000;

    Pelanggan(int id, const std::string& nama, const std::string& telepon, double totalBelanja);
    virtual ~Pelanggan() = default;

    virtual double diskonPersen() const = 0;   // 0.0 - 1.0
    virtual std::string getTipe() const = 0;
    virtual int getLevel() const = 0;          // 0 = BIASA, 1 = SILVER, 2 = GOLD

    double hitungDiskon(double jumlah) const;  // hasil dibulatkan ke rupiah

    int getId() const;
    std::string getNama() const;
    std::string getTelepon() const;
    double getTotalBelanja() const;

    void tambahBelanja(double jumlah);
    void kurangiBelanja(double jumlah);

    std::string toCSV() const;

    static std::unique_ptr<Pelanggan> buat(const std::string& tipe, int id,
                                           const std::string& nama, const std::string& telepon,
                                           double totalBelanja);
    static std::unique_ptr<Pelanggan> fromCSV(const std::vector<std::string>& kolom);
    static std::string tipeUntukBelanja(double totalBelanja);
};

class PelangganBiasa : public Pelanggan {
public:
    using Pelanggan::Pelanggan;
    double diskonPersen() const override;
    std::string getTipe() const override;
    int getLevel() const override;
};

class PelangganSilver : public Pelanggan {
public:
    using Pelanggan::Pelanggan;
    double diskonPersen() const override;
    std::string getTipe() const override;
    int getLevel() const override;
};

class PelangganGold : public Pelanggan {
public:
    using Pelanggan::Pelanggan;
    double diskonPersen() const override;
    std::string getTipe() const override;
    int getLevel() const override;
};

std::ostream& operator<<(std::ostream& os, const Pelanggan& p);   // satu baris tabel

#endif
