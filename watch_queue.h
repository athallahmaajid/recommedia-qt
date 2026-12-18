#ifndef WATCH_QUEUE_H
#define WATCH_QUEUE_H

#include <QVector>

// ============================================================================
// Queue (FIFO) untuk antrean tonton.
//
// Elemen paling depan (front) adalah film yang akan ditonton berikutnya.
// Enqueue di belakang, dequeue dari depan.
// ============================================================================
class WatchQueue
{
      public:
	void enqueue(int filmId);
	bool dequeue(int& filmId);

	int size() const;
	bool isEmpty() const;
	bool contains(int filmId) const;

	// Menghapus satu film dari tengah antrean (mis. setelah ditonton).
	bool remove(int filmId);

	// Urutan antrean: depan -> belakang.
	QVector<int> items() const;

	void clear();

      private:
	QVector<int> m_data;
};

#endif // WATCH_QUEUE_H
