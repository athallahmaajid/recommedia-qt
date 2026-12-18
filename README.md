# Recommedia

Proyek Ujian Akhir Semester 3 Struktur Data

## Aplikasi Pengelolaan Data Menggunakan Struktur Data dan Antarmuka Qt

Melalui proyek ini mahasiswa diharapkan mampu:

1. Mengintegrasikan logika program C++ dengan antarmuka GUI berbasis Qt.
2. Mengimplementasikan struktur data secara mandiri (Array, Linked List, Stack, Queue, Tree, Hash, Graph, dll).
3. Menghubungkan operasi struktur data dengan event GUI Qt.
4. Mengelola data input pengguna dan menampilkannya pada komponen Qt Widgets.
5. Menyusun laporan final yang menjelaskan alur program, desain struktur data, serta implementasinya.

### Ketentuan:

1. Program wajib mengandung:
   - Sorting (pengurutan data, **selain Bubble Sort**)
   - Searching (pencarian data)
   - Graph (hubungan antar data/ rute)

   Tambahan materi: (Penambahan nilai jika digunakan)
   - Tree
   - Stack
   - Queue
   - Heaps and Priority Queue

2. Data yang dikelola dalam aplikasi harus **minimal 30 item**.
3. Bahasa pemrograman: **C++** dengan antarmuka GUI berbasis **Qt**.
4. Laporan berisi:
   - Latar belakang
   - Rumusan masalah
   - Tujuan
   - Landasan teori (Sorting, Searching, Graph yang digunakan, _Tambahan materi_)
   - Flowchart
   - Screenshot kode & hasil uji coba
   - Analisis hasil dan Kesimpulan
   - Pembagian tugas anggota kelompok
5. Projek diupload di Kelas USU berupa:
   - Laporan
   - Program C++ dan Qt (Wajib ada)
   - Link Youtube (Presentasi Projek)

---

## Implementasi

### Alur utama aplikasi

```
muat data (30 film) -> filter & cari -> urutkan (Merge Sort) -> pilih film
    -> detail film + rekomendasi terkait (traversal Graph)
```

Panel pendamping **Riwayat (Stack)** dan **Antrean (Queue)** melengkapi alur
utama tanpa mengubah inti aplikasi.

### Struktur modul

| File | Peran |
| --- | --- |
| `film_engine.h/.cpp` | Struktur `Film`, dataset 30 film, **Merge Sort**, pencarian + filter, **binary search** by id |
| `film_graph.h/.cpp` | **Graph** kemiripan film berbobot (adjacency list), traversal **BFS**, pencarian jalur terpendek, dan rekomendasi bertingkat |
| `recommendation_service.h/.cpp` | Lapisan penghubung UI <-> logika: memuat data, membangun Graph, menjalankan pipeline filter + sort, menyajikan rekomendasi |
| `watch_history.h/.cpp` | **Stack** (LIFO) untuk riwayat tontonan |
| `watch_queue.h/.cpp` | **Queue** (FIFO) untuk antrean tonton |
| `mainwindow.h/.cpp` | Antarmuka Qt: tabel katalog, kontrol filter/sort, panel detail, rekomendasi, riwayat, antrean |

`MainWindow` hanya menangani tampilan dan event Qt; seluruh logika data berada
di modul C++ non-Qt-widget sehingga mudah diuji dan dijelaskan di laporan.

### Graph kemiripan film

- **Node**: id film. **Edge**: relasi kemiripan dua arah dengan bobot 0.0-1.0.
- Bobot dihitung dari atribut film: genre sama (+0.55), tema sama (+0.09 per
  tema, maks 0.27), tahun berdekatan (+0.08), durasi mirip (+0.05), rating
  selevel (+0.05). Edge otomatis dibuat bila genre sama atau minimal dua tema
  sama. Ditambah 12 relasi kurasi manual untuk menjembatani film lintas genre.
- Dataset saat ini menghasilkan **30 node dan 48 relasi**.
- **Rekomendasi** memakai perluasan Dijkstra (max-product) dengan penyusutan
  skor per hop: tetangga langsung (hop 1) selalu diunggulkan, lalu film yang
  terjangkau lewat perantara (hop 2-3) muncul dengan label `via <film>`.
- **BFS** dipakai untuk jalur terpendek antara dua film (ditampilkan di panel
  detail) dan tersedia untuk demo urutan traversal (`breadthFirstOrder`).

### Memilih dan mengurutkan data

- **Sorting**: Merge Sort pada `FilmEngine::mergeSort` (field: rating, tahun,
  durasi, judul; arah menaik/menurun dengan tie-breaker deterministik).
- **Searching**: `searchAndFilter` mendukung multi-kata kunci (AND) pada judul,
  genre, tema, dan sinopsis; filter genre, tahun minimum, rating minimum, dan
  durasi maksimum. `binarySearchById` mencari film berdasarkan id pada master
  data yang selalu terurut menaik.

### Menjalankan

Dengan Qt 6 (qmake):

```sh
qmake6 recommedia-qt.pro
make -j$(nproc)
./recommedia
```

Atau di dalam Nix dev shell (`nix develop`):

```sh
qmake -o build/Makefile recommedia-qt.pro
make -C build -j$(nproc)
./build/recommedia
```

Klik salah satu film untuk melihat detail dan rekomendasi; klik dua kali film
atau tekan **+ Antrean Tonton** untuk memasukkannya ke antrean; klik item
rekomendasi untuk berpindah ke film tersebut.
