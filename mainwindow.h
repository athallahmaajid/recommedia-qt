#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "film_engine.h"
#include "recommendation_service.h"
#include "watch_history.h"
#include "watch_queue.h"

#include <QMainWindow>
#include <QVector>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QPushButton;
class QSpinBox;
class QTableWidget;

// ============================================================================
// MainWindow hanya mengurus tampilan dan event Qt.
// Semua logika data (filter, Merge Sort, Graph, Stack, Queue) berada di
// modul terpisah dan diakses lewat RecommendationService.
//
// Alur utama aplikasi:
//   muat data -> filter & cari -> urutkan (Merge Sort) -> pilih film ->
//   lihat detail + rekomendasi (traversal Graph)
// ============================================================================
class MainWindow : public QMainWindow
{
	Q_OBJECT

      public:
	explicit MainWindow(QWidget* parent = nullptr);
	~MainWindow() override;

      private slots:
	void applySearchAndSort();
	void resetFilters();

	void handleTableSelectionChanged();
	void handleTableDoubleClicked(int row, int column);
	void handleSideItemClicked(QListWidgetItem* item);

	void addSelectedToQueue();
	void markSelectedAsWatched();
	void popHistory();
	void clearHistory();
	void dequeueNext();
	void clearQueue();

      private:
	void setupUi();
	QWidget* createFilterPanel();
	QWidget* createDetailPanel();
	QWidget* createHistoryPanel();
	QWidget* createQueuePanel();

	void populateGenreCombo();
	void renderTable(const QVector<Film>& films);
	void showFilmDetails(int filmId);
	void refreshRecommendations(int filmId);
	void refreshHistoryPanel();
	void refreshQueuePanel();
	void updateDetailActions();
	void selectFilmInTable(int filmId);

	int selectedFilmId() const;
	QString filmLabel(int filmId) const;
	void updateStatus(const QString& message = QString());

	// Logika struktur data (tanpa ketergantungan widget).
	RecommendationService m_service;
	WatchHistory m_history;
	WatchQueue m_queue;

	// State tampilan.
	QVector<Film> m_displayedFilms;
	int m_selectedFilmId = 0;

	// Kontrol filter & sorting.
	QLineEdit* m_searchEdit = nullptr;
	QComboBox* m_genreCombo = nullptr;
	QSpinBox* m_minYearSpin = nullptr;
	QDoubleSpinBox* m_minRatingSpin = nullptr;
	QCheckBox* m_durationLimitCheck = nullptr;
	QSpinBox* m_maxDurationSpin = nullptr;
	QComboBox* m_sortCombo = nullptr;
	QPushButton* m_applyBtn = nullptr;
	QPushButton* m_resetBtn = nullptr;

	// Katalog.
	QTableWidget* m_table = nullptr;

	// Panel detail & rekomendasi.
	QLabel* m_detailTitle = nullptr;
	QLabel* m_detailMeta = nullptr;
	QLabel* m_detailSynopsis = nullptr;
	QLabel* m_detailTheme = nullptr;
	QLabel* m_detailGraph = nullptr;
	QListWidget* m_recommendationList = nullptr;
	QPushButton* m_queueBtn = nullptr;
	QPushButton* m_watchedBtn = nullptr;

	// Panel pendamping Stack & Queue.
	QListWidget* m_historyList = nullptr;
	QLabel* m_historyInfo = nullptr;
	QListWidget* m_queueList = nullptr;
	QLabel* m_queueInfo = nullptr;
};

#endif // MAINWINDOW_H
