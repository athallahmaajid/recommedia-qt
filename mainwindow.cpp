#include "mainwindow.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
	setupUi();
	m_masterFilms = FilmEngine::loadDummyFilms();
	populateGenreCombo();
	m_displayedFilms = m_masterFilms;
	renderTable(m_displayedFilms);
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUi()
{
	auto* central = new QWidget(this);
	auto* mainLayout = new QVBoxLayout(central);

	// Baris 1: Pencarian, Genre, Tahun Min, Rating Min
	auto* filterLayout = new QHBoxLayout();

	m_searchEdit = new QLineEdit(this);
	m_searchEdit->setPlaceholderText("Cari judul atau genre...");

	m_genreCombo = new QComboBox(this);

	m_minYearSpin = new QSpinBox(this);
	m_minYearSpin->setRange(1900, 2030);
	m_minYearSpin->setValue(1900);
	m_minYearSpin->setPrefix("Tahun >= ");

	m_minRatingSpin = new QDoubleSpinBox(this);
	m_minRatingSpin->setRange(0.0, 10.0);
	m_minRatingSpin->setSingleStep(0.1);
	m_minRatingSpin->setDecimals(1);
	m_minRatingSpin->setValue(0.0);
	m_minRatingSpin->setPrefix("Rating >= ");

	filterLayout->addWidget(m_searchEdit, 2);
	filterLayout->addWidget(m_genreCombo, 1);
	filterLayout->addWidget(m_minYearSpin, 1);
	filterLayout->addWidget(m_minRatingSpin, 1);

	// Baris 2: Sorting (Merge Sort) & Tombol Aksi
	auto* sortLayout = new QHBoxLayout();

	m_sortFieldCombo = new QComboBox(this);
	m_sortFieldCombo->addItem("Sort: Rating",
	                          static_cast<int>(SortField::Rating));
	m_sortFieldCombo->addItem("Sort: Tahun",
	                          static_cast<int>(SortField::Tahun));
	m_sortFieldCombo->addItem("Sort: Durasi",
	                          static_cast<int>(SortField::Durasi));
	m_sortFieldCombo->addItem("Sort: Judul",
	                          static_cast<int>(SortField::Judul));

	m_sortOrderCombo = new QComboBox(this);
	m_sortOrderCombo->addItem("Tertinggi / Z-A / Terlama (Desc)",
	                          static_cast<int>(SortOrder::Descending));
	m_sortOrderCombo->addItem("Terendah / A-Z / Terbaru (Asc)",
	                          static_cast<int>(SortOrder::Ascending));

	m_applyBtn = new QPushButton("Terapkan (Sort & Cari)", this);
	m_resetBtn = new QPushButton("Reset", this);

	sortLayout->addWidget(m_sortFieldCombo);
	sortLayout->addWidget(m_sortOrderCombo);
	sortLayout->addWidget(m_applyBtn);
	sortLayout->addWidget(m_resetBtn);

	m_statusLabel = new QLabel(this);

	// Tabel hasil film
	m_table = new QTableWidget(this);
	m_table->setColumnCount(6);
	m_table->setHorizontalHeaderLabels(
	    {"ID", "Judul", "Genre", "Tahun", "Durasi (mnt)", "Rating"});
	m_table->horizontalHeader()->setSectionResizeMode(1,
	                                                  QHeaderView::Stretch);
	m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
	m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
	m_table->setAlternatingRowColors(true);

	mainLayout->addLayout(filterLayout);
	mainLayout->addLayout(sortLayout);
	mainLayout->addWidget(m_statusLabel);
	mainLayout->addWidget(m_table);

	setCentralWidget(central);
	setWindowTitle("recommedia - Katalog & Rekomendasi Film");
	resize(860, 520);

	connect(m_applyBtn, &QPushButton::clicked, this,
	        &MainWindow::applySearchAndSort);
	connect(m_resetBtn, &QPushButton::clicked, this,
	        &MainWindow::resetFilters);
	connect(m_searchEdit, &QLineEdit::returnPressed, this,
	        &MainWindow::applySearchAndSort);
}

void MainWindow::populateGenreCombo()
{
	m_genreCombo->clear();
	m_genreCombo->addItem("Semua");
	const QStringList genres = FilmEngine::uniqueGenres(m_masterFilms);
	for (const QString& genre : genres) {
		m_genreCombo->addItem(genre);
	}
}

void MainWindow::applySearchAndSort()
{
	m_displayedFilms = FilmEngine::searchAndFilter(
	    m_masterFilms, m_searchEdit->text(), m_genreCombo->currentText(),
	    m_minYearSpin->value(), m_minRatingSpin->value());

	const auto field =
	    static_cast<SortField>(m_sortFieldCombo->currentData().toInt());
	const auto order =
	    static_cast<SortOrder>(m_sortOrderCombo->currentData().toInt());

	FilmEngine::mergeSort(m_displayedFilms, field, order);
	renderTable(m_displayedFilms);
}

void MainWindow::resetFilters()
{
	m_searchEdit->clear();
	m_genreCombo->setCurrentIndex(0);
	m_minYearSpin->setValue(1900);
	m_minRatingSpin->setValue(0.0);
	m_sortFieldCombo->setCurrentIndex(0);
	m_sortOrderCombo->setCurrentIndex(0);

	m_displayedFilms = m_masterFilms;
	renderTable(m_displayedFilms);
}

void MainWindow::renderTable(const QVector<Film>& films)
{
	m_table->setRowCount(films.size());

	for (int row = 0; row < films.size(); ++row) {
		const Film& f = films[row];

		auto* idItem = new QTableWidgetItem(QString::number(f.id));
		auto* titleItem = new QTableWidgetItem(f.judul);
		auto* genreItem = new QTableWidgetItem(f.genre);
		auto* yearItem = new QTableWidgetItem(QString::number(f.tahun));
		auto* durationItem =
		    new QTableWidgetItem(QString::number(f.durasiMenit));
		auto* ratingItem =
		    new QTableWidgetItem(QString::number(f.rating, 'f', 1));

		idItem->setTextAlignment(Qt::AlignCenter);
		yearItem->setTextAlignment(Qt::AlignCenter);
		durationItem->setTextAlignment(Qt::AlignRight |
		                               Qt::AlignVCenter);
		ratingItem->setTextAlignment(Qt::AlignCenter);

		m_table->setItem(row, 0, idItem);
		m_table->setItem(row, 1, titleItem);
		m_table->setItem(row, 2, genreItem);
		m_table->setItem(row, 3, yearItem);
		m_table->setItem(row, 4, durationItem);
		m_table->setItem(row, 5, ratingItem);
	}

	m_statusLabel->setText(
	    QString("Menampilkan %1 dari %2 film (Sorting: Merge Sort)")
	        .arg(films.size())
	        .arg(m_masterFilms.size()));
}
