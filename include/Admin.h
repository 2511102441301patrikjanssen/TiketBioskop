#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include "Bioskop.h"

// Class Admin: login dan panel pengelolaan (film, jadwal, member, laporan)
class Admin {
private:
    Bioskop& bioskop;
    static const std::string USERNAME;
    static const std::string PASSWORD;

    void login() const;   // throw AksesDitolakException jika gagal 3 kali
    void menuTambahFilm();
    void menuUbahFilm();
    void menuHapusFilm();
    void menuTambahJadwal();
    void menuUbahJadwal();
    void menuHapusJadwal();

public:
    explicit Admin(Bioskop& b);
    void menu();
};

#endif
