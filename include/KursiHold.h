#ifndef KURSIHOLD_H
#define KURSIHOLD_H

#include <string>
#include <vector>

// Class KursiHold: kursi yang ditahan sementara untuk satu pembeli (sesi program)
// selama ia membayar. Kalau waktunya habis, kursi otomatis bebas lagi.
class KursiHold {
private:
    int idJadwal;
    std::string kursi;
    std::string sesi;        // pengenal program/pembeli yang menahan
    long long kadaluarsa;    // detik sejak 1970

public:
    KursiHold(int idJadwal, const std::string& kursi, const std::string& sesi,
              long long kadaluarsa);

    int getIdJadwal() const;
    std::string getKursi() const;
    std::string getSesi() const;
    long long getKadaluarsa() const;

    bool aktif(long long sekarang) const;   // true jika belum kadaluarsa

    std::string toCSV() const;
    static KursiHold fromCSV(const std::vector<std::string>& kolom);
};

#endif
