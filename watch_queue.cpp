#include "watch_queue.h"

void WatchQueue::enqueue(int filmId)
{
	m_data.append(filmId);
}

bool WatchQueue::dequeue(int& filmId)
{
	if (m_data.isEmpty()) {
		return false;
	}
	filmId = m_data.takeFirst();
	return true;
}

int WatchQueue::size() const
{
	return m_data.size();
}

bool WatchQueue::isEmpty() const
{
	return m_data.isEmpty();
}

bool WatchQueue::contains(int filmId) const
{
	return m_data.contains(filmId);
}

bool WatchQueue::remove(int filmId)
{
	const int index = m_data.indexOf(filmId);
	if (index < 0) {
		return false;
	}
	m_data.removeAt(index);
	return true;
}

QVector<int> WatchQueue::items() const
{
	return m_data;
}

void WatchQueue::clear()
{
	m_data.clear();
}
