
#ifndef FILM_HELPER_H
#define FILM_HELPER_H

#include "film_engine.h"

#include <QString>
#include <QVector>

namespace FilmHelper
{

struct CatalogStats {
	int totalFilms = 0;
	int validFilms = 0;
	int invalidFilms = 0;
	double averageRating = 0.0;
	double averageDuration = 0.0;
	int minYear = 0;
	int maxYear = 0;
};

// Validasi dasar satu record film (judul, genre, tahun, durasi, rating).
bool isValidFilm(const Film& film, QString* reason = nullptr);

// Formatter durasi: mis. 125 -> "2j 5m" (atau "45m" jika < 60).
QString formatDuration(int minutes);

// Formatter badge rating singkat: mis. 8.75 -> "★ 8.8/10".
QString formatRatingBadge(double rating);

// Ringkasan meta satu baris untuk panel detail/daftar.
QString formatFilmMeta(const Film& film);

// Formatter daftar tema dengan batas jumlah item agar tidak kepanjangan.
QString formatThemes(const QStringList& tema, int maxItems = 4);

// Hitung statistik ringkas dari koleksi film (mengabaikan rating/tahun nol).
CatalogStats computeStats(const QVector<Film>& films);

// Teks status singkat untuk ditampilkan di UI.
QString formatStatsSummary(const QVector<Film>& films);

} // namespace FilmHelper

#endif // FILM_HELPER_H
