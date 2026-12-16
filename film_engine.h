#ifndef FILM_ENGINE_H
#define FILM_ENGINE_H

#include <QString>
#include <QVector>

struct Film {
	int id = 0;
	QString judul;
	QString genre;
	int tahun = 0;
	int durasiMenit = 0;
	double rating = 0.0;
};

enum class SortField { Rating, Tahun, Durasi, Judul };

enum class SortOrder { Ascending, Descending };

namespace FilmEngine
{

// Memuat 30 dataset film dummy awal (bisa diganti/ditimpa dataset final tim)
QVector<Film> loadDummyFilms();

// Mengambil daftar genre unik untuk dropdown filter di UI
QStringList uniqueGenres(const QVector<Film>& films);

// Sorting menggunakan Merge Sort (bukan Bubble Sort)
void mergeSort(QVector<Film>& films, SortField field, SortOrder order);

// Searching berdasarkan kata kunci judul (case-insensitive substring) + filter
// opsional
QVector<Film> searchAndFilter(const QVector<Film>& films, const QString& query,
                              const QString& genreFilter = QString(),
                              int minYear = 0, double minRating = 0.0);

// Binary search berdasarkan ID setelah data diurutkan menaik berdasarkan ID
int binarySearchById(const QVector<Film>& sortedByIdFilms, int targetId);

} // namespace FilmEngine

#endif // FILM_ENGINE_H
