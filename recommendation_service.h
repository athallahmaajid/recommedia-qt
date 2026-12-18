#ifndef RECOMMENDATION_SERVICE_H
#define RECOMMENDATION_SERVICE_H

#include "film_engine.h"
#include "film_graph.h"

#include <QHash>
#include <QStringList>
#include <QVector>

// ============================================================================
// Lapisan penghubung antara UI Qt dan logika struktur data.
//
// MainWindow tidak pernah menyentuh Graph secara langsung: semua permintaan
// (katalog, filter + sorting, detail film, rekomendasi) lewat service ini.
// Dengan begitu alur aplikasi tetap satu arah:
//
//   event Qt -> RecommendationService -> FilmEngine / FilmGraph -> hasil -> UI
// ============================================================================
class RecommendationService
{
      public:
	RecommendationService();

	// Katalog lengkap (sudah terurut menaik berdasarkan id).
	const QVector<Film>& films() const;
	QStringList genres() const;

	// Pencarian O(log n) memakai binary search pada id.
	Film filmById(int filmId) const;
	bool hasFilm(int filmId) const;

	// Mengubah daftar id (mis. isi Stack/Queue) menjadi data film utuh.
	QVector<Film> filmsByIds(const QVector<int>& ids) const;

	const FilmGraph::FilmGraph& graph() const;

	// Rekomendasi dari struktur Graph untuk satu film.
	QVector<FilmGraph::Recommendation> recommendationsFor(int filmId,
	                                                      int limit = 8) const;

	// Pipeline utama tabel: filter -> Merge Sort -> siap dirender.
	QVector<Film> searchAndSort(const FilterCriteria& criteria,
	                            SortField field, SortOrder order) const;

      private:
	QVector<Film> m_films;
	QHash<int, int> m_indexById;
	FilmGraph::FilmGraph m_graph;
};

#endif // RECOMMENDATION_SERVICE_H
