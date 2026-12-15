#include "Film.h"
#include <iomanip>
#include <iostream>
#include <sstream>
#include "Exceptions.h"
#include "Util.h"

Film::Film(int id, const std::string& judul, const std::string& genre,
           int durasi, double rating)
    : id(id), judul(judul), genre(genre), durasi(durasi), rating(rating) {}

int Film::getId() const { return id; }
std::string Film::getJudul() const { return judul; }
std::string Film::getGenre() const { return genre; }
int Film::getDurasi() const { return durasi; }
double Film::getRating() const { return rating; }

void Film::setJudul(const std::string& v) { judul = v; }
void Film::setGenre(const std::string& v) { genre = v; }
void Film::setDurasi(int v) { durasi = v; }
void Film::setRating(double v) { rating = v; }

std::string Film::toCSV() const {
    std::ostringstream ss;
    ss << id << "," << judul << "," << genre << "," << durasi << ","
       << std::fixed << std::setprecision(1) << rating;
    return ss.str();
}

Film Film::fromCSV(const std::vector<std::string>& k) {
    if (k.size() < 5) throw DataRusakException("kolom film kurang dari 5");
    return Film(std::stoi(k[0]), k[1], k[2], std::stoi(k[3]), std::stod(k[4]));
}

std::ostream& operator<<(std::ostream& os, const Film& f) {
    auto flagLama = os.flags();
    auto presisiLama = os.precision();
    os << std::left << std::setw(4) << f.getId()
       << std::setw(30) << Util::potong(f.getJudul(), 28)
       << std::setw(12) << f.getGenre()
       << std::setw(8) << (std::to_string(f.getDurasi()) + "m")
       << std::fixed << std::setprecision(1) << f.getRating();
    os.flags(flagLama);
    os.precision(presisiLama);
    return os;
}

bool operator<(const Film& a, const Film& b) {
    return Util::toLower(a.getJudul()) < Util::toLower(b.getJudul());
}
