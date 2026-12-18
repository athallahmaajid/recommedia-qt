#ifndef FILM_GRAPH_H
#define FILM_GRAPH_H

#include "film_engine.h"

#include <QHash>
#include <QString>
#include <QVector>

// ============================================================================
// Graph kemiripan film (weighted undirected graph)
//
// - Node  : id film (int)
// - Edge  : relasi kemiripan dengan bobot 0.0 - 1.0
// - Simpul disimpan sebagai adjacency list (QHash<int, QVector<Neighbor>>)
//
// Bobot awal dihitung dari kemiripan atribut film (genre, tema, tahun, durasi,
// rating) dan ditambah beberapa relasi kurasi manual untuk menjembatani film
// lintas genre. Traversal memakai BFS (jalur terpendek) dan pencarian
// berbobot ala Dijkstra (rekomendasi bertingkat / multi-hop).
// ============================================================================
namespace FilmGraph
{

// Satu relasi langsung dari sebuah film ke film lain.
struct Neighbor {
	int filmId = 0;
	double weight = 0.0;
	QString reason;
};

// Hasil traversal: film yang direkomendasikan beserta skor kemiripan.
struct Recommendation {
	int filmId = 0;
	double score = 0.0; // 0.0 - 1.0, semakin besar semakin mirip
	int hop = 1;        // 1 = tetangga langsung, 2+ = hasil traversal
	int viaId = 0;      // film perantara yang dilalui (0 bila hop == 1)
	QString reason;     // alasan relasi dari sisi `viaId`/film asal
};

class FilmGraph
{
      public:
	// Membangun seluruh node + edge otomatis dari dataset film.
	void buildFromFilms(const QVector<Film>& films);

	void addFilm(int filmId);

	// Menambahkan relasi dua arah. Bila relasi sudah ada, bobot terbesar
	// yang dipakai dan alasannya digabung.
	void addRelation(int filmIdA, int filmIdB, double weight,
	                 const QString& reason);

	bool containsFilm(int filmId) const;
	int vertexCount() const;
	int edgeCount() const;

	// Bobot relasi langsung antar dua film (0.0 bila tidak terhubung).
	double similarityScore(int filmIdA, int filmIdB) const;

	// Tetangga langsung, terurut dari bobot terbesar.
	QVector<Neighbor> neighbors(int filmId) const;

	// Label alasan relasi langsung antar dua film.
	QString relationLabel(int filmIdA, int filmIdB) const;

	// Rekomendasi bertingkat: gabungan tetangga langsung (hop 1) dan film
	// yang baru terjangkau lewat perantara (hop 2..3). Skor menyusut setiap
	// hop sehingga rekomendasi langsung selalu diunggulkan.
	QVector<Recommendation> recommend(int filmId, int limit = 6,
	                                  double minScore = 0.30) const;

	// Urutan kunjungan BFS dari satu film (untuk demo traversal Graph).
	QVector<int> breadthFirstOrder(int startFilmId) const;

	// Jalur terpendek (BFS) antara dua film; false bila tidak terhubung.
	bool shortestPath(int fromId, int toId, QVector<int>& path) const;

      private:
	QHash<int, QVector<Neighbor>> m_adjacency;
};

} // namespace FilmGraph

#endif // FILM_GRAPH_H
