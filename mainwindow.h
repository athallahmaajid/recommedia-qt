#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "film_engine.h"

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QVector>

class MainWindow : public QMainWindow
{
	Q_OBJECT

      public:
	explicit MainWindow(QWidget* parent = nullptr);
	~MainWindow() override;

      private slots:
	void applySearchAndSort();
	void resetFilters();

      private:
	void setupUi();
	void populateGenreCombo();
	void renderTable(const QVector<Film>& films);

	QVector<Film> m_masterFilms;
	QVector<Film> m_displayedFilms;

	QLineEdit* m_searchEdit = nullptr;
	QComboBox* m_genreCombo = nullptr;
	QSpinBox* m_minYearSpin = nullptr;
	QDoubleSpinBox* m_minRatingSpin = nullptr;
	QComboBox* m_sortFieldCombo = nullptr;
	QComboBox* m_sortOrderCombo = nullptr;
	QPushButton* m_applyBtn = nullptr;
	QPushButton* m_resetBtn = nullptr;
	QLabel* m_statusLabel = nullptr;
	QTableWidget* m_table = nullptr;
};

#endif // MAINWINDOW_H
