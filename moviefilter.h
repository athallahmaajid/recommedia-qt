#pragma once
#include "movie.h"
#include <string>
#include <vector>

struct FilterCriteria {
    std::string genre;          // kosong = semua genre
    int yearMin = 0;            // 0 = tanpa batas
    int yearMax = 0;
    int maxDuration = 0;        // 0 = tanpa batas (menit)
    double minRating = 0.0;
    std::string keyword;        // cari di judul, sutradara, genre, tags (semua kata harus cocok)
};

namespace MovieFilter {
std::vector<Movie> apply(const std::vector<Movie>& all, const FilterCriteria& c);
std::vector<std::string> distinctGenres(const std::vector<Movie>& all); // isi combo box
bool matchesKeyword(const Movie& m, const std::string& keyword);
}
