#ifndef PEMBAYARAN_H
#define PEMBAYARAN_H

#include <memory>
#include <string>
#include <vector>

// Class abstrak Pembayaran. Setiap metode punya biaya layanan dan
// cara proses sendiri (polimorfisme).
//   TUNAI    : biaya 0
//   QRIS     : biaya 0,7% dari jumlah setelah diskon
//   TRANSFER : biaya tetap Rp2.500
class Pembayaran {
protected:
    std::string id;
    std::string tanggal;          // YYYY-MM-DD HH:MM
    int idPelanggan;              // 0 = bukan member
    std::string namaPelanggan;
    std::vector<std::string> kodeTiket;
    double subtotal;
    double diskon;
    double biayaAdmin;
    double total;
    double refund;
    std::string status;           // LUNAS, REFUND_SEBAGIAN, DIBATALKAN

public:
    Pembayaran(const std::string& id, const std::string& tanggal, int idPelanggan,
               const std::string& nama, double subtotal, double diskon);
    virtual ~Pembayaran() = default;

    virtual double hitungBiaya(double jumlah) const = 0;
    virtual std::string getMetode() const = 0;
    virtual void proses() const = 0;   // interaksi pembayaran; throw PembayaranGagalException

    void setId(const std::string& v);
    void hitungTotal();                                   // isi biayaAdmin dan total
    void tambahKodeTiket(const std::string& kode);
    double hitungRefund(double hargaTiket) const;         // hanya menghitung
    double terapkanRefund(const std::string& kode, double hargaTiket);
    double rasioNetto() const;                            // porsi harga tiket setelah diskon
    double getNetto() const;                              // total - refund

    void setRincian(double biaya, double total, double refund, const std::string& status,
                    const std::vector<std::string>& kode);

    std::string getId() const;
    std::string getTanggal() const;
    int getIdPelanggan() const;
    std::string getNama() const;
    const std::vector<std::string>& getKodeTiket() const;
    double getSubtotal() const;
    double getDiskon() const;
    double getBiayaAdmin() const;
    double getTotal() const;
    double getRefund() const;
    std::string getStatus() const;

    std::string toCSV() const;

    static std::unique_ptr<Pembayaran> buat(const std::string& metode, const std::string& id,
                                            const std::string& tanggal, int idPelanggan,
                                            const std::string& nama, double subtotal,
                                            double diskon);
    static std::unique_ptr<Pembayaran> fromCSV(const std::vector<std::string>& kolom);
};

class PembayaranTunai : public Pembayaran {
public:
    using Pembayaran::Pembayaran;
    double hitungBiaya(double jumlah) const override;
    std::string getMetode() const override;
    void proses() const override;
};

class PembayaranQRIS : public Pembayaran {
public:
    using Pembayaran::Pembayaran;
    double hitungBiaya(double jumlah) const override;
    std::string getMetode() const override;
    void proses() const override;
};

class PembayaranTransfer : public Pembayaran {
public:
    using Pembayaran::Pembayaran;
    double hitungBiaya(double jumlah) const override;
    std::string getMetode() const override;
    void proses() const override;
};

#endif
