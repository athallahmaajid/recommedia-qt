#include "mainwindow.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFont>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QSplitter>
#include <QStatusBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

namespace
{

// Kode pilihan pada combo "Urutkan": field * 10 + order.
int sortCode(SortField field, SortOrder order)
{
	return static_cast<int>(field) * 10 + static_cast<int>(order);
}

} // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
	setupUi();
	populateGenreCombo();
	applySearchAndSort();
	refreshHistoryPanel();
	refreshQueuePanel();

	// Pilih baris pertama supaya panel detail tidak kosong saat aplikasi dibuka.
	if (m_table->rowCount() > 0) {
		m_table->setCurrentCell(0, 1);
	}
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUi()
{
	auto* central = new QWidget(this);
	auto* rootLayout = new QVBoxLayout(central);
	rootLayout->setContentsMargins(12, 12, 12, 8);
	rootLayout->setSpacing(10);

	// --- Judul aplikasi -----------------------------------------------------
	auto* titleLabel = new QLabel("recommedia", central);
	QFont titleFont = titleLabel->font();
	titleFont.setPointSize(titleFont.pointSize() + 8);
	titleFont.setBold(true);
	titleLabel->setFont(titleFont);

	auto* subtitleLabel = new QLabel(
	    "Katalog film · pencarian & filter · Merge Sort · rekomendasi "
	    "berbasis Graph",
	    central);
	subtitleLabel->setStyleSheet("color: #5a6472;");

	rootLayout->addWidget(titleLabel);
	rootLayout->addWidget(subtitleLabel);

	// --- Filter + sorting + tombol proses -----------------------------------
	rootLayout->addWidget(createFilterPanel());

	// --- Tabel katalog (kiri) dan panel pendamping (kanan) ------------------
	auto* sideTabs = new QTabWidget(central);
	// "&&" agar '&' ditampilkan apa adanya (bukan sebagai mnemonic Qt).
	sideTabs->addTab(createDetailPanel(), "Detail && Rekomendasi");
	sideTabs->addTab(createHistoryPanel(), "Riwayat (Stack)");
	sideTabs->addTab(createQueuePanel(), "Antrean (Queue)");

	m_table = new QTableWidget(central);
	m_table->setColumnCount(6);
	m_table->setHorizontalHeaderLabels(
	    {"ID", "Judul", "Genre", "Tahun", "Durasi (mnt)", "Rating"});
	m_table->horizontalHeader()->setSectionResizeMode(1,
	                                                  QHeaderView::Stretch);
	m_table->setColumnWidth(0, 46);
	m_table->setColumnWidth(2, 96);
	m_table->setColumnWidth(3, 64);
	m_table->setColumnWidth(4, 92);
	m_table->setColumnWidth(5, 64);
	m_table->verticalHeader()->setVisible(false);
	m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
	m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
	m_table->setSelectionMode(QAbstractItemView::SingleSelection);
	m_table->setAlternatingRowColors(true);
	m_table->setToolTip(
	    "Klik satu film untuk melihat detail dan rekomendasi.\n"
	    "Klik dua kali untuk menambahkan film ke antrean tonton.");

	auto* splitter = new QSplitter(Qt::Horizontal, central);
	splitter->addWidget(m_table);
	splitter->addWidget(sideTabs);
	splitter->setStretchFactor(0, 3);
	splitter->setStretchFactor(1, 2);
	splitter->setSizes({600, 400});
	splitter->setChildrenCollapsible(false);

	rootLayout->addWidget(splitter, 1);

	setCentralWidget(central);
	setWindowTitle("recommedia — Katalog & Rekomendasi Film");
	resize(1140, 720);
	setMinimumSize(980, 620);

	// --- Event Qt -> logika -------------------------------------------------
	connect(m_applyBtn, &QPushButton::clicked, this,
	        &MainWindow::applySearchAndSort);
	connect(m_resetBtn, &QPushButton::clicked, this,
	        &MainWindow::resetFilters);

	// Pencarian langsung saat mengetik (tombol Terapkan tetap tersedia).
	connect(m_searchEdit, &QLineEdit::textChanged, this,
	        &MainWindow::applySearchAndSort);
	connect(m_searchEdit, &QLineEdit::returnPressed, this,
	        &MainWindow::applySearchAndSort);
	connect(m_minYearSpin, QOverload<int>::of(&QSpinBox::valueChanged), this,
	        &MainWindow::applySearchAndSort);
	connect(m_minRatingSpin,
	        QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
	        &MainWindow::applySearchAndSort);
	connect(m_durationLimitCheck, &QCheckBox::toggled, this,
	        &MainWindow::applySearchAndSort);
	connect(m_maxDurationSpin, QOverload<int>::of(&QSpinBox::valueChanged),
	        this, &MainWindow::applySearchAndSort);

	connect(m_table, &QTableWidget::itemSelectionChanged, this,
	        &MainWindow::handleTableSelectionChanged);
	connect(m_table, &QTableWidget::cellDoubleClicked, this,
	        &MainWindow::handleTableDoubleClicked);

	connect(m_queueBtn, &QPushButton::clicked, this,
	        &MainWindow::addSelectedToQueue);
	connect(m_watchedBtn, &QPushButton::clicked, this,
	        &MainWindow::markSelectedAsWatched);

	// Klik item pada daftar rekomendasi / riwayat / antrean membuka detail.
	connect(m_recommendationList, &QListWidget::itemClicked, this,
	        &MainWindow::handleSideItemClicked);

	statusBar()->showMessage("Siap.");
}

QWidget* MainWindow::createFilterPanel()
{
	auto* group = new QGroupBox("Pencarian, Filter, dan Urutan", this);
	auto* groupLayout = new QVBoxLayout(group);
	groupLayout->setSpacing(6);

	// Baris 1: pencarian + filter.
	auto* filterRow = new QHBoxLayout();
	filterRow->setSpacing(8);

	m_searchEdit = new QLineEdit(group);
	m_searchEdit->setPlaceholderText(
	    "Cari judul, genre, tema, atau sinopsis...");
	m_searchEdit->setClearButtonEnabled(true);

	m_genreCombo = new QComboBox(group);

	m_minYearSpin = new QSpinBox(group);
	m_minYearSpin->setRange(1900, 2030);
	m_minYearSpin->setValue(1900);
	m_minYearSpin->setPrefix("≥ ");

	m_minRatingSpin = new QDoubleSpinBox(group);
	m_minRatingSpin->setRange(0.0, 10.0);
	m_minRatingSpin->setSingleStep(0.1);
	m_minRatingSpin->setDecimals(1);
	m_minRatingSpin->setValue(0.0);
	m_minRatingSpin->setPrefix("≥ ");

	filterRow->addWidget(new QLabel("Cari", group));
	filterRow->addWidget(m_searchEdit, 2);
	filterRow->addWidget(new QLabel("Genre", group));
	filterRow->addWidget(m_genreCombo, 1);
	filterRow->addWidget(new QLabel("Tahun", group));
	filterRow->addWidget(m_minYearSpin);
	filterRow->addWidget(new QLabel("Rating", group));
	filterRow->addWidget(m_minRatingSpin);

	// Baris 2: kriteria urutan + tombol proses.
	auto* sortRow = new QHBoxLayout();
	sortRow->setSpacing(8);

	m_sortCombo = new QComboBox(group);
	auto addSortOption = [this](const QString& label, SortField field,
	                            SortOrder order) {
		m_sortCombo->addItem(label, sortCode(field, order));
	};
	addSortOption("Rating tertinggi", SortField::Rating,
	              SortOrder::Descending);
	addSortOption("Rating terendah", SortField::Rating, SortOrder::Ascending);
	addSortOption("Tahun terbaru", SortField::Tahun, SortOrder::Descending);
	addSortOption("Tahun terlama", SortField::Tahun, SortOrder::Ascending);
	addSortOption("Durasi terpendek", SortField::Durasi,
	              SortOrder::Ascending);
	addSortOption("Durasi terpanjang", SortField::Durasi,
	              SortOrder::Descending);
	addSortOption("Judul A-Z", SortField::Judul, SortOrder::Ascending);
	addSortOption("Judul Z-A", SortField::Judul, SortOrder::Descending);

	m_durationLimitCheck = new QCheckBox("Maks durasi", group);
	m_maxDurationSpin = new QSpinBox(group);
	m_maxDurationSpin->setRange(60, 240);
	m_maxDurationSpin->setSingleStep(5);
	m_maxDurationSpin->setValue(180);
	m_maxDurationSpin->setSuffix(" mnt");
	m_maxDurationSpin->setEnabled(false);

	m_applyBtn = new QPushButton("Terapkan (Sort + Cari)", group);
	m_applyBtn->setDefault(true);
	m_resetBtn = new QPushButton("Reset", group);

	sortRow->addWidget(new QLabel("Urutkan", group));
	sortRow->addWidget(m_sortCombo, 1);
	sortRow->addWidget(m_durationLimitCheck);
	sortRow->addWidget(m_maxDurationSpin);
	sortRow->addStretch(1);
	sortRow->addWidget(m_applyBtn);
	sortRow->addWidget(m_resetBtn);

	groupLayout->addLayout(filterRow);
	groupLayout->addLayout(sortRow);

	connect(m_durationLimitCheck, &QCheckBox::toggled, m_maxDurationSpin,
	        &QSpinBox::setEnabled);

	return group;
}

QWidget* MainWindow::createDetailPanel()
{
	auto* panel = new QWidget(this);
	auto* layout = new QVBoxLayout(panel);
	layout->setContentsMargins(10, 10, 10, 10);
	layout->setSpacing(8);

	m_detailTitle = new QLabel("Pilih film pada tabel", panel);
	QFont detailFont = m_detailTitle->font();
	detailFont.setPointSize(detailFont.pointSize() + 4);
	detailFont.setBold(true);
	m_detailTitle->setFont(detailFont);
	m_detailTitle->setWordWrap(true);

	m_detailMeta = new QLabel(
	    "Detail film dan rekomendasi terkait akan tampil di sini.", panel);
	m_detailMeta->setWordWrap(true);
	m_detailMeta->setStyleSheet("color: #5a6472;");

	m_detailSynopsis = new QLabel(panel);
	m_detailSynopsis->setWordWrap(true);

	m_detailTheme = new QLabel(panel);
	m_detailTheme->setWordWrap(true);
	m_detailTheme->setStyleSheet("color: #5a6472; font-style: italic;");

	m_detailGraph = new QLabel(panel);
	m_detailGraph->setWordWrap(true);
	m_detailGraph->setStyleSheet("color: #2b6cb0;");

	auto* actionRow = new QHBoxLayout();
	m_queueBtn = new QPushButton("+ Antrean Tonton", panel);
	m_watchedBtn = new QPushButton("Tandai Sudah Ditonton", panel);
	m_queueBtn->setEnabled(false);
	m_watchedBtn->setEnabled(false);
	actionRow->addWidget(m_queueBtn);
	actionRow->addWidget(m_watchedBtn);
	actionRow->addStretch(1);

	auto* recommendationLabel =
	    new QLabel("Rekomendasi terkait (traversal Graph)", panel);
	QFont sectionFont = recommendationLabel->font();
	sectionFont.setBold(true);
	recommendationLabel->setFont(sectionFont);

	m_recommendationList = new QListWidget(panel);
	m_recommendationList->setAlternatingRowColors(true);
	m_recommendationList->setWordWrap(false);
	m_recommendationList->setHorizontalScrollBarPolicy(
	    Qt::ScrollBarAlwaysOff);

	layout->addWidget(m_detailTitle);
	layout->addWidget(m_detailMeta);
	layout->addWidget(m_detailSynopsis);
	layout->addWidget(m_detailTheme);
	layout->addWidget(m_detailGraph);
	layout->addLayout(actionRow);
	layout->addWidget(recommendationLabel);
	layout->addWidget(m_recommendationList, 1);

	return panel;
}

QWidget* MainWindow::createHistoryPanel()
{
	auto* panel = new QWidget(this);
	auto* layout = new QVBoxLayout(panel);
	layout->setContentsMargins(10, 10, 10, 10);
	layout->setSpacing(8);

	auto* header = new QLabel("Riwayat Tontonan — Stack (LIFO)", panel);
	QFont headerFont = header->font();
	headerFont.setBold(true);
	header->setFont(headerFont);

	m_historyInfo = new QLabel(panel);
	m_historyInfo->setWordWrap(true);
	m_historyInfo->setStyleSheet("color: #5a6472;");

	m_historyList = new QListWidget(panel);
	m_historyList->setAlternatingRowColors(true);

	auto* buttonRow = new QHBoxLayout();
	auto* popBtn = new QPushButton("Batalkan Terakhir (pop)", panel);
	auto* clearBtn = new QPushButton("Kosongkan", panel);
	buttonRow->addWidget(popBtn);
	buttonRow->addWidget(clearBtn);
	buttonRow->addStretch(1);

	layout->addWidget(header);
	layout->addWidget(m_historyInfo);
	layout->addWidget(m_historyList, 1);
	layout->addLayout(buttonRow);

	connect(popBtn, &QPushButton::clicked, this, &MainWindow::popHistory);
	connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearHistory);
	connect(m_historyList, &QListWidget::itemClicked, this,
	        &MainWindow::handleSideItemClicked);

	return panel;
}

QWidget* MainWindow::createQueuePanel()
{
	auto* panel = new QWidget(this);
	auto* layout = new QVBoxLayout(panel);
	layout->setContentsMargins(10, 10, 10, 10);
	layout->setSpacing(8);

	auto* header = new QLabel("Antrean Tonton — Queue (FIFO)", panel);
	QFont headerFont = header->font();
	headerFont.setBold(true);
	header->setFont(headerFont);

	m_queueInfo = new QLabel(panel);
	m_queueInfo->setWordWrap(true);
	m_queueInfo->setStyleSheet("color: #5a6472;");

	m_queueList = new QListWidget(panel);
	m_queueList->setAlternatingRowColors(true);

	auto* buttonRow = new QHBoxLayout();
	auto* nextBtn = new QPushButton("Tonton Berikutnya (dequeue)", panel);
	auto* clearBtn = new QPushButton("Kosongkan", panel);
	buttonRow->addWidget(nextBtn);
	buttonRow->addWidget(clearBtn);
	buttonRow->addStretch(1);

	layout->addWidget(header);
	layout->addWidget(m_queueInfo);
	layout->addWidget(m_queueList, 1);
	layout->addLayout(buttonRow);

	connect(nextBtn, &QPushButton::clicked, this, &MainWindow::dequeueNext);
	connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearQueue);
	connect(m_queueList, &QListWidget::itemClicked, this,
	        &MainWindow::handleSideItemClicked);

	return panel;
}

void MainWindow::populateGenreCombo()
{
	m_genreCombo->clear();
	m_genreCombo->addItem("Semua");
	for (const QString& genre : m_service.genres()) {
		m_genreCombo->addItem(genre);
	}
}

void MainWindow::applySearchAndSort()
{
	FilterCriteria criteria;
	criteria.query = m_searchEdit->text();
	criteria.genre = m_genreCombo->currentText();
	criteria.minYear = m_minYearSpin->value();
	criteria.minRating = m_minRatingSpin->value();
	criteria.maxDuration =
	    m_durationLimitCheck->isChecked() ? m_maxDurationSpin->value() : 0;

	const int code = m_sortCombo->currentData().toInt();
	const auto field = static_cast<SortField>(code / 10);
	const auto order = static_cast<SortOrder>(code % 10);

	// Satu pipeline: filter -> Merge Sort.
	m_displayedFilms = m_service.searchAndSort(criteria, field, order);
	renderTable(m_displayedFilms);
}

void MainWindow::resetFilters()
{
	// Blokir sinyal sementara agar reset hanya memicu satu kali proses.
	const QSignalBlocker searchBlocker(m_searchEdit);
	const QSignalBlocker yearBlocker(m_minYearSpin);
	const QSignalBlocker ratingBlocker(m_minRatingSpin);
	const QSignalBlocker durationBlocker(m_durationLimitCheck);

	m_searchEdit->clear();
	m_genreCombo->setCurrentIndex(0);
	m_minYearSpin->setValue(1900);
	m_minRatingSpin->setValue(0.0);
	m_durationLimitCheck->setChecked(false);
	m_maxDurationSpin->setValue(180);
	m_sortCombo->setCurrentIndex(0);

	applySearchAndSort();
	updateStatus("Filter dan urutan direset.");
}

void MainWindow::renderTable(const QVector<Film>& films)
{
	const int keepId = m_selectedFilmId;

	{
		// Cegah selectionChanged terpicu saat tabel sedang diisi ulang.
		const QSignalBlocker blocker(m_table);
		m_table->clearContents();
		m_table->setRowCount(films.size());

		for (int row = 0; row < films.size(); ++row) {
			const Film& film = films.at(row);

			auto* idItem = new QTableWidgetItem(QString::number(film.id));
			auto* titleItem = new QTableWidgetItem(film.judul);
			auto* genreItem = new QTableWidgetItem(film.genre);
			auto* yearItem =
			    new QTableWidgetItem(QString::number(film.tahun));
			auto* durationItem =
			    new QTableWidgetItem(QString::number(film.durasiMenit));
			auto* ratingItem = new QTableWidgetItem(
			    QString::number(film.rating, 'f', 1));

			idItem->setTextAlignment(Qt::AlignCenter);
			genreItem->setTextAlignment(Qt::AlignCenter);
			yearItem->setTextAlignment(Qt::AlignCenter);
			durationItem->setTextAlignment(Qt::AlignRight |
			                               Qt::AlignVCenter);
			ratingItem->setTextAlignment(Qt::AlignCenter);

			titleItem->setToolTip(
			    QString("%1\nTema: %2\n%3")
			        .arg(film.judul,
			             film.tema.join(", "),
			             film.sinopsis));

			m_table->setItem(row, 0, idItem);
			m_table->setItem(row, 1, titleItem);
			m_table->setItem(row, 2, genreItem);
			m_table->setItem(row, 3, yearItem);
			m_table->setItem(row, 4, durationItem);
			m_table->setItem(row, 5, ratingItem);
		}
	}

	// Pertahankan film yang sedang dipilih bila masih lolos filter.
	if (keepId > 0) {
		for (int row = 0; row < films.size(); ++row) {
			if (films.at(row).id == keepId) {
				const QSignalBlocker blocker(m_table);
				m_table->setCurrentCell(row, 1);
				break;
			}
		}
	}

	updateStatus();
}

void MainWindow::handleTableSelectionChanged()
{
	const int filmId = selectedFilmId();
	if (filmId > 0 && filmId != m_selectedFilmId) {
		showFilmDetails(filmId);
	}
}

void MainWindow::handleTableDoubleClicked(int row, int column)
{
	Q_UNUSED(column);

	if (row < 0 || row >= m_displayedFilms.size()) {
		return;
	}

	showFilmDetails(m_displayedFilms.at(row).id);
	addSelectedToQueue();
}

void MainWindow::handleSideItemClicked(QListWidgetItem* item)
{
	if (!item) {
		return;
	}

	const int filmId = item->data(Qt::UserRole).toInt();
	if (filmId <= 0) {
		return;
	}

	showFilmDetails(filmId);
	selectFilmInTable(filmId);
}

void MainWindow::showFilmDetails(int filmId)
{
	const Film film = m_service.filmById(filmId);
	if (film.id == 0) {
		return;
	}

	m_selectedFilmId = film.id;

	m_detailTitle->setText(film.judul);
	m_detailMeta->setText(QString("%1 · %2 · %3 menit · Rating %4/10")
	                          .arg(film.genre)
	                          .arg(film.tahun)
	                          .arg(film.durasiMenit)
	                          .arg(film.rating, 0, 'f', 1));
	m_detailSynopsis->setText(film.sinopsis);
	m_detailTheme->setText(QString("Tema: %1")
	                           .arg(film.tema.isEmpty()
	                                    ? QString("-")
	                                    : film.tema.join(", ")));

	refreshRecommendations(film.id);
	updateDetailActions();
}

void MainWindow::refreshRecommendations(int filmId)
{
	const FilmGraph::FilmGraph& graph = m_service.graph();
	const QVector<FilmGraph::Recommendation> recommendations =
	    m_service.recommendationsFor(filmId, 8);

	QString info = QString("Terhubung langsung dengan %1 film · graf: %2 node, "
	                       "%3 relasi")
	                   .arg(graph.neighbors(filmId).size())
	                   .arg(graph.vertexCount())
	                   .arg(graph.edgeCount());

	// Tunjukkan jalur BFS ke rekomendasi teratas sebagai bukti traversal.
	if (!recommendations.isEmpty()) {
		QVector<int> path;
		const int targetId = recommendations.first().filmId;
		if (graph.shortestPath(filmId, targetId, path) && path.size() > 2) {
			QStringList names;
			for (int id : path) {
				names << m_service.filmById(id).judul;
			}
			info += QString("\nJalur BFS ke %1: %2")
			            .arg(m_service.filmById(targetId).judul,
			                 names.join(" → "));
		}
	}

	m_detailGraph->setText(info);

	m_recommendationList->clear();

	if (recommendations.isEmpty()) {
		auto* emptyItem =
		    new QListWidgetItem("Tidak ada film lain yang cukup mirip.",
		                        m_recommendationList);
		emptyItem->setFlags(Qt::NoItemFlags);
		return;
	}

	for (const FilmGraph::Recommendation& recommendation : recommendations) {
		const Film film = m_service.filmById(recommendation.filmId);

		QString reason = recommendation.reason;
		const int separator = reason.indexOf(" · ");
		if (separator > 0) {
			reason = reason.left(separator);
		}
		if (recommendation.hop > 1) {
			const Film via = m_service.filmById(recommendation.viaId);
			reason = QString("via %1 · %2").arg(via.judul, reason);
		}

		const QString text = QString("%1 (%2) · %3\n   %4 · skor %5 · %6 hop")
		                         .arg(film.judul)
		                         .arg(film.tahun)
		                         .arg(film.rating, 0, 'f', 1)
		                         .arg(reason)
		                         .arg(recommendation.score, 0, 'f', 2)
		                         .arg(recommendation.hop);

		auto* item = new QListWidgetItem(text, m_recommendationList);
		item->setData(Qt::UserRole, film.id);
		item->setSizeHint(QSize(0, 46));
		item->setToolTip(
		    QString("%1\nRelasi: %2\nSkor kemiripan: %3 (%4 hop)")
		        .arg(film.judul,
		             recommendation.reason,
		             QString::number(recommendation.score, 'f', 2))
		        .arg(recommendation.hop));
	}
}

void MainWindow::refreshHistoryPanel()
{
	m_historyList->clear();

	const QVector<int> ids = m_history.items();
	if (ids.isEmpty()) {
		auto* emptyItem = new QListWidgetItem(
		    "Belum ada film yang ditandai sudah ditonton.",
		    m_historyList);
		emptyItem->setFlags(Qt::NoItemFlags);
		m_historyInfo->setText(
		    "Stack kosong. Tekan \"Tandai Sudah Ditonton\" pada panel "
		    "detail.");
		return;
	}

	// Ditampilkan terbaru di atas, sesuai posisi top-of-stack.
	for (int i = ids.size() - 1; i >= 0; --i) {
		const Film film = m_service.filmById(ids.at(i));
		auto* item = new QListWidgetItem(
		    QString("%1. %2 (%3)")
		        .arg(ids.size() - i)
		        .arg(film.judul)
		        .arg(film.tahun),
		    m_historyList);
		item->setData(Qt::UserRole, film.id);
	}

	m_historyInfo->setText(
	    QString("%1 film di riwayat · entri teratas = terakhir ditonton")
	        .arg(ids.size()));
}

void MainWindow::refreshQueuePanel()
{
	m_queueList->clear();

	const QVector<int> ids = m_queue.items();
	if (ids.isEmpty()) {
		auto* emptyItem = new QListWidgetItem(
		    "Antrean tonton masih kosong.", m_queueList);
		emptyItem->setFlags(Qt::NoItemFlags);
		m_queueInfo->setText(
		    "Queue kosong. Klik dua kali film pada tabel atau tekan "
		    "\"+ Antrean Tonton\".");
		updateDetailActions();
		return;
	}

	for (int i = 0; i < ids.size(); ++i) {
		const Film film = m_service.filmById(ids.at(i));
		QString text = QString("%1. %2 (%3)")
		                   .arg(i + 1)
		                   .arg(film.judul)
		                   .arg(film.tahun);
		if (i == 0) {
			text += "   ← berikutnya";
		}
		auto* item = new QListWidgetItem(text, m_queueList);
		item->setData(Qt::UserRole, film.id);
	}

	m_queueInfo->setText(
	    QString("%1 film dalam antrean · urutan FIFO (depan -> belakang)")
	        .arg(ids.size()));
	updateDetailActions();
}

void MainWindow::updateDetailActions()
{
	const bool hasSelection = m_selectedFilmId > 0;
	m_queueBtn->setEnabled(hasSelection &&
	                       !m_queue.contains(m_selectedFilmId));
	m_watchedBtn->setEnabled(hasSelection);
}

void MainWindow::addSelectedToQueue()
{
	if (m_selectedFilmId <= 0) {
		updateStatus("Pilih film terlebih dahulu.");
		return;
	}
	if (m_queue.contains(m_selectedFilmId)) {
		updateStatus(QString("%1 sudah ada di antrean tonton.")
		                 .arg(filmLabel(m_selectedFilmId)));
		return;
	}

	m_queue.enqueue(m_selectedFilmId);
	refreshQueuePanel();
	updateStatus(QString("%1 ditambahkan ke antrean tonton (enqueue).")
	                 .arg(filmLabel(m_selectedFilmId)));
}

void MainWindow::markSelectedAsWatched()
{
	if (m_selectedFilmId <= 0) {
		updateStatus("Pilih film terlebih dahulu.");
		return;
	}

	m_history.push(m_selectedFilmId);
	const bool removedFromQueue = m_queue.remove(m_selectedFilmId);

	refreshHistoryPanel();
	refreshQueuePanel();

	QString message = QString("%1 ditandai sudah ditonton (push ke stack).")
	                      .arg(filmLabel(m_selectedFilmId));
	if (removedFromQueue) {
		message += " Film juga dihapus dari antrean.";
	}
	updateStatus(message);
}

void MainWindow::popHistory()
{
	int filmId = 0;
	if (!m_history.pop(filmId)) {
		updateStatus("Riwayat tontonan kosong.");
		return;
	}

	refreshHistoryPanel();
	showFilmDetails(filmId);
	selectFilmInTable(filmId);
	updateStatus(QString("%1 dibatalkan dari riwayat (pop).")
	                 .arg(filmLabel(filmId)));
}

void MainWindow::clearHistory()
{
	m_history.clear();
	refreshHistoryPanel();
	updateStatus("Riwayat tontonan dikosongkan.");
}

void MainWindow::dequeueNext()
{
	int filmId = 0;
	if (!m_queue.dequeue(filmId)) {
		updateStatus("Antrean tonton kosong.");
		return;
	}

	refreshQueuePanel();
	showFilmDetails(filmId);
	selectFilmInTable(filmId);
	updateStatus(QString("%1 diambil dari antrean (dequeue) dan siap "
	                     "ditonton.")
	                 .arg(filmLabel(filmId)));
}

void MainWindow::clearQueue()
{
	m_queue.clear();
	refreshQueuePanel();
	updateStatus("Antrean tonton dikosongkan.");
}

int MainWindow::selectedFilmId() const
{
	const int row = m_table->currentRow();
	if (row < 0 || row >= m_displayedFilms.size()) {
		return 0;
	}
	return m_displayedFilms.at(row).id;
}

QString MainWindow::filmLabel(int filmId) const
{
	const Film film = m_service.filmById(filmId);
	return film.id > 0 ? film.judul : QString("Film #%1").arg(filmId);
}

void MainWindow::selectFilmInTable(int filmId)
{
	for (int row = 0; row < m_displayedFilms.size(); ++row) {
		if (m_displayedFilms.at(row).id == filmId) {
			m_table->setCurrentCell(row, 1);
			m_table->scrollToItem(m_table->item(row, 1));
			return;
		}
	}

	updateStatus(QString("%1 sedang tidak ada di hasil filter saat ini.")
	                 .arg(filmLabel(filmId)));
}

void MainWindow::updateStatus(const QString& message)
{
	const QString summary =
	    QString("Menampilkan %1 dari %2 film · Urut: %3 · Graph: %4 node / %5 "
	            "relasi")
	        .arg(m_displayedFilms.size())
	        .arg(m_service.films().size())
	        .arg(m_sortCombo->currentText())
	        .arg(m_service.graph().vertexCount())
	        .arg(m_service.graph().edgeCount());

	statusBar()->showMessage(message.isEmpty() ? summary
	                                          : message + "  |  " + summary);
}
