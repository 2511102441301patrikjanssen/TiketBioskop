#ifndef FILM_H
#define FILM_H

#include <iosfwd>
#include <string>
#include <vector>

// Class Film: menyimpan data satu film
class Film {
private:
    int id;
    std::string judul;
    std::string genre;
    int durasi;      // menit
    double rating;   // 0 - 10

public:
    Film(int id, const std::string& judul, const std::string& genre,
         int durasi, double rating);

    int getId() const;
    std::string getJudul() const;
    std::string getGenre() const;
    int getDurasi() const;
    double getRating() const;

    void setJudul(const std::string& v);
    void setGenre(const std::string& v);
    void setDurasi(int v);
    void setRating(double v);

    std::string toCSV() const;
    static Film fromCSV(const std::vector<std::string>& kolom);
};

// Operator overloading
std::ostream& operator<<(std::ostream& os, const Film& f);   // cetak satu baris tabel
bool operator<(const Film& a, const Film& b);                // urut berdasarkan judul

#endif
