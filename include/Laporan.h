#ifndef LAPORAN_H
#define LAPORAN_H

#include "Bioskop.h"

// Class Laporan: membaca data Bioskop (read-only) lalu menampilkan statistik
class Laporan {
private:
    const Bioskop& bioskop;

public:
    explicit Laporan(const Bioskop& b);

    void ringkasan() const;
    void pendapatanPerFilm() const;
    void pendapatanPerHari() const;
    void filmTerlaris() const;
    void keterisianStudio() const;
};

#endif
