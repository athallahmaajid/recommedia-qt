#ifndef WATCH_QUEUE_H
#define WATCH_QUEUE_H

#include <QVector>

// ============================================================================
// Queue (FIFO) untuk antrean tonton, diimplementasikan manual dengan
// linked list node (bukan container jadi).
//
// Film yang pertama kali di-enqueue adalah film yang pertama kali
// di-dequeue untuk ditonton (items().first()).
// ============================================================================
class WatchQueue
{
    public:
    WatchQueue();
    ~WatchQueue();

    // Node dimiliki penuh oleh queue ini, jadi copy dilarang
    // agar tidak terjadi double-free.
    WatchQueue(const WatchQueue&) = delete;
    WatchQueue& operator=(const WatchQueue&) = delete;

    void enqueue(int filmId);
    bool dequeue(int& filmId);

    int size() const;
    bool isEmpty() const;
    bool contains(int filmId) const;

    // Menghapus film tertentu dari antrean (mis. setelah ditandai ditonton).
    bool remove(int filmId);

    // Urutan antrean: indeks pertama = berikutnya ditonton.
    QVector<int> items() const;

    void clear();

    private:
    struct Node {
	int filmId;
	Node* next = nullptr;
    };

    // m_front = berikutnya ditonton, m_rear = terakhir masuk antrean.
    // Pointer m_rear membuat enqueue tetap O(1).
    Node* m_front = nullptr;
    Node* m_rear = nullptr;
    int m_size = 0;
};

#endif // WATCH_QUEUE_H
