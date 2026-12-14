# PROJECT_SPEC — K15 Optimalisasi Distribusi Pupuk

**Kelompok:** K15
**Tema:** Optimalisasi Distribusi Pupuk
**Modul:** M1-Kebutuhan dan M2-Distribusi
**Bahasa implementasi utama:** C++17 (console, `g++`, standard library)
**Status dokumen:** Spesifikasi tahap Praktik 01. Belum ada coding fitur pada tahap ini.

---

## 1. Sumber dan ketersediaan dokumen

| Sumber yang diminta | Ketersediaan | Tindakan |
|---|---|---|
| Dokumen pembagian kelompok | **Tidak tersedia** di workspace/repository | Memakai identitas kelompok K15 dan tema "Optimalisasi Distribusi Pupuk" dari `01_analisis_spesifikasi.md`. |
| Workbook data dictionary | **Tidak tersedia** di workspace/repository | Memakai definisi indikator, satuan, bobot, arah, formula, dan catatan khusus yang tertulis pada `01_analisis_spesifikasi.md`. |

Catatan: pencarian dilakukan pada workspace (`/workspaces`) untuk berkas `.xlsx`, `.xls`, `.csv`, nama yang mengandung "kelompok", "dictionary", "pembagian", dan "data buku". Tidak ada berkas sumber yang ditemukan. Tidak ada nilai yang dikarang untuk menggantikan data dictionary; seluruh definisi di bawah disalin dari spesifikasi tertulis.

---

## 2. Masalah

Distribusi pupuk perlu diprioritaskan ketika jumlah stok terbatas dibanding kebutuhan pada sejumlah lokasi. Tanpa perhitungan yang konsisten, lokasi dengan defisit, luas lahan, tahap pertumbuhan, rasio stok, jarak, dan urgensi yang berbeda sulit diperingkatkan secara adil dan dapat dipertanggungjawabkan dalam simulasi.

Kasus ini adalah **simulasi UAS** dengan data sintetis. Formula, bobot, dan rubrik bukan kebijakan resmi, standar keselamatan, diagnosis, rekomendasi klinis/agronomi, atau bukti empiris.

---

## 3. Tujuan

1. Menyediakan aplikasi console C++17 yang menghitung skor kebutuhan (M1) dan skor distribusi (M2) untuk 30 record sintetis.
2. Menghasilkan peringkat prioritas distribusi yang hanya memuat record `VALID`.
3. Mendemonstrasikan enam materi RPS secara bermakna: Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, dan Call Stack.
4. Menjaga reproduksibilitas dataset dengan random seed default `42`.
5. Menyediakan dokumentasi, pengujian, dan demo web statis yang paritasnya dapat diperiksa terhadap implementasi C++17.

---

## 4. Aktor

| Aktor | Peran |
|---|---|
| Petugas simulasi / pengguna console | Menjalankan menu, melihat data, mengubah record, mencari, mengurutkan, menghitung skor, dan melihat peringkat. |
| Penguji / dosen | Mengompilasi, menjalankan, memeriksa bukti uji, dan membandingkan hasil web dengan C++17. |
| Pengembang (kelompok K15) | Memelihara source, dataset sintetis, dokumentasi, dan bukti pengujian. |

---

## 5. Ruang lingkup

**Termasuk:**
- Program console C++17 modular dengan menu teks.
- Dataset sintetis tepat **30 record**, seluruhnya fiktif, seed default `42`.
- CRUD record melalui Pointer dan Linked List manual.
- Sorting manual (Selection Sort) dan Searching manual (Linear Search).
- Stack LIFO manual untuk riwayat/undo.
- Call Stack melalui pemanggilan fungsi bertingkat.
- Perhitungan M1, M2, skor akhir `S = 0.50M1 + 0.50M2`, dan ranking.
- Validasi status record dan pengecualian record tidak valid dari ranking.
- File handling untuk data/riwayat (tahap lanjut).
- Dokumentasi, pengujian, `TEST_PARITY.md`, dan demo web statis.

**Tidak termasuk (non-fitur):**
- Koneksi database, API eksternal, atau layanan berbayar.
- Rekomendasi dosis pupuk nyata, diagnosis agronomi, atau klaim empiris.
- Multi-user, autentikasi, atau jaringan.
- GUI desktop; antarmuka web hanya demo statis HTML/CSS/JavaScript.
- Penggunaan `std::sort`, `std::find`, `std::list`, atau `std::stack` sebagai pengganti implementasi manual.
- Penggunaan Python sebagai implementasi, generator, atau validator utama.

---

## 6. Fitur inti

1. **Manajemen data (Linked List + Pointer):** tambah, tampil, ubah, hapus, cari record.
2. **Generator data sintetis:** tepat 30 record fiktif, reproducible dengan seed `42`.
3. **Validasi status:** `VALID`, `DATA_INCOMPLETE`, `INVALID`; hanya `VALID` dihitung dan diranking.
4. **Perhitungan M1:** skor kebutuhan pupuk, luas lahan, dan tahap pertumbuhan.
5. **Perhitungan M2:** skor rasio stok terhadap kebutuhan, jarak distribusi, dan urgensi.
6. **Agregasi dan ranking:** skor modul, skor akhir, urutan prioritas, dengan sorting manual.
7. **Pencarian:** pencarian record berdasarkan ID/nama dengan Linear Search manual.
8. **Riwayat/undo:** Stack LIFO manual untuk aksi CRUD.
9. **Demonstrasi Call Stack:** jalur pemanggilan fungsi bertingkat yang terlihat pada output/log.
10. **File handling:** simpan/muat data dan riwayat dalam berkas teks.
11. **Demo web statis:** antarmuka uji HTML/CSS/JS dengan data dan hasil yang dapat dibandingkan.

---

## 7. Kebutuhan fungsional

| ID | Kebutuhan | Kriteria |
|---|---|---|
| FR-01 | Menampilkan menu utama | Menu console dapat dipilih dan kembali ke menu tanpa crash. |
| FR-02 | Menghasilkan 30 record sintetis | Tepat 30 record, fiktif, seed `42`, dapat direproduksi. |
| FR-03 | Menampilkan seluruh record | Menampilkan data dan status tiap record. |
| FR-04 | Menambah record | Record baru masuk ke Linked List; input divalidasi. |
| FR-05 | Mengubah record | Record ditemukan via Searching manual lalu diubah. |
| FR-06 | Menghapus record | Node dihapus dari Linked List dengan pengelolaan pointer yang benar. |
| FR-07 | Mencari record | Linear Search manual berdasarkan ID atau nama. |
| FR-08 | Menghitung M1 | Skor tiga indikator M1 dan agregat M1 dihitung untuk record `VALID`. |
| FR-09 | Menghitung M2 | Skor tiga indikator M2 dan agregat M2 dihitung untuk record `VALID`. |
| FR-10 | Menghitung skor akhir | `S = 0.50M1 + 0.50M2`, ditampilkan 2 desimal. |
| FR-11 | Meranking | Hanya `VALID`; urutan memakai Sorting manual. |
| FR-12 | Menampilkan status data | `DATA_INCOMPLETE` dan `INVALID` dilaporkan, tidak diranking. |
| FR-13 | Riwayat/undo | Stack LIFO manual menyimpan aksi dan mendukung undo. |
| FR-14 | Demonstrasi Call Stack | Pemanggilan bertingkat terlihat pada output/log. |
| FR-15 | Simpan/muat berkas | Data dan riwayat dapat disimpan lalu dimuat kembali. |
| FR-16 | Menjaga presisi | Perhitungan internal penuh; tampilan skor 2 desimal. |

---

## 8. Kebutuhan nonfungsional

| ID | Kebutuhan |
|---|---|
| NFR-01 | Dapat dikompilasi dengan `g++` mode C++17 tanpa error. |
| NFR-02 | Modular: pemisahan data, validasi, perhitungan, struktur data, I/O, dan menu. |
| NFR-03 | Reproducible: seed sama + algoritma sama menghasilkan dataset sama. |
| NFR-04 | Tidak bergantung pada layanan berbayar atau API eksternal. |
| NFR-05 | Tidak menyimpan token, password, API key, atau data pribadi nyata. |
| NFR-06 | Output console mudah dibaca; skor tampil 2 desimal. |
| NFR-07 | Aman terhadap input tidak valid (tidak crash; menampilkan status). |
| NFR-08 | Dapat diuji dengan test vector dan hasil aktual dicatat. |
| NFR-09 | Demo web statis tidak mengklaim menjalankan binary C++17. |
| NFR-10 | Tidak ada klaim build/test berhasil tanpa bukti eksekusi. |

---

## 9. Input — Proses — Output

| Tahap | Uraian |
|---|---|
| **Input** | 30 record sintetis dengan field: ID, nama lokasi fiktif, kebutuhan pupuk (kg/periode), luas lahan (ha), tahap pertumbuhan (kategori), stok pupuk, jarak distribusi (km), urgensi (level 0–4). Input pengguna melalui menu (tambah/ubah/cari/hapus). |
| **Proses** | Validasi status → hitung defisit → konversi skor indikator (BENEFIT/COST/URGENCY/CATEGORY) → normalisasi min–maks antar record `VALID` → agregasi M1 dan M2 → skor akhir → sorting manual → ranking → pencarian/riwayat. |
| **Output** | Daftar record + status; skor indikator, M1, M2, skor akhir; ranking record `VALID`; hasil pencarian; riwayat aksi; ringkasan statistik; berkas simpanan. |

Status `DATA_INCOMPLETE` dan `INVALID` dilaporkan pada output tetapi **tidak** dimasukkan ke ranking.

---

## 10. Definisi indikator, bobot, arah, dan formula (disalin dari spesifikasi)

**Formula skor akhir:** `S = 0.50M1 + 0.50M2`

### M1 — Kebutuhan

| Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---:|---|---|---|
| Kebutuhan pupuk | 50% | kg/periode | URGENCY | Defisit kebutuhan lebih besar mendapat skor lebih tinggi; nilai kebutuhan menjadi input untuk hitung defisit |
| Luas lahan | 30% | hektare | BENEFIT | Luas lebih besar mendapat skor kebutuhan lebih tinggi, dibaca bersama kebutuhan total |
| Tahap pertumbuhan | 20% | kategori | CATEGORY | Awal=60; vegetatif=100; generatif=80; pascapanen=0; asumsi simulasi |

### M2 — Distribusi

| Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---:|---|---|---|
| Rasio stok terhadap kebutuhan | 50% | rasio | COST | Rasio lebih rendah menunjukkan kekurangan lebih besar dan mendapat skor lebih tinggi |
| Jarak distribusi | 30% | km | COST | Jarak lebih pendek mendapat skor lebih tinggi |
| Urgensi kebutuhan | 20% | level 0–4 | URGENCY | Level 0–4 = 0, 25, 50, 75, 100 |

**Jumlah bobot M1 = 50 + 30 + 20 = 100%. Jumlah bobot M2 = 50 + 30 + 20 = 100%. Bobot tidak diubah.**

**Catatan domain khusus:** Tahap tanaman dan kebutuhan pupuk hanya skenario fiktif; bukan rekomendasi dosis pupuk atau saran agronomi. Output tidak boleh disebut sebagai rekomendasi pemupukan nyata.

### Agregasi

Untuk setiap modul: `M = Σ((bobot indikator/100) × skor indikator 0–100)`. Formula akhir kelompok diterapkan setelah modul valid.

---

## 11. Aturan konversi skor

- **BENEFIT:** `score = 100 * (x - min) / (max - min)`.
- **COST:** `score = 100 * (max - x) / (max - min)`.
- **URGENCY:** diperlakukan seperti BENEFIT untuk tingkat urgensi (nilai lebih besar = prioritas lebih tinggi).
- Jika `max == min`, tetapkan skor **50** untuk seluruh record indikator tersebut dan jelaskan.
- **Ordinal urgency level 0–4:** `0, 25, 50, 75, 100`.
- **Ordinal cost level 0–4:** `100, 75, 50, 25, 0`.
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama. Tidak membandingkan skor lintas kelompok seolah-olah skala mentahnya identik.
- Kategori memakai rubrik eksplisit. Kategori yang belum didefinisikan dilaporkan sebagai asumsi yang disetujui sebelum simulasi, bukan diberi angka diam-diam.

### Asumsi turunan yang dipakai (ditandai eksplisit)

- **Defisit kebutuhan** = `max(0, kebutuhan_pupuk - stok_pupuk)`. Nilai ini menjadi nilai mentah indikator M1 "Kebutuhan pupuk" yang berarah URGENCY, lalu dinormalisasi BENEFIT antar record `VALID`.
- Normalisasi min–maks dihitung hanya dari record yang berstatus `VALID`.
- Skor ordinal urgensi dan skor kategori `tahap pertumbuhan` memakai nilai rubrik langsung (tidak dinormalisasi ulang).
- Rasio stok terhadap kebutuhan dihitung dari nilai penuh `stok_pupuk / kebutuhan_pupuk` tanpa pembulatan sebelum agregasi.
- Perhitungan internal memakai presisi penuh; pembulatan 2 desimal hanya untuk tampilan.

---

## 12. Status record

Status ditentukan berurutan: **DATA_INCOMPLETE** lebih dulu (ada data wajib yang hilang/tidak diketahui), lalu **INVALID** (data ada tetapi di luar ketentuan), selain itu **VALID**.

| Status | Definisi | Dapat dihitung? | Dapat diranking? |
|---|---|---|---|
| `VALID` | Semua field wajib terisi dan memenuhi rentang. | Ya | Ya |
| `DATA_INCOMPLETE` | Ada field wajib kosong, `null`, atau "tidak diketahui". | Tidak | Tidak |
| `INVALID` | Semua field terisi tetapi ada nilai di luar rentang/ketentuan. | Tidak | Tidak |

Field wajib: ID, nama lokasi, kebutuhan pupuk, luas lahan, tahap pertumbuhan, stok pupuk, jarak distribusi, urgensi.

Ketentuan validasi:

| Field | Aturan |
|---|---|
| ID | Tidak kosong dan unik dalam dataset. |
| Nama lokasi | Tidak kosong (fiktif). |
| Kebutuhan pupuk | Numerik dan `> 0` kg/periode (agar rasio terdefinisi). |
| Luas lahan | Numerik dan `> 0` hektare. |
| Tahap pertumbuhan | Salah satu dari `awal`, `vegetatif`, `generatif`, `pascapanen`. |
| Stok pupuk | Numerik dan `>= 0`. |
| Jarak distribusi | Numerik dan `>= 0` km. |
| Urgensi | Bilangan bulat `0–4`. |

Record `DATA_INCOMPLETE`/`INVALID` tetap boleh ditampilkan dan diperbaiki, tetapi tidak masuk perhitungan skor maupun ranking akhir.

---

## 13. Pemetaan enam materi RPS ke fungsi aplikasi

| Materi RPS | Fungsi/komponen aplikasi | Wujud nyata |
|---|---|---|
| Sorting manual | `selectionSortByScore()` / `selectionSortByDeficit()` | Selection Sort manual pada array/vector record; tanpa `std::sort`. |
| Searching manual | `linearSearchById()` / `linearSearchByName()` | Penelusuran linear node/array; tanpa `std::find`. |
| Pointer | `swapRecord(Record*, Record*)`, akses `Node*`, parameter pointer | Pertukaran saat sorting, penelusuran Linked List, agregasi lewat pointer. |
| Linked List manual | `Node { Record data; Node* next; }`, `insertNode()`, `deleteNode()`, `traverse()` | Penyimpanan utama record, CRUD, traversal; tanpa `std::list`. |
| Stack LIFO manual | `pushHistory()`, `popHistory()`, `undoLastAction()` | Array/vector dengan indeks `top`; riwayat aksi CRUD; tanpa `std::stack`. |
| Call Stack | `computeScore()` → `computeM1()` → `normalizeBenefit()` → `scoreStage()` dan pemanggilan bertingkat lain | Jalur pemanggilan fungsi bertingkat terlihat pada output/log; dapat memakai rekursi traversal. |

---

## 14. Risiko

| Risiko | Dampak | Mitigasi |
|---|---|---|
| Data dictionary/pembagian kelompok tidak tersedia | Definisi bisa kurang lengkap | Memakai spesifikasi tertulis; mencatat asumsi eksplisit. |
| Normalisasi dibandingkan lintas skenario | Skor menyesatkan | Min–maks hanya dalam satu dataset/skenario. |
| Record invalid masuk ranking | Ranking salah | Validasi status sebelum hitung/rank. |
| Pembulatan sebelum agregasi | Selisih skor | Presisi penuh internal, 2 desimal hanya tampilan. |
| Implementasi manual keliru (pointer/memori) | Crash/memory leak | Uji batas, traversal hati-hati, pemetaan pointer jelas. |
| Klaim hasil tanpa bukti | Nilai tidak sah | Catat `PASS`/`FAIL`/`NOT RUN` dari eksekusi nyata. |
| Interpretasi agronomi | Klaim menyesatkan | Cantumkan disclaimer simulasi pada output/dokumen. |
| Kuota/akses AI atau Codespaces habis | Pekerjaan berhenti | FULL STOP, simpan progres, laporkan tanpa biaya. |

---

## 15. Batasan dan asumsi

- Dataset **tepat 30 record**, seluruhnya fiktif, seed default `42`; tidak memakai identitas nyata.
- C++17 adalah implementasi utama; web hanya demo antarmuka statis.
- Semua layanan harus gratis; dilarang billing, kartu kredit, atau layanan berbayar.
- Hanya Big Pickle melalui OpenCode yang dipakai; tanpa fallback/model lain.
- Bobot, formula, dan rubrik tidak diubah.
- Tidak memakai `std::sort`, `std::find`, `std::list`, atau `std::stack` sebagai pengganti materi manual.
- Kategori tahap pertumbuhan memakai rubrik yang diberikan; kategori lain harus disetujui sebelum diberi angka.
- Asumsi turunan (defisit, normalisasi antar `VALID`) dicatat pada Bagian 11 dan dapat ditinjau pada tahap desain/implementasi tanpa mengubah bobot.

---

## 16. Acceptance criteria

1. **AC-01** Program C++17 dapat dikompilasi dengan `g++ -std=c++17` dan dijalankan; hasil kompilasi dicatat dengan bukti.
2. **AC-02** Dataset berisi tepat 30 record sintetis, seluruhnya fiktif, reproducible dengan seed `42`; tidak ada identitas nyata.
3. **AC-03** Status `VALID`, `DATA_INCOMPLETE`, `INVALID` terdefinisi dan diterapkan; hanya `VALID` dihitung dan diranking.
4. **AC-04** Skor M1 memakai bobot 50/30/20 dan rubrik kategori yang benar; skor M2 memakai bobot 50/30/20 dan ordinal urgensi yang benar.
5. **AC-05** Normalisasi min–maks dalam satu dataset/skenario; `max == min` menghasilkan skor 50.
6. **AC-06** Skor akhir `S = 0.50M1 + 0.50M2` dihitung setelah modul valid dan ditampilkan 2 desimal tanpa membulatkan nilai internal.
7. **AC-07** Ranking memakai Sorting manual (bukan `std::sort`); pencarian memakai Searching manual (bukan `std::find`).
8. **AC-08** Data disimpan dalam Linked List manual dengan Pointer (bukan `std::list`); riwayat memakai Stack LIFO manual (bukan `std::stack`).
9. **AC-09** Demonstrasi Call Stack melalui pemanggilan fungsi bertingkat terlihat pada output/log.
10. **AC-10** Enam materi RPS tampak pada source dan bukti demonstrasi.
11. **AC-11** Tidak ada token, password, API key, atau secret di repository.
12. **AC-12** `PROGRESS.md` dan dokumentasi diperbarui berdasarkan bukti aktual; `TEST_PARITY.md` memuat minimal 5 test vector dengan hasil aktual.
13. **AC-13** Demo web statis tersedia dan tidak mengklaim menjalankan C++17; URL publikasi hanya ditulis jika sudah diuji tanpa login.
14. **AC-14** Tidak ada biaya, commit/push/publikasi tanpa persetujuan eksplisit, atau penggunaan model/provider AI lain.

---

## 17. Keterkaitan tahap berikutnya

| Tahap | Kaitan terhadap spesifikasi ini |
|---|---|
| 02 | IPO rinci, pseudocode, flowchart, kompleksitas. |
| 03 | Generator 30 data sintetis C++17 (seed 42). |
| 04 | Pointer, Linked List, CRUD. |
| 05 | Sorting manual, Searching manual, Call Stack. |
| 06–07 | Implementasi formula M1 dan M2 sesuai Bagian 10–12. |
| 08 | Integrasi modul, skor akhir, menu, ranking. |
| 09 | Stack LIFO, riwayat, file handling. |
| 10–11 | Pengujian, validasi, statistik, sensitivitas. |
| 12 | Dokumentasi, demo web, audit final. |
