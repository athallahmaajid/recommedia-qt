#include "film_helper.h"
#include <algorithm>

namespace FilmHelper
{

bool isValidFilm(const Film& film, QString* reason)
{
	if (film.id <= 0) {
		if (reason) {
			*reason = "ID film tidak valid";
		}
		return false;
	}
	if (film.judul.trimmed().isEmpty()) {
		if (reason) {
			*reason = "Judul kosong";
		}
		return false;
	}
	if (film.genre.trimmed().isEmpty()) {
		if (reason) {
			*reason = "Genre kosong";
		}
		return false;
	}
	if (film.tahun < 1888 || film.tahun > 2035) {
		if (reason) {
			*reason = "Tahun di luar rentang wajar";
		}
		return false;
	}
	if (film.durasiMenit <= 0 || film.durasiMenit > 1000) {
		if (reason) {
			*reason = "Durasi tidak valid";
		}
		return false;
	}
	if (film.rating < 0.0 || film.rating > 10.0) {
		if (reason) {
			*reason = "Rating di luar rentang 0-10";
		}
		return false;
	}

	if (reason) {
		reason->clear();
	}
	return true;
}

QString formatDuration(int minutes)
{
	if (minutes <= 0) {
		return QStringLiteral("-");
	}
	if (minutes < 60) {
		return QStringLiteral("%1m").arg(minutes);
	}

	const int hours = minutes / 60;
	const int rem = minutes % 60;
	if (rem == 0) {
		return QStringLiteral("%1j").arg(hours);
	}
	return QStringLiteral("%1j %2m").arg(hours).arg(rem);
}

QString formatRatingBadge(double rating)
{
	const double clamped = std::clamp(rating, 0.0, 10.0);
	return QStringLiteral("★ %1/10").arg(clamped, 0, 'f', 1);
}

QString formatFilmMeta(const Film& film)
{
	return QStringLiteral("%1 · %2 · %3 (%4 mnt) · %5")
	    .arg(film.genre.trimmed().isEmpty() ? QStringLiteral("Tanpa Genre")
	                                        : film.genre)
	    .arg(film.tahun)
	    .arg(formatDuration(film.durasiMenit))
	    .arg(film.durasiMenit)
	    .arg(formatRatingBadge(film.rating));
}

QString formatThemes(const QStringList& tema, int maxItems)
{
	QStringList cleaned;
	for (const QString& t : tema) {
		const QString trimmed = t.trimmed();
		if (!trimmed.isEmpty() &&
		    !cleaned.contains(trimmed, Qt::CaseInsensitive)) {
			cleaned.append(trimmed);
		}
	}

	if (cleaned.isEmpty()) {
		return QStringLiteral("-");
	}
	if (maxItems > 0 && cleaned.size() > maxItems) {
		QStringList sliced = cleaned.mid(0, maxItems);
		return QStringLiteral("%1 (+%2)")
		    .arg(sliced.join(QStringLiteral(", ")))
		    .arg(cleaned.size() - maxItems);
	}
	return cleaned.join(QStringLiteral(", "));
}

CatalogStats computeStats(const QVector<Film>& films)
{
	CatalogStats stats;
	stats.totalFilms = films.size();

	double ratingSum = 0.0;
	int ratingCount = 0;
	double durationSum = 0.0;
	int durationCount = 0;

	for (const Film& film : films) {
		QString reason;
		if (isValidFilm(film, &reason)) {
			++stats.validFilms;
		} else {
			++stats.invalidFilms;
		}

		if (film.rating > 0.0) {
			ratingSum += film.rating;
			++ratingCount;
		}
		if (film.durasiMenit > 0) {
			durationSum += film.durasiMenit;
			++durationCount;
		}
		if (film.tahun > 0) {
			if (stats.minYear == 0 || film.tahun < stats.minYear) {
				stats.minYear = film.tahun;
			}
			if (film.tahun > stats.maxYear) {
				stats.maxYear = film.tahun;
			}
		}
	}

	if (ratingCount > 0) {
		stats.averageRating = ratingSum / ratingCount;
	}
	if (durationCount > 0) {
		stats.averageDuration = durationSum / durationCount;
	}
	return stats;
}

QString formatStatsSummary(const QVector<Film>& films)
{
	const CatalogStats stats = computeStats(films);
	if (stats.totalFilms == 0) {
		return QStringLiteral("Katalog kosong.");
	}

	QString yearRange = QStringLiteral("-");
	if (stats.minYear > 0 && stats.maxYear > 0) {
		yearRange = (stats.minYear == stats.maxYear)
		                ? QString::number(stats.minYear)
		                : QStringLiteral("%1–%2")
		                      .arg(stats.minYear)
		                      .arg(stats.maxYear);
	}

	QString base =
	    QStringLiteral(
	        "Valid: %1/%2 · Rata-rata %3 · Durasi ~%4 · Rentang %5")
	        .arg(stats.validFilms)
	        .arg(stats.totalFilms)
	        .arg(formatRatingBadge(stats.averageRating))
	        .arg(formatDuration(
	            static_cast<int>(stats.averageDuration + 0.5)))
	        .arg(yearRange);

	if (stats.invalidFilms > 0) {
		base += QStringLiteral(" · %1 data perlu cek")
		            .arg(stats.invalidFilms);
	}
	return base;
}

} // namespace FilmHelper
