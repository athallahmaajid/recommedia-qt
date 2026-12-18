#include "film_graph.h"

#include <QSet>

#include <queue>
#include <utility>

namespace
{

// Bobot dasar pembentuk relasi otomatis.
const double kSameGenreWeight = 0.55;
const double kThemeWeight = 0.09;
const double kThemeWeightCap = 0.27;
const double kYearWeight = 0.08;
const double kDurationWeight = 0.05;
const double kRatingWeight = 0.05;

// Toleransi "masih mirip" untuk tahun, durasi, dan rating.
const int kYearTolerance = 2;
const int kDurationTolerance = 10;
const double kRatingTolerance = 0.4;

// Relasi kurasi manual: menjembatani film beda genre yang secara tema atau
// gaya bercerita memang berdekatan (mis. satir kelas sosial, obsesi seni).
struct CuratedLink {
	const char* firstTitle;
	const char* secondTitle;
	double weight;
	const char* reason;
};

const CuratedLink kCuratedLinks[] = {
    {"Parasite", "Get Out", 0.62,
     "satir kelas sosial dalam thriller psikologis"},
    {"Parasite", "Knives Out", 0.58, "satir sosial dalam cerita misteri"},
    {"Get Out", "Shutter Island", 0.55, "horor psikologis dengan realitas kabur"},
    {"Inception", "Shutter Island", 0.60, "batas realitas dan mimpi yang kabur"},
    {"The Dark Knight", "Se7en", 0.57, "kriminalitas gelap dan dilema moral"},
    {"Your Name", "Before Sunrise", 0.50, "cinta dan persimpangan takdir"},
    {"La La Land", "Whiplash", 0.65, "ambisi seni dan harga yang dibayar"},
    {"The Shawshank Redemption", "Laskar Pelangi", 0.55,
     "harapan dan persahabatan di tengah keterbatasan"},
    {"Mad Max: Fury Road", "Dune: Part Two", 0.60,
     "distopia gurun dan perebutan kekuasaan"},
    {"Agak Laen", "Knives Out", 0.52, "komedi kelompok dalam bungkus misteri"},
    {"AADC", "Your Name", 0.50, "cinta remaja dan pencarian jati diri"},
    {"Ford v Ferrari", "Mad Max: Fury Road", 0.50,
     "aksi kendaraan dan semangat kompetisi"},
};

int idByTitle(const QVector<Film>& films, const QString& title)
{
	for (const Film& film : films) {
		if (film.judul.compare(title, Qt::CaseInsensitive) == 0) {
			return film.id;
		}
	}
	return 0;
}

// Insertion sort manual: tetangga terbesar lebih dulu, id sebagai tie-breaker.
void sortNeighborsByWeight(QVector<FilmGraph::Neighbor>& list)
{
	for (int i = 1; i < list.size(); ++i) {
		const FilmGraph::Neighbor key = list.at(i);
		int j = i - 1;
		while (j >= 0 && (list.at(j).weight < key.weight ||
		                  (list.at(j).weight == key.weight &&
		                   list.at(j).filmId > key.filmId))) {
			list[j + 1] = list.at(j);
			--j;
		}
		list[j + 1] = key;
	}
}

// Insertion sort manual untuk hasil rekomendasi (skor menurun).
void sortRecommendationsByScore(QVector<FilmGraph::Recommendation>& list)
{
	for (int i = 1; i < list.size(); ++i) {
		const FilmGraph::Recommendation key = list.at(i);
		int j = i - 1;
		while (j >= 0 && (list.at(j).score < key.score ||
		                  (list.at(j).score == key.score &&
		                   list.at(j).filmId > key.filmId))) {
			list[j + 1] = list.at(j);
			--j;
		}
		list[j + 1] = key;
	}
}

} // namespace

namespace FilmGraph
{

void FilmGraph::buildFromFilms(const QVector<Film>& films)
{
	m_adjacency.clear();

	for (const Film& film : films) {
		addFilm(film.id);
	}

	// 1) Relasi otomatis dari kemiripan atribut.
	for (int i = 0; i < films.size(); ++i) {
		for (int j = i + 1; j < films.size(); ++j) {
			const Film& a = films.at(i);
			const Film& b = films.at(j);

			const bool sameGenre =
			    !a.genre.isEmpty() &&
			    FilmEngine::normalizedKey(a.genre) ==
			        FilmEngine::normalizedKey(b.genre);

			QStringList sharedThemes;
			for (const QString& theme : a.tema) {
				for (const QString& other : b.tema) {
					if (FilmEngine::normalizedKey(theme) ==
					        FilmEngine::normalizedKey(other) &&
					    !sharedThemes.contains(theme, Qt::CaseInsensitive)) {
						sharedThemes.append(theme);
					}
				}
			}

			// Edge dibuat bila genre sama, atau minimal dua tema sama
			// (tema tunggal terlalu longgar sehingga graf jadi terlalu padat).
			if (!sameGenre && sharedThemes.size() < 2) {
				continue;
			}

			double score = 0.0;
			QStringList reasons;

			if (sameGenre) {
				score += kSameGenreWeight;
				reasons << QString("genre %1").arg(a.genre);
			}
			if (!sharedThemes.isEmpty()) {
				score += qMin(kThemeWeightCap,
				              kThemeWeight * sharedThemes.size());
				reasons << QString("tema %1").arg(sharedThemes.join(", "));
			}
			if (qAbs(a.tahun - b.tahun) <= kYearTolerance) {
				score += kYearWeight;
				reasons << QString("rilis berdekatan (%1 & %2)")
				               .arg(a.tahun)
				               .arg(b.tahun);
			}
			if (qAbs(a.durasiMenit - b.durasiMenit) <= kDurationTolerance) {
				score += kDurationWeight;
				reasons << "durasi mirip";
			}
			if (qAbs(a.rating - b.rating) <= kRatingTolerance) {
				score += kRatingWeight;
				reasons << "rating selevel";
			}

			addRelation(a.id, b.id, qMin(0.99, score), reasons.join(" · "));
		}
	}

	// 2) Relasi kurasi manual (lintas genre).
	for (const CuratedLink& link : kCuratedLinks) {
		const int firstId =
		    idByTitle(films, QString::fromUtf8(link.firstTitle));
		const int secondId =
		    idByTitle(films, QString::fromUtf8(link.secondTitle));
		if (firstId > 0 && secondId > 0) {
			addRelation(firstId, secondId, link.weight,
			            QString::fromUtf8(link.reason));
		}
	}
}

void FilmGraph::addFilm(int filmId)
{
	if (!m_adjacency.contains(filmId)) {
		m_adjacency.insert(filmId, QVector<Neighbor>());
	}
}

void FilmGraph::addRelation(int filmIdA, int filmIdB, double weight,
                            const QString& reason)
{
	if (filmIdA == filmIdB || filmIdA <= 0 || filmIdB <= 0 || weight <= 0.0) {
		return;
	}

	addFilm(filmIdA);
	addFilm(filmIdB);

	const double clampedWeight = qMin(1.0, weight);

	// Simpan dua arah karena relasi kemiripan bersifat simetris.
	auto upsert = [clampedWeight](QVector<Neighbor>& list, int targetId,
	                              const QString& label) {
		for (Neighbor& neighbor : list) {
			if (neighbor.filmId == targetId) {
				if (clampedWeight > neighbor.weight) {
					neighbor.weight = clampedWeight;
				}
				if (!label.isEmpty() &&
				    !neighbor.reason.contains(label)) {
					neighbor.reason =
					    neighbor.reason.isEmpty()
					        ? label
					        : neighbor.reason + " · " + label;
				}
				return;
			}
		}
		list.append({targetId, clampedWeight, label});
	};

	upsert(m_adjacency[filmIdA], filmIdB, reason);
	upsert(m_adjacency[filmIdB], filmIdA, reason);
}

bool FilmGraph::containsFilm(int filmId) const
{
	return m_adjacency.contains(filmId);
}

int FilmGraph::vertexCount() const
{
	return m_adjacency.size();
}

int FilmGraph::edgeCount() const
{
	int degreeSum = 0;
	for (auto it = m_adjacency.constBegin(); it != m_adjacency.constEnd();
	     ++it) {
		degreeSum += it.value().size();
	}
	return degreeSum / 2;
}

double FilmGraph::similarityScore(int filmIdA, int filmIdB) const
{
	for (const Neighbor& neighbor : m_adjacency.value(filmIdA)) {
		if (neighbor.filmId == filmIdB) {
			return neighbor.weight;
		}
	}
	return 0.0;
}

QVector<Neighbor> FilmGraph::neighbors(int filmId) const
{
	QVector<Neighbor> list = m_adjacency.value(filmId);
	sortNeighborsByWeight(list);
	return list;
}

QString FilmGraph::relationLabel(int filmIdA, int filmIdB) const
{
	for (const Neighbor& neighbor : m_adjacency.value(filmIdA)) {
		if (neighbor.filmId == filmIdB) {
			return neighbor.reason;
		}
	}
	return QString();
}

QVector<Recommendation> FilmGraph::recommend(int filmId, int limit,
                                             double minScore) const
{
	QVector<Recommendation> results;

	if (!m_adjacency.contains(filmId) || limit <= 0) {
		return results;
	}

	// Penyusutan skor per hop tambahan: rekomendasi langsung diunggulkan.
	const double kDamping = 0.72;
	const int kMaxHop = 3;

	QHash<int, double> bestScore;
	QHash<int, int> hopCount;
	QHash<int, int> viaOf;
	QHash<int, QString> reasonOf;

	// Antrean prioritas (max-heap) -> varian Dijkstra untuk skor perkalian.
	std::priority_queue<std::pair<double, int>> frontier;

	bestScore.insert(filmId, 1.0);
	hopCount.insert(filmId, 0);
	frontier.push(std::make_pair(1.0, filmId));

	while (!frontier.empty()) {
		const std::pair<double, int> current = frontier.top();
		frontier.pop();

		const double score = current.first;
		const int node = current.second;

		// Entri usang (sudah ditemukan jalur dengan skor lebih baik).
		if (score + 1e-9 < bestScore.value(node)) {
			continue;
		}

		const int hop = hopCount.value(node);
		if (node != filmId && hop > 0 && score >= minScore) {
			results.append({node, score, hop, viaOf.value(node),
			                reasonOf.value(node)});
		}

		if (hop >= kMaxHop) {
			continue;
		}

		const double damping = (hop == 0) ? 1.0 : kDamping;

		for (const Neighbor& neighbor : m_adjacency.value(node)) {
			if (neighbor.filmId == filmId) {
				continue;
			}

			const double nextScore = score * neighbor.weight * damping;
			if (nextScore < minScore) {
				continue;
			}
			if (nextScore > bestScore.value(neighbor.filmId, 0.0) + 1e-9) {
				bestScore.insert(neighbor.filmId, nextScore);
				hopCount.insert(neighbor.filmId, hop + 1);
				viaOf.insert(neighbor.filmId, node);
				reasonOf.insert(neighbor.filmId, neighbor.reason);
				frontier.push(
				    std::make_pair(nextScore, neighbor.filmId));
			}
		}
	}

	sortRecommendationsByScore(results);

	if (results.size() > limit) {
		results.resize(limit);
	}
	return results;
}

QVector<int> FilmGraph::breadthFirstOrder(int startFilmId) const
{
	QVector<int> order;
	if (!m_adjacency.contains(startFilmId)) {
		return order;
	}

	QSet<int> visited;
	visited.insert(startFilmId);

	// Queue manual berbasis array (head pointer) untuk BFS.
	QVector<int> queue;
	queue.append(startFilmId);

	for (int head = 0; head < queue.size(); ++head) {
		const int node = queue.at(head);
		order.append(node);

		for (const Neighbor& neighbor : m_adjacency.value(node)) {
			if (!visited.contains(neighbor.filmId)) {
				visited.insert(neighbor.filmId);
				queue.append(neighbor.filmId);
			}
		}
	}

	return order;
}

bool FilmGraph::shortestPath(int fromId, int toId, QVector<int>& path) const
{
	path.clear();

	if (!m_adjacency.contains(fromId) || !m_adjacency.contains(toId)) {
		return false;
	}
	if (fromId == toId) {
		path.append(fromId);
		return true;
	}

	QHash<int, int> parent;
	parent.insert(fromId, 0);

	QVector<int> queue;
	queue.append(fromId);

	for (int head = 0; head < queue.size(); ++head) {
		const int node = queue.at(head);

		for (const Neighbor& neighbor : m_adjacency.value(node)) {
			if (parent.contains(neighbor.filmId)) {
				continue;
			}

			parent.insert(neighbor.filmId, node);

			if (neighbor.filmId == toId) {
				int cursor = toId;
				while (cursor != 0) {
					path.prepend(cursor);
					if (cursor == fromId) {
						break;
					}
					cursor = parent.value(cursor);
				}
				return true;
			}

			queue.append(neighbor.filmId);
		}
	}

	return false;
}

} // namespace FilmGraph
