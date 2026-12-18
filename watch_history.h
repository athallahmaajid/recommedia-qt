#ifndef WATCH_HISTORY_H
#define WATCH_HISTORY_H

#include <QVector>

// ============================================================================
// Stack (LIFO) untuk riwayat tontonan.
//
// Elemen terakhir yang di-push adalah film yang paling baru ditonton dan
// berada di posisi paling atas stack (items().last()).
// ============================================================================
class WatchHistory
{
      public:
	void push(int filmId);
	bool pop(int& filmId);

	int size() const;
	bool isEmpty() const;
	bool contains(int filmId) const;

	// Urutan kronologis: indeks terakhir = paling baru ditonton.
	QVector<int> items() const;

	void clear();

      private:
	QVector<int> m_data;
};

#endif // WATCH_HISTORY_H
