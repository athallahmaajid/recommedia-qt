#include "watch_history.h"

WatchHistory::WatchHistory() = default;

WatchHistory::~WatchHistory()
{
	clear();
}

void WatchHistory::push(int filmId)
{
	// Node baru selalu menjadi puncak stack, menunjuk ke puncak lama.
	// O(1). Duplikat memang diperbolehkan, sama seperti versi lama.
	m_top = new Node{filmId, m_top};
	++m_size;
}

bool WatchHistory::pop(int& filmId)
{
	if (m_top == nullptr)
		return false;

	Node* oldTop = m_top;
	filmId = oldTop->filmId;
	m_top = oldTop->next;
	delete oldTop;
	--m_size;
	return true;
}

int WatchHistory::size() const
{
	return m_size;
}

bool WatchHistory::isEmpty() const
{
	return m_top == nullptr;
}

bool WatchHistory::contains(int filmId) const
{
	for (Node* node = m_top; node != nullptr; node = node->next) {
		if (node->filmId == filmId)
			return true;
	}
	return false;
}

QVector<int> WatchHistory::items() const
{
	// Traversal linked list berjalan dari puncak (paling baru) ke dasar
	// (paling lama), sedangkan items() harus kronologis dengan elemen
	// terakhir = paling baru. Karena itu hasil diisi dari indeks
	// terakhir ke indeks pertama. O(n).
	QVector<int> result;
	result.resize(m_size);
	int index = m_size - 1;
	for (Node* node = m_top; node != nullptr; node = node->next) {
		result[index] = node->filmId;
		--index;
	}
	return result;
}

void WatchHistory::clear()
{
	while (m_top != nullptr) {
		Node* oldTop = m_top;
		m_top = oldTop->next;
		delete oldTop;
	}
	m_size = 0;
}
