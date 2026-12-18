#include "watch_queue.h"

WatchQueue::WatchQueue() = default;

WatchQueue::~WatchQueue()
{
	clear();
}

void WatchQueue::enqueue(int filmId)
{
	// Duplikat ditolak, sama seperti versi lama. Ceknya O(n),
	// penyambungan node barunya sendiri O(1) lewat m_rear.
	if (contains(filmId))
		return;

	auto* node = new Node{filmId, nullptr};
	if (m_rear == nullptr) {
		// Antrean kosong: node baru sekaligus front dan rear.
		m_front = node;
		m_rear = node;
	} else {
		m_rear->next = node;
		m_rear = node;
	}
	++m_size;
}

bool WatchQueue::dequeue(int& filmId)
{
	if (m_front == nullptr)
		return false;

	Node* oldFront = m_front;
	filmId = oldFront->filmId;
	m_front = oldFront->next;
	if (m_front == nullptr) {
		// Antrean menjadi kosong, rear harus ikut dikosongkan.
		m_rear = nullptr;
	}
	delete oldFront;
	--m_size;
	return true;
}

int WatchQueue::size() const
{
	return m_size;
}

bool WatchQueue::isEmpty() const
{
	return m_front == nullptr;
}

bool WatchQueue::contains(int filmId) const
{
	for (Node* node = m_front; node != nullptr; node = node->next) {
		if (node->filmId == filmId)
			return true;
	}
	return false;
}

bool WatchQueue::remove(int filmId)
{
	Node* previous = nullptr;
	for (Node* node = m_front; node != nullptr; node = node->next) {
		if (node->filmId == filmId) {
			if (previous == nullptr) {
				m_front = node->next;
			} else {
				previous->next = node->next;
			}
			if (node == m_rear) {
				// Yang dihapus ekor antrean, rear mundur ke
				// node sebelumnya (nullptr bila antrean kosong).
				m_rear = previous;
			}
			delete node;
			--m_size;
			return true;
		}
		previous = node;
	}
	return false;
}

QVector<int> WatchQueue::items() const
{
	// Traversal dari front ke rear sudah sesuai urutan antrean:
	// elemen pertama = berikutnya ditonton. O(n).
	QVector<int> result;
	result.reserve(m_size);
	for (Node* node = m_front; node != nullptr; node = node->next) {
		result.push_back(node->filmId);
	}
	return result;
}

void WatchQueue::clear()
{
	while (m_front != nullptr) {
		Node* oldFront = m_front;
		m_front = oldFront->next;
		delete oldFront;
	}
	m_rear = nullptr;
	m_size = 0;
}
