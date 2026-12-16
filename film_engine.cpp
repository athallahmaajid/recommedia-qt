#include "film_engine.h"

#include <algorithm>

namespace
{

bool compareFilms(const Film& a, const Film& b, SortField field,
                  SortOrder order)
{
	bool lessThan = false;

	switch (field) {
	case SortField::Rating:
		if (a.rating != b.rating) {
			lessThan = a.rating < b.rating;
		} else {
			lessThan =
			    a.judul.compare(b.judul, Qt::CaseInsensitive) < 0;
		}
		break;
	case SortField::Tahun:
		if (a.tahun != b.tahun) {
			lessThan = a.tahun < b.tahun;
		} else {
			lessThan =
			    a.judul.compare(b.judul, Qt::CaseInsensitive) < 0;
		}
		break;
	case SortField::Durasi:
		if (a.durasiMenit != b.durasiMenit) {
			lessThan = a.durasiMenit < b.durasiMenit;
		} else {
			lessThan =
			    a.judul.compare(b.judul, Qt::CaseInsensitive) < 0;
		}
		break;
	case SortField::Judul:
		lessThan = a.judul.compare(b.judul, Qt::CaseInsensitive) < 0;
		break;
	}

	return (order == SortOrder::Ascending) ? lessThan : !lessThan;
}

void merge(QVector<Film>& arr, int left, int mid, int right, SortField field,
           SortOrder order)
{
	QVector<Film> leftPart;
	QVector<Film> rightPart;
	leftPart.reserve(mid - left + 1);
	rightPart.reserve(right - mid);

	for (int i = left; i <= mid; ++i) {
		leftPart.append(arr[i]);
	}
	for (int j = mid + 1; j <= right; ++j) {
		rightPart.append(arr[j]);
	}

	int i = 0;
	int j = 0;
	int k = left;

	while (i < leftPart.size() && j < rightPart.size()) {
		if (compareFilms(leftPart[i], rightPart[j], field, order)) {
			arr[k++] = leftPart[i++];
		} else {
			arr[k++] = rightPart[j++];
		}
	}

	while (i < leftPart.size()) {
		arr[k++] = leftPart[i++];
	}
	while (j < rightPart.size()) {
		arr[k++] = rightPart[j++];
	}
}

void mergeSortRecursive(QVector<Film>& arr, int left, int right,
                        SortField field, SortOrder order)
{
	if (left >= right) {
		return;
	}

	const int mid = left + (right - left) / 2;
	mergeSortRecursive(arr, left, mid, field, order);
	mergeSortRecursive(arr, mid + 1, right, field, order);
	merge(arr, left, mid, right, field, order);
}

} // namespace

namespace FilmEngine
{

QVector<Film> loadDummyFilms()
{
	return {{1, "Laskar Pelangi", "Drama", 2008, 125, 8.9},
	        {2, "The Raid", "Action", 2011, 101, 8.5},
	        {3, "Pengabdi Setan", "Horror", 2017, 107, 7.9},
	        {4, "Interstellar", "Sci-Fi", 2014, 169, 8.7},
	        {5, "Parasite", "Thriller", 2019, 132, 8.5},
	        {6, "Spirited Away", "Animation", 2001, 125, 8.6},
	        {7, "AADC", "Romance", 2002, 112, 7.8},
	        {8, "The Dark Knight", "Action", 2008, 152, 9.0},
	        {9, "Inception", "Sci-Fi", 2010, 148, 8.8},
	        {10, "Cek Toko Sebelah", "Comedy", 2016, 98, 8.1},
	        {11, "Whiplash", "Drama", 2014, 106, 8.5},
	        {12, "Get Out", "Horror", 2017, 104, 8.0},
	        {13, "Mad Max: Fury Road", "Action", 2015, 120, 8.1},
	        {14, "Your Name", "Animation", 2016, 112, 8.4},
	        {15, "Knives Out", "Mystery", 2019, 130, 7.9},
	        {16, "Ngeri-Ngeri Sedap", "Comedy", 2022, 114, 8.6},
	        {17, "Arrival", "Sci-Fi", 2016, 116, 7.9},
	        {18, "The Shawshank Redemption", "Drama", 1994, 142, 9.3},
	        {19, "Before Sunrise", "Romance", 1995, 101, 8.1},
	        {20, "Prisoners", "Thriller", 2013, 153, 8.1},
	        {21, "Spider-Man: Into the Spider-Verse", "Animation", 2018,
	         117, 8.4},
	        {22, "Impetigore", "Horror", 2019, 106, 7.4},
	        {23, "Dune: Part Two", "Sci-Fi", 2024, 166, 8.5},
	        {24, "The Prestige", "Mystery", 2006, 130, 8.5},
	        {25, "Agak Laen", "Comedy", 2024, 119, 8.3},
	        {26, "Se7en", "Thriller", 1995, 127, 8.6},
	        {27, "La La Land", "Romance", 2016, 128, 8.0},
	        {28, "Ford v Ferrari", "Drama", 2019, 152, 8.1},
	        {29, "John Wick", "Action", 2014, 101, 7.9},
	        {30, "Shutter Island", "Mystery", 2010, 138, 8.2}};
}

QStringList uniqueGenres(const QVector<Film>& films)
{
	QStringList genres;
	for (const Film& film : films) {
		if (!film.genre.isEmpty() &&
		    !genres.contains(film.genre, Qt::CaseInsensitive)) {
			genres.append(film.genre);
		}
	}
	std::sort(genres.begin(), genres.end(),
	          [](const QString& a, const QString& b) {
		          return a.compare(b, Qt::CaseInsensitive) < 0;
	          });
	return genres;
}

void mergeSort(QVector<Film>& films, SortField field, SortOrder order)
{
	if (films.size() <= 1) {
		return;
	}
	mergeSortRecursive(films, 0, films.size() - 1, field, order);
}

QVector<Film> searchAndFilter(const QVector<Film>& films, const QString& query,
                              const QString& genreFilter, int minYear,
                              double minRating)
{
	QVector<Film> results;
	const QString trimmedQuery = query.trimmed();

	for (const Film& film : films) {
		const bool matchesTitle =
		    trimmedQuery.isEmpty() ||
		    film.judul.contains(trimmedQuery, Qt::CaseInsensitive) ||
		    film.genre.contains(trimmedQuery, Qt::CaseInsensitive);

		const bool matchesGenre =
		    genreFilter.isEmpty() ||
		    genreFilter.compare("Semua", Qt::CaseInsensitive) == 0 ||
		    film.genre.compare(genreFilter, Qt::CaseInsensitive) == 0;

		const bool matchesYear = film.tahun >= minYear;
		const bool matchesRating = film.rating >= minRating;

		if (matchesTitle && matchesGenre && matchesYear &&
		    matchesRating) {
			results.append(film);
		}
	}

	return results;
}

int binarySearchById(const QVector<Film>& sortedByIdFilms, int targetId)
{
	int low = 0;
	int high = sortedByIdFilms.size() - 1;

	while (low <= high) {
		const int mid = low + (high - low) / 2;
		if (sortedByIdFilms[mid].id == targetId) {
			return mid;
		}
		if (sortedByIdFilms[mid].id < targetId) {
			low = mid + 1;
		} else {
			high = mid - 1;
		}
	}

	return -1;
}

} // namespace FilmEngine
