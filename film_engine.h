#ifndef FILM_ENGINE_H
#define FILM_ENGINE_H

#include <QString>
#include <QStringList>
#include <QVector>

// Satu baris data film. `tema` dipakai oleh modul Graph untuk menghitung
// kemiripan antar-film di luar genre.
struct Film {
	int id = 0;
	QString judul;
	QString genre;
	int tahun = 0;
	int durasiMenit = 0;
	double rating = 0.0;
	QString sinopsis;
	QStringList tema;
};

// Id hanya dipakai secara internal (mis. mengurutkan master data sebelum
// binary search) sehingga tidak ditampilkan sebagai pilihan di UI.
enum class SortField { Rating, Tahun, Durasi, Judul, Id };

enum class SortOrder { Ascending, Descending };

// Kriteria penyaringan yang dikirim dari UI ke lapisan logika.
// Nilai default berarti "tanpa batas".
struct FilterCriteria {
	QString query;
	QString genre;
	int minYear = 0;
	int maxDuration = 0; // 0 = tanpa batas durasi
	double minRating = 0.0;
};

namespace FilmEngine
{

// Memuat 30 dataset film dummy awal (bisa diganti/ditimpa dataset final tim)
QVector<Film> loadDummyFilms();

// Mengambil daftar genre unik untuk dropdown filter di UI
QStringList uniqueGenres(const QVector<Film>& films);

// Sorting menggunakan Merge Sort (bukan Bubble Sort)
void mergeSort(QVector<Film>& films, SortField field, SortOrder order);

// Searching berdasarkan kata kunci (judul/genre/tema/sinopsis,
// case-insensitive) + filter genre, tahun minimum, durasi maksimum, dan
// rating minimum.
QVector<Film> searchAndFilter(const QVector<Film>& films,
                              const FilterCriteria& criteria);

// Binary search berdasarkan ID setelah data diurutkan menaik berdasarkan ID
int binarySearchById(const QVector<Film>& sortedByIdFilms, int targetId);

// Pencarian linear berdasarkan ID (dipakai untuk data yang belum tentu
// terurut, mis. hasil filter yang sedang tampil di tabel).
int indexOfId(const QVector<Film>& films, int id);

// Kunci normalisasi (lowercase + trim) agar perbandingan genre/tema konsisten
// antara tabel, filter, dan pembentukan relasi Graph.
QString normalizedKey(const QString& text);

} // namespace FilmEngine

#endif // FILM_ENGINE_H
