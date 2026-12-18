#ifndef WATCH_HISTORY_H
#define WATCH_HISTORY_H

#include <QVector>

// ============================================================================
// Stack (LIFO) untuk riwayat tontonan, diimplementasikan manual dengan
// linked list node (bukan container jadi).
//
// Elemen terakhir yang di-push adalah film yang paling baru ditonton dan
// berada di posisi paling atas stack (items().last()).
// ============================================================================
class WatchHistory
{
    public:
    WatchHistory();
    ~WatchHistory();

    // Node dimiliki penuh oleh stack ini, jadi copy dilarang
    // agar tidak terjadi double-free.
    WatchHistory(const WatchHistory&) = delete;
    WatchHistory& operator=(const WatchHistory&) = delete;

    void push(int filmId);
    bool pop(int& filmId);

    int size() const;
    bool isEmpty() const;
    bool contains(int filmId) const;

    // Urutan kronologis: indeks terakhir = paling baru ditonton.
    QVector<int> items() const;

    void clear();

    private:
    struct Node {
	int filmId;
	Node* next = nullptr;
    };

    // m_top menunjuk tontonan paling baru (puncak stack).
    Node* m_top = nullptr;
    int m_size = 0;
};

#endif // WATCH_HISTORY_H
