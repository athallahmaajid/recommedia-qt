#include "watch_history.h"

void WatchHistory::push(int filmId)
{
	m_data.append(filmId);
}

bool WatchHistory::pop(int& filmId)
{
	if (m_data.isEmpty()) {
		return false;
	}
	filmId = m_data.takeLast();
	return true;
}

int WatchHistory::size() const
{
	return m_data.size();
}

bool WatchHistory::isEmpty() const
{
	return m_data.isEmpty();
}

bool WatchHistory::contains(int filmId) const
{
	return m_data.contains(filmId);
}

QVector<int> WatchHistory::items() const
{
	return m_data;
}

void WatchHistory::clear()
{
	m_data.clear();
}
