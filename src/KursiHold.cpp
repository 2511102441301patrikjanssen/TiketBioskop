#include "KursiHold.h"
#include "Exceptions.h"

KursiHold::KursiHold(int idJadwal, const std::string& kursi, const std::string& sesi,
                     long long kadaluarsa)
    : idJadwal(idJadwal), kursi(kursi), sesi(sesi), kadaluarsa(kadaluarsa) {}

int KursiHold::getIdJadwal() const { return idJadwal; }
std::string KursiHold::getKursi() const { return kursi; }
std::string KursiHold::getSesi() const { return sesi; }
long long KursiHold::getKadaluarsa() const { return kadaluarsa; }

bool KursiHold::aktif(long long sekarang) const { return kadaluarsa > sekarang; }

std::string KursiHold::toCSV() const {
    return std::to_string(idJadwal) + "," + kursi + "," + sesi + "," + std::to_string(kadaluarsa);
}

KursiHold KursiHold::fromCSV(const std::vector<std::string>& k) {
    if (k.size() < 4) throw DataRusakException("kolom hold kurang dari 4");
    return KursiHold(std::stoi(k[0]), k[1], k[2], std::stoll(k[3]));
}
