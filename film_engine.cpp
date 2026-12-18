#include "film_engine.h"

#include <algorithm>

namespace
{

// Perbandingan tiga arah agar urutan tetap konsisten (strict weak ordering)
// baik untuk Ascending maupun Descending.
int compareFilms(const Film& a, const Film& b, SortField field)
{
	int cmp = 0;

	switch (field) {
	case SortField::Rating:
		cmp = (a.rating < b.rating) ? -1 : (a.rating > b.rating ? 1 : 0);
		break;
	case SortField::Tahun:
		cmp = (a.tahun < b.tahun) ? -1 : (a.tahun > b.tahun ? 1 : 0);
		break;
	case SortField::Durasi:
		cmp = (a.durasiMenit < b.durasiMenit)
		          ? -1
		          : (a.durasiMenit > b.durasiMenit ? 1 : 0);
		break;
	case SortField::Judul: {
		const int result = a.judul.compare(b.judul, Qt::CaseInsensitive);
		cmp = (result < 0) ? -1 : (result > 0 ? 1 : 0);
		break;
	}
	case SortField::Id:
		cmp = (a.id < b.id) ? -1 : (a.id > b.id ? 1 : 0);
		break;
	}

	// Tie-breaker: judul lalu id, supaya hasil sort selalu deterministik.
	if (cmp == 0 && field != SortField::Judul) {
		const int byTitle = a.judul.compare(b.judul, Qt::CaseInsensitive);
		cmp = (byTitle < 0) ? -1 : (byTitle > 0 ? 1 : 0);
	}
	if (cmp == 0 && field != SortField::Id) {
		cmp = (a.id < b.id) ? -1 : (a.id > b.id ? 1 : 0);
	}

	return cmp;
}

bool isBefore(const Film& a, const Film& b, SortField field, SortOrder order)
{
	const int cmp = compareFilms(a, b, field);
	return (order == SortOrder::Ascending) ? (cmp < 0) : (cmp > 0);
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
		if (isBefore(leftPart[i], rightPart[j], field, order)) {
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

bool containsTag(const QStringList& tags, const QString& needle)
{
	const QString key = FilmEngine::normalizedKey(needle);
	for (const QString& tag : tags) {
		if (FilmEngine::normalizedKey(tag).contains(key)) {
			return true;
		}
	}
	return false;
}

} // namespace

namespace FilmEngine
{

QVector<Film> loadDummyFilms()
{
	return {{1,
	         "Laskar Pelangi",
	         "Drama",
	         2008,
	         125,
	         8.9,
	         "Anak-anak Belitung berjuang mendapat pendidikan layak lewat "
	         "sekolah Muhammadiyah yang nyaris ditutup.",
	         {"persahabatan", "pendidikan", "pedesaan"}},
	        {2,
	         "The Raid",
	         "Action",
	         2011,
	         101,
	         8.5,
	         "Tim SWAT terjebak saat membersihkan apartemen yang dikuasai "
	         "gembong narkoba.",
	         {"aksi", "gangster", "klaustrofobia"}},
	        {3,
	         "Pengabdi Setan",
	         "Horror",
	         2017,
	         107,
	         7.9,
	         "Kematian ibu membangkitkan teror makhluk halus di rumah "
	         "keluarga yang sedang berduka.",
	         {"horor", "keluarga", "supranatural"}},
	        {4,
	         "Interstellar",
	         "Sci-Fi",
	         2014,
	         169,
	         8.7,
	         "Mantan pilot NASA menembus lubang cacing demi mencari rumah "
	         "baru bagi umat manusia.",
	         {"sains", "keluarga", "waktu"}},
	        {5,
	         "Parasite",
	         "Thriller",
	         2019,
	         132,
	         8.5,
	         "Keluarga miskin menyusup ke rumah orang kaya dengan "
	         "konsekuensi yang mengerikan.",
	         {"kelas sosial", "satir", "keluarga"}},
	        {6,
	         "Spirited Away",
	         "Animation",
	         2001,
	         125,
	         8.6,
	         "Gadis kecil terjebak di dunia arwah dan berusaha "
	         "menyelamatkan orang tuanya.",
	         {"fantasi", "keluarga", "petualangan"}},
	        {7,
	         "AADC",
	         "Romance",
	         2002,
	         112,
	         7.8,
	         "Dua remaja SMA jatuh cinta meski terpisah oleh perbedaan "
	         "latar belakang.",
	         {"remaja", "cinta", "sekolah"}},
	        {8,
	         "The Dark Knight",
	         "Action",
	         2008,
	         152,
	         9.0,
	         "Batman berhadapan dengan Joker yang menebar kekacauan di "
	         "Gotham.",
	         {"superhero", "moralitas", "kekacauan"}},
	        {9,
	         "Inception",
	         "Sci-Fi",
	         2010,
	         148,
	         8.8,
	         "Pencuri spesialis menanam sebuah ide di alam mimpi targetnya.",
	         {"mimpi", "heist", "waktu"}},
	        {10,
	         "Cek Toko Sebelah",
	         "Comedy",
	         2016,
	         98,
	         8.1,
	         "Dua kakak beradik berebut merawat ayah dan mempertahankan "
	         "toko keluarga.",
	         {"keluarga", "komedi", "kelas menengah"}},
	        {11,
	         "Whiplash",
	         "Drama",
	         2014,
	         106,
	         8.5,
	         "Drummer muda mengejar kesempurnaan di bawah didikan guru yang "
	         "kejam.",
	         {"ambisi", "musik", "obsesi"}},
	        {12,
	         "Get Out",
	         "Horror",
	         2017,
	         104,
	         8.0,
	         "Pemuda kulit hitam terjebak konspirasi hipnosis saat "
	         "mengunjungi keluarga pacarnya.",
	         {"rasisme", "satir", "horor"}},
	        {13,
	         "Mad Max: Fury Road",
	         "Action",
	         2015,
	         120,
	         8.1,
	         "Max dan Furiosa berjuang melintasi gurun pasca-apokaliptik "
	         "untuk merebut kebebasan.",
	         {"distopia", "aksi", "pembebasan"}},
	        {14,
	         "Your Name",
	         "Animation",
	         2016,
	         112,
	         8.4,
	         "Dua remaja bertukar tubuh dan saling mencari lewat benang "
	         "merah takdir.",
	         {"cinta", "fantasi", "bencana"}},
	        {15,
	         "Knives Out",
	         "Mystery",
	         2019,
	         130,
	         7.9,
	         "Detektif menyelidiki kematian novelis di tengah keluarga yang "
	         "penuh rahasia.",
	         {"misteri", "keluarga", "satir"}},
	        {16,
	         "Ngeri-Ngeri Sedap",
	         "Comedy",
	         2022,
	         114,
	         8.6,
	         "Keluarga Batak harus berpura-pura harmonis demi pernikahan "
	         "adik mereka.",
	         {"keluarga", "budaya", "komedi"}},
	        {17,
	         "Arrival",
	         "Sci-Fi",
	         2016,
	         116,
	         7.9,
	         "Ahli bahasa dipanggil militer untuk menerjemahkan bahasa alien "
	         "yang misterius.",
	         {"alien", "bahasa", "waktu"}},
	        {18,
	         "The Shawshank Redemption",
	         "Drama",
	         1994,
	         142,
	         9.3,
	         "Bankir yang salah divonis membangun harapan di penjara bersama "
	         "teman satu selnya.",
	         {"harapan", "persahabatan", "penjara"}},
	        {19,
	         "Before Sunrise",
	         "Romance",
	         1995,
	         101,
	         8.1,
	         "Dua orang asing berjalan sepanjang malam di Wina dan saling "
	         "membuka cerita.",
	         {"cinta", "percakapan", "perjalanan"}},
	        {20,
	         "Prisoners",
	         "Thriller",
	         2013,
	         153,
	         8.1,
	         "Ayah mencari anaknya yang hilang dan menemukan jaringan "
	         "penculikan.",
	         {"misteri", "keluarga", "kejahatan"}},
	        {21,
	         "Spider-Man: Into the Spider-Verse",
	         "Animation",
	         2018,
	         117,
	         8.4,
	         "Remaja Brooklyn menjadi Spider-Man dan menemukan keluarga "
	         "barunya di lintas dimensi.",
	         {"superhero", "remaja", "keluarga"}},
	        {22,
	         "Impetigore",
	         "Horror",
	         2019,
	         106,
	         7.4,
	         "Perempuan mewarisi rumah kosong di desa dan menemukan kutukan "
	         "masa lalu keluarganya.",
	         {"horor", "budaya", "warisan"}},
	        {23,
	         "Dune: Part Two",
	         "Sci-Fi",
	         2024,
	         166,
	         8.5,
	         "Paul Atreides bersekutu dengan Fremen untuk membalas "
	         "keluarganya di planet Arrakis.",
	         {"distopia", "politik", "agama"}},
	        {24,
	         "The Prestige",
	         "Mystery",
	         2006,
	         130,
	         8.5,
	         "Dua pesulap saling bersaing hingga mengorbankan segalanya demi "
	         "ilusi terbaik.",
	         {"obsesi", "pengkhianatan", "sains"}},
	        {25,
	         "Agak Laen",
	         "Comedy",
	         2024,
	         119,
	         8.3,
	         "Empat penjaga rumah hantu harus menutupi kematian yang mereka "
	         "sebabkan.",
	         {"komedi", "horor", "persahabatan"}},
	        {26,
	         "Se7en",
	         "Thriller",
	         1995,
	         127,
	         8.6,
	         "Dua detektif mengejar pembunuh yang memakai tujuh dosa sebagai "
	         "pola kejahatan.",
	         {"misteri", "kejahatan", "moralitas"}},
	        {27,
	         "La La Land",
	         "Romance",
	         2016,
	         128,
	         8.0,
	         "Pianis jazz dan aktris muda mengejar mimpi di Los Angeles.",
	         {"musik", "cinta", "ambisi"}},
	        {28,
	         "Ford v Ferrari",
	         "Drama",
	         2019,
	         152,
	         8.1,
	         "Insinyur dan pembalap bersaing di Le Mans melawan dominasi "
	         "Ferrari.",
	         {"balapan", "ambisi", "persahabatan"}},
	        {29,
	         "John Wick",
	         "Action",
	         2014,
	         101,
	         7.9,
	         "Mantan pembunuh bayaran kembali beraksi setelah anjingnya "
	         "dibunuh.",
	         {"aksi", "balas dendam", "dunia bawah"}},
	        {30,
	         "Shutter Island",
	         "Mystery",
	         2010,
	         138,
	         8.2,
	         "Marsekal menyelidiki hilangnya pasien di rumah sakit jiwa yang "
	         "terisolasi.",
	         {"misteri", "psikologis", "isolasi"}}};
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

QVector<Film> searchAndFilter(const QVector<Film>& films,
                              const FilterCriteria& criteria)
{
	QVector<Film> results;

	// Setiap kata kunci harus cocok (AND) di salah satu atribut film.
	const QStringList tokens =
	    criteria.query.simplified().split(QLatin1Char(' '), Qt::SkipEmptyParts);

	for (const Film& film : films) {
		bool matchesQuery = true;
		for (const QString& token : tokens) {
			const bool hit =
			    film.judul.contains(token, Qt::CaseInsensitive) ||
			    film.genre.contains(token, Qt::CaseInsensitive) ||
			    film.sinopsis.contains(token, Qt::CaseInsensitive) ||
			    containsTag(film.tema, token);
			if (!hit) {
				matchesQuery = false;
				break;
			}
		}
		if (!matchesQuery) {
			continue;
		}

		const bool matchesGenre =
		    criteria.genre.isEmpty() ||
		    criteria.genre.compare("Semua", Qt::CaseInsensitive) == 0 ||
		    film.genre.compare(criteria.genre, Qt::CaseInsensitive) == 0;

		const bool matchesYear = film.tahun >= criteria.minYear;
		const bool matchesRating = film.rating >= criteria.minRating;
		const bool matchesDuration =
		    criteria.maxDuration <= 0 ||
		    film.durasiMenit <= criteria.maxDuration;

		if (matchesGenre && matchesYear && matchesRating &&
		    matchesDuration) {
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

int indexOfId(const QVector<Film>& films, int id)
{
	for (int i = 0; i < films.size(); ++i) {
		if (films.at(i).id == id) {
			return i;
		}
	}
	return -1;
}

QString normalizedKey(const QString& text)
{
	return text.trimmed().toLower();
}

} // namespace FilmEngine
