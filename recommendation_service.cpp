#include "recommendation_service.h"

RecommendationService::RecommendationService()
{
	m_films = FilmEngine::loadDummyFilms();

	// Master data selalu urut id menaik agar binary search valid.
	FilmEngine::mergeSort(m_films, SortField::Id, SortOrder::Ascending);

	for (int i = 0; i < m_films.size(); ++i) {
		m_indexById.insert(m_films.at(i).id, i);
	}

	m_graph.buildFromFilms(m_films);
}

const QVector<Film>& RecommendationService::films() const
{
	return m_films;
}

QStringList RecommendationService::genres() const
{
	return FilmEngine::uniqueGenres(m_films);
}

Film RecommendationService::filmById(int filmId) const
{
	const int index = FilmEngine::binarySearchById(m_films, filmId);
	if (index < 0) {
		return Film();
	}
	return m_films.at(index);
}

bool RecommendationService::hasFilm(int filmId) const
{
	return m_indexById.contains(filmId);
}

QVector<Film> RecommendationService::filmsByIds(const QVector<int>& ids) const
{
	QVector<Film> result;
	result.reserve(ids.size());
	for (int id : ids) {
		const int index = m_indexById.value(id, -1);
		if (index >= 0) {
			result.append(m_films.at(index));
		}
	}
	return result;
}

const FilmGraph::FilmGraph& RecommendationService::graph() const
{
	return m_graph;
}

QVector<FilmGraph::Recommendation>
RecommendationService::recommendationsFor(int filmId, int limit) const
{
	return m_graph.recommend(filmId, limit, 0.30);
}

QVector<Film> RecommendationService::searchAndSort(const FilterCriteria& criteria,
                                                   SortField field,
                                                   SortOrder order) const
{
	QVector<Film> result = FilmEngine::searchAndFilter(m_films, criteria);
	FilmEngine::mergeSort(result, field, order);
	return result;
}
