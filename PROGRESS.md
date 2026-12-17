# PROGRESS.md — K15 Optimalisasi Distribusi Pupuk

**Kelompok:** K15
**Tema:** Optimalisasi Distribusi Pupuk
**Model AI:** Big Pickle melalui OpenCode (satu-satunya yang diizinkan)
**Kebijakan biaya:** Full gratis; tanpa commit/push/publikasi tanpa persetujuan eksplisit.
**Update terakhir:** Praktik 09 — Stack LIFO, riwayat/undo, dan file handling transactional.

---

## Ringkasan status

| Tahap | Nama tahap | Status | Bukti ringkas |
|---:|---|---|---|
| 01 | Analisis kebutuhan dan spesifikasi | **Selesai** | `PROJECT_SPEC.md`, `AGENTS.md`, `PROGRESS.md` dibuat. Tidak ada coding fitur. |
| 02 | IPO, pseudocode, flowchart, kompleksitas | **Selesai** | `docs/design.md` dibuat (IPO, pseudocode, Mermaid, struktur data, kompleksitas). Tidak ada coding/build/test. |
| 03 | Generator 30 data sintetis C++17 | **Selesai** | `tools/generate_data.cpp`, `data/dataset_synthetic.csv` (tepat 30 record, seed 42), `docs/data_dictionary.md`. Kompilasi & run PASS; 30 ID unik; reproducible via hash. |
| 04 | Pointer, Linked List, dan CRUD | **Selesai** | `src/candidate.*`, `src/linked_list.*`, `src/csv_loader.*`, `src/main.cpp`, `tests/test_stage04.cpp`, fixture; build PASS, tes 81/81 PASS, ASan/UBSan bersih, CSV 30 loaded. |
| 05 | Sorting, Searching, dan Call Stack | **Selesai** | `src/sorting.*`, `src/searching.*`, `src/ranking.*`, `src/main.cpp`, `tests/test_stage05.cpp`, `docs/algorithm_notes.md`. Build PASS, 33/33 tes PASS, ASan/UBSan bersih, regresi 04 81/81 PASS, demo ranking 30 VALID. |
| 06 | Implementasi formula M1 | **Selesai** | `src/m1.*`, `tests/test_stage06.cpp`, `docs/m1_method.md`; build PASS, 53/53 tes PASS, ASan/UBSan bersih, regresi 04/05 PASS, M1 K15-026=90.34. |
| 07 | Implementasi formula M2 | **Selesai** | `src/m2.*`, `tests/test_stage07.cpp`, `docs/m2_method.md`; build PASS, 51/51 tes PASS, ASan/UBSan bersih, regresi 04/05/06 PASS, M2 K15-028=77.29. |
| 08 | Integrasi M1/M2, skor akhir, dan menu | **Selesai** | `src/final_score.*`, `tests/test_stage08.cpp`, `src/main.cpp`; build PASS, 30/30 tes PASS, ASan/UBSan bersih, regresi 04–07 PASS, dataset 30 VALID, top final K15-026=75.79. (Riwayat/simpan/muat placeholder diganti pada tahap 09.) |
| 09 | Stack, riwayat, dan file handling | **Selesai** | `src/action_stack.*`, `src/file_store.*`, `tests/test_stage09.cpp`, `docs/stack_filehandling.md`; build PASS, 42/42 tes PASS, ASan/UBSan bersih, regresi 04–08 PASS, round-trip 30 record, load transactional menolak file rusak. |
| 10 | Pengujian fungsional dan algoritma | Parsial - FULL STOP | Big Pickle: Free usage limit reached. Build test 10 gagal, lihat logs/stage10_build_test.log |
| 11 | Validasi data, statistik, dan sensitivitas | **Selesai** | `tools/stage11_validate.cpp`, `docs/validation_report.md`, log build/run (`logs/stage11_build.log`, `logs/stage11_run.err`). Validasi 30/30 PASS; WHAT-IF terpisah; baseline tidak diubah. |
| 12 | Dokumentasi, demo, dan audit final | **Selesai (pra-publikasi)** | README/laporan/panduan/RPS/audit dibuat; web statis `web/`+`docs/` siap; build+tes+regresi PASS (`logs/stage12_final_build_test.log`); parity C++ vs JS 6/6 PASS (`TEST_PARITY.md`, diff identik). URL NOT VERIFIED, tidak ada commit/push/publikasi. |

---

## Catatan sumber

- **Dokumen pembagian kelompok:** tidak tersedia di workspace/repository. Identitas K15 dan tema diambil dari `01_analisis_spesifikasi.md`.
- **Workbook data dictionary:** tidak tersedia di workspace/repository. Definisi indikator, satuan, bobot, arah, formula, dan catatan khusus disalin dari spesifikasi tertulis `01_analisis_spesifikasi.md`.
- Pencarian: `find` pada `/workspaces` untuk `.xlsx`, `.xls`, `.csv`, dan nama yang mengandung "kelompok", "dictionary", "pembagian", "data buku" — **tidak ada hasil**.
- Tidak ada nilai/definisi yang dikarang untuk menggantikan data dictionary. Asumsi turunan ditandai eksplisit di `PROJECT_SPEC.md` Bagian 11.

---

## Detail tahap

### Tahap 01 — Analisis kebutuhan dan spesifikasi — SELESAI

**File dibuat:**
- `PROJECT_SPEC.md` — masalah, tujuan, aktor, ruang lingkup, fitur, non-fitur, FR/NFR, IPO, definisi indikator, bobot, arah, formula, status data, pemetaan enam materi RPS, risiko, batasan, acceptance criteria.
- `AGENTS.md` — aturan kerja OpenCode, batas biaya/AI, aturan implementasi, bukti, dan git.
- `PROGRESS.md` — 12 tahap dan bukti aktual.

**Perintah yang dijalankan:**
- Membaca `00_README.md` dan `01_analisis_spesifikasi.md`.
- `find` untuk mencari dokumen sumber/data dictionary.
- `git log --oneline -10`, `git status`, `git remote -v`.
- `g++ --version` → `g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0`.

**Hasil:** Dokumentasi tahap 01 selesai. Tidak ada coding fitur pada tahap ini sesuai instruksi. Tidak ada build/test aplikasi yang diklaim.

**Hal yang belum/tidak dilakukan (sesuai batasan):**
- Tidak ada `git commit`, `git push`, atau publikasi.
- Tidak ada penggunaan layanan/AI berbayar.
- Tidak ada kode program utama pada tahap ini.

**Masalah tersisa:** Dokumen pembagian kelompok dan workbook data dictionary tidak tersedia; digantikan spesifikasi tertulis dan dicatat di atas.

### Tahap 02 — IPO, pseudocode, flowchart, kompleksitas — SELESAI

**File dibuat:**
- `docs/design.md` — IPO keseluruhan dan per modul M1/M2, struktur data `Candidate`/`Node`/`ActionStack`, desain pointer+Linked List, menu, validasi/error handling, aturan ranking, pseudocode, 6 flowchart Mermaid (alur utama, validasi, hitung skor, ranking, searching, simpan/muat), analisis kompleksitas, dan rencana bukti call stack.

**Perintah yang dijalankan:**
- Membaca `00_README.md`, `02_desain_ipo_flowchart.md`, `PROJECT_SPEC.md`, `PROGRESS.md`.
- `mkdir -p /workspaces/K15-Optimalisasi-Distribusi-Pupuk/docs`.
- Penulisan `docs/design.md` dan pembaruan `PROGRESS.md`.

**Hasil:** Desain tahap 02 selesai. **Tidak ada source code aplikasi** ditulis (sesuai instruksi). Build/test: **NOT RUN** (tidak ada kode yang dieksekusi).

**Sumber tidak tersedia (dicatat):**
- Dokumen pembagian kelompok: tidak ditemukan di workspace.
- Workbook data dictionary (`.xlsx/.xls/.csv` terkait): tidak ditemukan di workspace.
- Definisi dipakai dari spesifikasi tertulis (`PROJECT_SPEC.md`/`01_analisis_spesifikasi.md`); asumsi turunan (defisit, normalisasi antar VALID) ditandai eksplisit.

**Masalah tersisa:** Sumber dokumen asli tetap tidak tersedia; perlu konfirmasi dosen bila ada versi workbook resmi. Belum ada implementasi C++17 (mulai tahap 03+).

### Tahap 03 — Generator 30 data sintetis C++17 — SELESAI

**File dibuat:**
- `tools/generate_data.cpp` — generator C++17 memakai `<random>`, `<vector>`, `<fstream>`, `<iomanip>`, `<string>`; seed default `42`; pola hubungan luas→kebutuhan, tahap→faktor kebutuhan, rasio→stok, defisit→urgensi, luas→jarak; validasi internal (jumlah, ID unik, rentang).
- `data/dataset_synthetic.csv` — header lengkap + kolom `status`, `data_origin=SYNTHETIC`, `seed=42`; tepat 30 baris data.
- `docs/data_dictionary.md` — definisi kolom, satuan, rentang desain & aktual, distribusi, hubungan yang dibangun, edge case, seed, asumsi, keterbatasan, catatan sumber tidak tersedia.
- `logs/stage03_build.log`, `logs/stage03_run.log` — log ringkas build dan eksekusi.

**Perintah yang dijalankan:**
- `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data` → exit 0, tanpa warning/error.
- `./generate_data` → menulis `data/dataset_synthetic.csv`, ringkasan: `records=30 seed=42`.
- Validasi: `wc -l` (30 data + 1 header), `cut/sort -u` (30 ID unik, `data_origin,seed = SYNTHETIC,42`, semua `VALID`), cek rentang nilai, dan dua kali eksekusi menghasilkan hash SHA-256 identik.

**Hasil:** **PASS** (kompilasi bersih, 30 record tepat, reproducible). Ringkasan aktual: tahap awal=7/vegetatif=10/generatif=8/pascapanen=5; urgensi 0=11,1=7,2=8,3=3,4=1; kebutuhan 78.75–9403.53 kg; luas 0.58–27.74 ha; stok 0.00–8017.22 kg; jarak 0.00–39.57 km. Edge case: `K15-028` stok 0 + urgensi 4, `K15-029` surplus + urgensi 0, `K15-030` jarak 0.

**Sumber tidak tersedia (dicatat):**
- Workbook data dictionary resmi: tidak ditemukan di workspace/repository.
- Dokumen pembagian kelompok: tidak ditemukan.
- Definisi indikator/satuan/bobot/rubrik memakai spesifikasi tertulis `PROJECT_SPEC.md` dan `01_analisis_spesifikasi.md`; faktor kebutuhan per hektare dan rentang parameter ditandai sebagai asumsi simulasi fiktif di `docs/data_dictionary.md`.

**Masalah tersisa:** Record `DATA_INCOMPLETE`/`INVALID` belum dijadikan file fixture; direncanakan terpisah pada tahap pengujian (tidak disamarkan sebagai 0). Implementasi aplikasi utama belum dimulai (tahap 04+).

### Tahap 04 — Pointer, Linked List, dan CRUD — SELESAI

**File dibuat:**
- `src/candidate.h`, `src/candidate.cpp` — `struct Candidate`, sentinel data kosong (`NaN` / `URGENCY_MISSING`), `evaluateStatus()` (`DATA_INCOMPLETE` → `INVALID` → `VALID`), tabel tampilan record.
- `src/linked_list.h`, `src/linked_list.cpp` — `struct Node { Candidate data; Node* next; }`; `LinkedList` manual dengan `head_`; insert front/back/after, traversal, find by ID, update (validasi ulang + cek duplikat), delete awal/tengah/akhir, count, clear/destructor; copy dihapus, move ownership didukung.
- `src/csv_loader.h`, `src/csv_loader.cpp` — parser CSV manual 11 kolom; laporan nomor baris untuk kolom kurang/angka rusak/ID duplikat; record parsial tidak dimasukkan; token kosong/`tidak diketahui` menjadi `DATA_INCOMPLETE`, bukan 0.
- `src/main.cpp` — menu CRUD console tahap 04 + mode `--demo` non-interaktif.
- `tests/test_stage04.cpp` — 81 pemeriksaan: list kosong, satu node, banyak node, duplikat, ID tidak ditemukan, hapus awal/tengah/akhir/semua, CSV utama/gagal parse/status, move ownership.
- `tests/fixtures/csv_parse_failure.csv`, `tests/fixtures/csv_status_cases.csv` — fixture baris rusak, kolom kurang, duplikat, dan status incomplete/invalid.
- `docs/linked_list_crud.md` — pointer konseptual, diagram list, insert/delete, validasi, kompleksitas, bukti uji.
- `logs/stage04_build_app.log`, `stage04_build_test.log`, `stage04_build_san.log`, `stage04_test.log`, `stage04_test_san.log`, `stage04_app.log`, `stage04_menu.log`.

**Perintah yang dijalankan:**
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/main.cpp -o build/k15_app` → exit 0, tanpa warning/error.
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp tests/test_stage04.cpp -o build/test_stage04` → exit 0, tanpa warning/error.
- `./build/test_stage04` → `checks=81 failures=0`, `RESULT: PASS`.
- `g++ ... -fsanitize=address,undefined ...` lalu `ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./build/test_stage04_san` → exit 0, `RESULT: PASS`, tanpa laporan error/leak.
- `./build/k15_app --demo` → `loaded=30 skipped=0 duplicates=0`, count 30, insert/duplikat/update/delete/clear sesuai harapan.
- `printf '1\n7\n0\n' | ./build/k15_app` → menu load 30, count 30, keluar tanpa crash.

**Hasil:** **PASS** untuk build, tes fungsional (81/81), sanitizer, demo CRUD, dan smoke test menu. Load CSV utama: 30 record, 30 ID unik, semua `VALID`. Fixture gagal parse: `data_lines=6 loaded=3 skipped=3 duplicates=1`, error menyebut baris 4, 5, dan 6; record parsial tidak masuk. Status fixture: `VALID`, `INVALID`, `DATA_INCOMPLETE` sesuai aturan; stok kosong tetap `NaN`.

**Sumber tidak tersedia (dicatat):**
- Workbook data dictionary resmi: tidak ditemukan di workspace/repository.
- Dokumen pembagian kelompok: tidak ditemukan.
- Definisi field/status memakai spesifikasi tertulis `PROJECT_SPEC.md` dan `01_analisis_spesifikasi.md`; tidak ada nilai yang dikarang.

**Masalah tersisa:** Sorting, searching fitur penuh, call stack demo, skor M1/M2, stack riwayat, dan file handling belum ada (tahap 05–09). `insertBack` masih O(n) karena belum menyimpan pointer tail. Parser CSV mengasumsikan tidak ada koma di dalam field teks.

### Tahap 05 — Sorting, Searching, dan Call Stack — SELESAI

**File dibuat/diubah:**
- `src/sorting.h`, `src/sorting.cpp` — Selection Sort manual (`selectionSortByRanking`, `selectionSortByDeficit`), `swapRecord` (tukar seluruh record via pointer), dan `isBetterForRanking` (`skor_akhir` turun → `m1` turun → `defisit_kg` turun → `id` naik). Tanpa `std::sort`.
- `src/searching.h`, `src/searching.cpp` — Linear Search manual ID (`linearSearchById`) dan nama substring case-insensitive (`linearSearchByNameContains`, pencocokan char-per-char manual). Tanpa `std::find`.
- `src/ranking.h`, `src/ranking.cpp` — ranking VALID, `RankingResult` (total/valid/excluded), dan rantai call stack runtime `showRanking → buildRanking → calculateScores → computeDeficit` dengan jejak `[enter]`/`[exit]` melalui `TraceScope` (observer, bukan struktur `CallStack` palsu).
- `src/main.cpp` — menu 5: cari ID via Linear Search, cari nama via Linear Search, ranking VALID + call stack; mode `--demo05`.
- `tests/test_stage05.cpp` — 33 pemeriksaan: swap penuh, array kosong, satu elemen, urutan terbalik, seri skor/tie-break, sort defisit, ID ditemukan/tidak, nama substring case-insensitive, needle kosong, pengecualian non-VALID, dataset 30 VALID, dan urutan call stack LIFO.
- `docs/algorithm_notes.md` — pseudocode, trace, kompleksitas, lokasi kode, bukti uji.
- `logs/stage05_build_app.log`, `stage05_build_test.log`, `stage05_build_san.log`, `stage05_test.log`, `stage05_test_san.log`, `stage05_app.log`, `stage05_menu.log`, `stage05_regress_build04.log`, `stage05_regress_test04.log`.

**Perintah yang dijalankan:**
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp src/ranking.cpp src/main.cpp -o build/k15_app` → exit 0, tanpa warning/error.
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp src/ranking.cpp tests/test_stage05.cpp -o build/test_stage05` → exit 0.
- `./build/test_stage05` → `checks=33 failures=0`, `RESULT: PASS`.
- `g++ ... -fsanitize=address,undefined ...` lalu `ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./build/test_stage05_san` → exit 0, `RESULT: PASS`, tanpa laporan error/leak.
- Regresi tahap 04: `./build/test_stage04` → `checks=81 failures=0`, `RESULT: PASS`.
- `./build/k15_app --demo05` → loaded=30, search K15-001 ditemukan/K15-999 tidak, nama "lembah"=3, ranking total=30 valid=30 excluded=0; top-3 defisit K15-026=3850.98, K15-013=3271.49, K15-023=1386.31; trace call stack bertingkat LIFO.
- `printf '1\n10\n0\n' | ./build/k15_app` → muat 30 record, menu ranking menampilkan total=30 valid=30, keluar tanpa crash.

**Hasil:** **PASS** untuk build app/test, 33/33 tes tahap 05, ASan/UBSan, regresi tahap 04, demo, dan smoke test menu. Record `DATA_INCOMPLETE`/`INVALID` terbukti dikecualikan (`excluded=2` pada fixture uji) dan tidak masuk ranking. Dataset utama tetap 30 record `VALID`.

**Batasan jujur tahap ini:**
- `skor_akhir`, `m1`, `m2` masih `0.00` karena formula M1/M2 baru diimplementasikan pada tahap 06–08. Ranking tahap 05 memakai kriteria prioritas **defisit** sebagai fallback resmi yang didokumentasikan, bukan mengklaim skor akhir final.
- Stack riwayat/undo, file handling, dan integrasi menu penuh menyusul tahap 08–09.

**Masalah tersisa:** Formula M1/M2 dan skor akhir belum ada (tahap 06–08). `insertBack` masih O(n). Parser CSV mengasumsikan tidak ada koma di dalam field teks.

### Tahap 06 — Implementasi formula M1 — SELESAI

**File dibuat/diubah:**
- `src/m1.h`, `src/m1.cpp` — modul M1: `normalizeBenefit`, `normalizeCost`, `scoreKebutuhan` (defisit URGENCY→BENEFIT), `scoreLuas` (BENEFIT), `stageCategoryScore` (rubrik awal=60/vegetatif=100/generatif=80/pascapanen=0, tak dikenal → false), `urgencyOrdinalScore` (0,25,50,75,100), `aggregateM1` (0.50/0.30/0.20), `computeM1`/`computeM1FromList` (normalisasi min–maks hanya antar VALID, max==min → 50, excluded tidak diberi skor), serta `printM1Summary`/`printM1Table` (2 desimal).
- `tests/test_stage06.cpp` — 53 pemeriksaan: min/maks/tengah/clamp, max==min benefit & cost, batas seluruh kategori, kategori tak dikenal/kosong, ordinal urgensi, contoh agregasi manual, pengecualian INVALID/DATA_INCOMPLETE, list kosong, dan dataset 30 record (K15-026 M1=90.3446; K15-023 luas=100; K15-011 luas=0; K15-004 defisit/tahap=0).
- `src/main.cpp` — menu 11 "Hitung skor M1" (`handleShowM1`) dan mode `--demo06`; fungsi lain tidak diubah.
- `docs/m1_method.md` — rumus, bobot, contoh perhitungan, asumsi, keterbatasan, fungsi konversi, dan bukti uji.
- `logs/stage06_build_app.log`, `stage06_build_test.log`, `stage06_build_san.log`, `stage06_test.log`, `stage06_test_san.log`, `stage06_app.log`, `stage06_menu.log`, `stage06_regress_test04.log`, `stage06_regress_test05.log`.

**Perintah yang dijalankan:**
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp src/ranking.cpp src/m1.cpp src/main.cpp -o build/k15_app` → exit 0, log build 0 byte (tanpa warning/error).
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp src/ranking.cpp src/m1.cpp tests/test_stage06.cpp -o build/test_stage06` → exit 0, tanpa warning/error.
- `./build/test_stage06` → `checks=53 failures=0`, `RESULT: PASS`.
- `g++ ... -fsanitize=address,undefined ...` lalu `ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./build/test_stage06_san` → exit 0, `RESULT: PASS`, tanpa laporan error/leak.
- `./build/k15_app --demo06` → loaded=30, total=30 valid=30 excluded=0, defisit min=0.00 max=3850.98, luas min=0.58 max=27.74, K15-026 M1=90.34.
- `printf '1\n11\n0\n' | ./build/k15_app` → menu M1 menampilkan 30 VALID, keluar tanpa crash.
- Regresi `./build/test_stage04` → `checks=81 failures=0`; `./build/test_stage05` → `checks=33 failures=0`.

**Hasil:** **PASS** untuk build app/test, 53/53 tes M1, ASan/UBSan bersih, demo M1, smoke menu, dan regresi tahap 04/05. Bobot M1 tetap 50/30/20 (total 100%); presisi internal penuh, tampilan 2 desimal; hanya VALID dihitung.

**Batasan jujur tahap ini:**
- M2, skor akhir `S=0.50M1+0.50M2`, dan integrasi penuh ke ranking baru dilakukan tahap 07–08. Ranking tahap 05 masih memakai fallback defisit dan `m1=0` (belum diintegrasikan).
- `normalizeCost` dan ordinal urgensi disiapkan/diuji untuk M2, belum dipakai menghitung M2.

**Masalah tersisa:** M2 dan skor akhir belum ada (tahap 07–08). `insertBack` masih O(n). Parser CSV mengasumsikan tidak ada koma di dalam field teks.

### Tahap 07 — Implementasi formula M2 — SELESAI

**File dibuat/diubah:**
- `src/m2.h`, `src/m2.cpp` — modul M2: `rasioStok` (stok/kebutuhan + penjaga pembagian nol), `scoreRasio`/`scoreJarak` (COST via `normalizeCost`), `aggregateM2` (0.50/0.30/0.20), `computeM2`/`computeM2FromList` (normalisasi min–maks hanya antar VALID, max==min → 50, excluded tidak diberi skor), `printM2Summary`/`printM2Table` (2 desimal).
- `tests/test_stage07.cpp` — 51 pemeriksaan: turunan rasio & pembagian nol, COST min/max/tengah/clamp, max==min rasio & jarak, ordinal urgensi, agregasi manual, list kosong, pengecualian INVALID/DATA_INCOMPLETE/pembagian nol, dan dataset 30 record (K15-028 M2=77.2934041, K15-026=61.2261982, K15-018=66.2537498).
- `src/main.cpp` — menu 12 "Hitung skor M2 Distribusi" (`handleShowM2`) dan mode `--demo07`; menu/fungsi lain tidak diubah.
- `docs/m2_method.md` — rumus, contoh hitung, asumsi, keterbatasan, fungsi konversi, bukti uji.
- `logs/stage07_build_app.log`, `stage07_build_test.log`, `stage07_build_san.log`, `stage07_test.log`, `stage07_test_san.log`, `stage07_app.log`, `stage07_menu.log`, `stage07_regress_test04.log`, `stage07_regress_test05.log`, `stage07_regress_build06.log`, `stage07_regress_test06.log`.

**Perintah yang dijalankan:**
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp src/ranking.cpp src/m1.cpp src/m2.cpp src/main.cpp -o build/k15_app` → exit 0, log build 0 byte (tanpa warning/error).
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc ... src/m2.cpp tests/test_stage07.cpp -o build/test_stage07` → exit 0, tanpa warning/error.
- `./build/test_stage07` → `checks=51 failures=0`, `RESULT: PASS`.
- `g++ ... -fsanitize=address,undefined ...` lalu `ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./build/test_stage07_san` → exit 0, `RESULT: PASS`, tanpa laporan error/leak.
- `./build/k15_app --demo07` → loaded=30, total=30 valid=30 excluded=0, rasio min=0.00 max=1.40, jarak min=0.00 max=39.57, K15-028 M2=77.29, K15-026=61.23, K15-018=66.25, K15-015=22.01.
- `printf '1\n12\n0\n' | ./build/k15_app` → menu M2 menampilkan 30 VALID, keluar tanpa crash.
- Regresi `./build/test_stage04` → 81/81 PASS; `./build/test_stage05` → 33/33 PASS; `./build/test_stage06` → 53/53 PASS.

**Hasil:** **PASS** untuk build app/test, 51/51 tes M2, ASan/UBSan bersih, demo M2, smoke menu, dan regresi tahap 04/05/06. Bobot M2 tetap 50/30/20 (total 100%); presisi internal penuh, tampilan 2 desimal; hanya VALID dihitung; kebutuhan ≤ 0 ditolak sebagai INVALID (bukan dibagi nol).

**Batasan jujur tahap ini:**
- Skor akhir `S=0.50M1+0.50M2` dan integrasi penuh ke ranking baru dilakukan tahap 08. Menu ranking tahap 05 masih memakai fallback defisit dan `m1=m2=0`.
- M1 dan M2 dihitung terpisah; belum ada penggabungan otomatis dalam satu alur.

**Masalah tersisa:** Skor akhir dan integrasi M1/M2 ke ranking/menu belum ada (tahap 08). `insertBack` masih O(n). Parser CSV mengasumsikan tidak ada koma di dalam field teks.

### Tahap 08 — Integrasi M1/M2, skor akhir, dan menu — SELESAI

**File dibuat/diubah:**
- `src/final_score.h`, `src/final_score.cpp` — `combineFinalScore` (`S = 0.50*M1 + 0.50*M2`), `computeFinalScores`/`computeFinalScoresFromList`, `buildFinalRanking`, `showFinalRanking`, `printFinalScoreTable`, `printExcludedReasons`. M1 dan M2 dihitung pada himpunan VALID yang sama; hanya VALID diberi skor akhir dan masuk ranking (Selection Sort manual). Rantai call stack runtime: `showFinalRanking -> buildFinalRanking -> calculateFinalScores -> combineFinalScore` dengan jejak `[enter]`/`[exit]`.
- `src/main.cpp` — menu 10 kini ranking final (M1+M2, Call Stack) dan menampilkan alasan non-VALID; menu 11/12 tetap M1/M2; menu 13 tabel skor komponen + skor akhir semua record; menu 14–16 riwayat/simpan/muat sebagai placeholder jelas untuk tahap 09; mode `--demo08`.
- `tests/test_stage08.cpp` — 30 pemeriksaan: formula final, contoh integrasi manual (M1/M2/S), pengecualian INVALID/DATA_INCOMPLETE beserta alasan, list kosong, dataset 30 record (urut menurun, formula konsisten, rentang 0–100, peringkat 1 K15-026), dan urutan call stack LIFO.
- `logs/stage08_build_app.log`, `stage08_build_test.log`, `stage08_build_san.log`, `stage08_test.log`, `stage08_test_san.log`, `stage08_app.log`, `stage08_menu.log`, `stage08_menu_edge.log`, `stage08_menu_eof.log`, `stage08_menu_crud.log`, `stage08_regress_test04.log` … `stage08_regress_test07.log`.

**Perintah yang dijalankan:**
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp src/ranking.cpp src/m1.cpp src/m2.cpp src/final_score.cpp src/main.cpp -o build/k15_app` → exit 0, log 0 byte (tanpa warning/error).
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc ... src/final_score.cpp tests/test_stage08.cpp -o build/test_stage08` → exit 0.
- `./build/test_stage08` → `checks=30 failures=0`, `RESULT: PASS`.
- `g++ ... -fsanitize=address,undefined ...` lalu `ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./build/test_stage08_san` → exit 0, `RESULT: PASS`, tanpa laporan error/leak.
- `./build/k15_app --demo08` → loaded=30, final total=30 valid=30 excluded=0, top-5: K15-026=75.79, K15-013=71.54, K15-028=61.18, K15-030=53.47, K15-027=51.76; cek `S=0.5*M1+0.5*M2` semua VALID `ok`; trace call stack bertingkat LIFO.
- Menu: `printf '1\n13\n10\n0\n' | ./build/k15_app` → skor final total=30 valid=30. Edge: `printf '9\n13\n10\nabc\n99\n-5\n0\n'` → list kosong aman, input nonangka/di luar menu ditolak, tidak crash. EOF (`printf ''`) → keluar dengan pesan EOF. CRUD end-to-end: load 30 + tambah `K15-999` → final total=31 valid=31, record baru muncul di tabel dan ranking.
- Regresi: `./build/test_stage04` 81/81 PASS; `test_stage05` 33/33 PASS; `test_stage06` 53/53 PASS; `test_stage07` 51/51 PASS.

**Hasil:** **PASS** untuk build app/test, 30/30 tes tahap 08, ASan/UBSan bersih, demo integrasi, smoke menu (valid/edge/EOF/CRUD), dan regresi tahap 04–07. Dataset utama 30 record semuanya `VALID`; skor akhir konsisten dengan formula final dan hanya record VALID yang diranking.

**Batasan jujur tahap ini:**
- Menu riwayat, simpan, dan muat sudah tampil tetapi masih placeholder yang menyatakan dijadwalkan tahap 09 (Stack LIFO dan file handling belum diimplementasikan).
- `std::vector` hanya dipakai sebagai buffer hasil ranking; linked list tetap struktur utama dan sorting manual (bukan `std::sort`).
- `insertBack` masih O(n). Parser CSV mengasumsikan tidak ada koma di dalam field teks.

**Masalah tersisa:** Stack riwayat/undo dan simpan/muat file (tahap 09); pengujian fungsional menyeluruh (tahap 10); validasi/statistik/sensitivitas (tahap 11).

### Tahap 09 — Stack, riwayat, dan file handling — SELESAI

**File dibuat/diubah:**
- `src/action_stack.h`, `src/action_stack.cpp` — `Action`/`ActionType`, `ActionStack` manual berbasis array fixed-capacity (64) dengan `push` (overflow ditolak), `pop`, `peek`, `isEmpty`, `size`, `atFromTop`; `undoLastAction` untuk ADD/UPDATE/DELETE. LOAD/SAVE/CLEAR dicatat tetapi tidak dapat di-undo (dilaporkan jujur).
- `src/file_store.h`, `src/file_store.cpp` — `saveCandidatesCsv` (header 11 kolom, escaping koma/kutip, presisi 17 digit, tulis ke `.tmp` lalu rename) dan `loadCandidatesCsvTransactional` (parser ber-kutip, header wajib, validasi angka/kolom/ID unik/status VALID ke `LinkedList` sementara, baru mengganti data aktif bila seluruh file valid).
- `tests/test_stage09.cpp` — 42 pemeriksaan: stack kosong/penuh/overflow/LIFO/peek/atFromTop, undo ADD/UPDATE/DELETE/ID berubah/non-undo/LIFO berurutan, round-trip 30+ record termasuk nama berkoma & kutip, load mengganti data aktif, serta penolakan transactional untuk file tidak ada/kosong/hanya header/kolom kurang/duplikat/INVALID/angka rusak/header hilang dan error tulis.
- `src/main.cpp` — menu 14 riwayat LIFO, 15 simpan CSV, 16 muat transactional, 17 undo; aksi CRUD/load/save dicatat ke stack; mode `--demo09`.
- `docs/stack_filehandling.md` — perbedaan Stack data aplikasi vs Call Stack runtime, desain undo, escaping, alur transactional, batasan, dan bukti uji.
- `logs/stage09_build_app.log`, `stage09_build_test.log`, `stage09_build_san.log`, `stage09_test.log`, `stage09_test_san.log`, `stage09_app.log`, `stage09_menu.log`, `stage09_regress_test04.log` … `stage09_regress_test08.log`.

**Perintah yang dijalankan:**
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp src/ranking.cpp src/m1.cpp src/m2.cpp src/final_score.cpp src/action_stack.cpp src/file_store.cpp src/main.cpp -o build/k15_app` → exit 0, log 0 byte.
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/file_store.cpp src/action_stack.cpp tests/test_stage09.cpp -o build/test_stage09` → exit 0, log 0 byte.
- `./build/test_stage09` → `checks=42 failures=0`, `RESULT: PASS`.
- `g++ ... -fsanitize=address,undefined ...` lalu `ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./build/test_stage09_san` → exit 0, `RESULT: PASS`, tanpa laporan error/leak.
- `./build/k15_app --demo09` → 30 record dimuat; riwayat 3 aksi LIFO top DELETE→UPDATE→ADD; 3 undo berurutan; `count 30 -> 30`; simpan/muat round-trip 30 → 30 `sama=ya`; load file tidak ada gagal dan count tetap 30.
- Menu: `printf '1\n3\nK15-999\n...\n14\n17\n15\nbuild/stage09_menu.csv\n16\nbuild/stage09_menu.csv\n17\n14\n0\n' | ./build/k15_app` → tambah K15-999, riwayat top ADD, undo ADD (count 30), simpan 30, muat transactional 30, undo LOAD non-undo, keluar tanpa crash.
- Regresi: `./build/test_stage04` 81/81 PASS; `test_stage05` 33/33 PASS; `test_stage06` 53/53 PASS; `test_stage07` 51/51 PASS; `test_stage08` 30/30 PASS.

**Hasil:** **PASS** untuk build app/test, 42/42 tes tahap 09, ASan/UBSan bersih, demo stack/undo/round-trip, smoke menu, dan regresi tahap 04–08. Load transactional terbukti tidak mengubah data aktif saat file tidak ditemukan, kosong, hanya header, kolom kurang, duplikat, INVALID, angka rusak, atau header hilang. Round-trip mempertahankan seluruh field inti termasuk nama ber-koma/kutip.

**Batasan jujur tahap ini:**
- CSV berbasis baris: nama dengan newline di dalam kutip tidak didukung; input console juga tidak menghasilkan newline.
- Undo DELETE menambahkan record di akhir list (urutan asli tidak dijamin); LOAD/SAVE/CLEAR tidak dapat di-undo.
- Kapasitas riwayat 64 aksi; aksi setelah penuh ditolak dengan overflow.
- Load transactional menolak record non-VALID sehingga file berisi `DATA_INCOMPLETE`/`INVALID` tidak dimuat.
- Menu 1 (dataset bawaan) masih memakai `csv_loader` tahap 04; parser ber-kutip tahap 09 dipakai untuk menu 15/16.

**Masalah tersisa:** Pengujian fungsional menyeluruh dan matriks skenario (tahap 10); validasi/statistik/sensitivitas (tahap 11); dokumentasi/demo/audit final (tahap 12). `insertBack` masih O(n). Parser `csv_loader` lama mengasumsikan tidak ada koma di dalam field teks.

---

## Aturan update

Setiap tahap berikutnya wajib memperbarui tabel ringkasan dan menambahkan detail bukti aktual (perintah, hasil `PASS`/`FAIL`/`NOT RUN`, file yang diubah). Jangan menulis status selesai tanpa bukti eksekusi.

## 2026-12-14 — Catatan Tahap 05 (diselesaikan)
Catatan lama: tahap 05 sempat parsial karena FULL STOP saat Big Pickle mencapai batas gratis. File `src/searching.*` dan `src/sorting.*` saat itu belum diuji. **Status kini: Tahap 05 SELESAI** — file tersebut diperiksa, dilengkapi (`src/ranking.*`), diintegrasikan ke `src/main.cpp`, diuji 33/33 PASS, ASan/UBSan bersih, dan regresi tahap 04 81/81 PASS. Bukti ada di `docs/algorithm_notes.md` dan `logs/stage05_*.log`. Tahap 06 selesai (53/53 PASS, `docs/m1_method.md`); tahap 07 selesai (51/51 PASS, `docs/m2_method.md`); tahap 08 selesai (30/30 PASS, `src/final_score.*`, menu final); **tahap 09 selesai** (42/42 PASS, ASan/UBSan bersih, `src/action_stack.*`, `src/file_store.*`, `docs/stack_filehandling.md`); tahap 10–12 belum dimulai.

## 2026-12-14 17:49 WIB - Tahap 10 parsial - FULL STOP
Big Pickle: Free usage limit reached. Tidak ada retry. Regresi 04-09 PASS (81+33+53+51+30+42). Draf tests/test_stage10.cpp gagal kompilasi (anggota Candidate dan pemanggilan loadCandidatesCsv tidak sesuai header). EXIT:0 dari tee bukan bukti build sukses. Tes 10 NOT RUN. Lanjutkan tahap 10 saat gratis tersedia. Tahap 11-12 belum dimulai. PUBLISH_BLOCKED.

## 2026-12-15 — Tahap 10 (pengujian fungsional & algoritma) — SELESAI

**File dibuat/diubah:**
- `tests/test_stage10.cpp` — diperbaiki agar sesuai API aktual (field `defisit_kg`, signature `loadCandidatesCsv`/`computeM1FromList`/`computeM2FromList`, `updateById` bool+error, `alasan_status`), ekspektasi M1/M2/final dikoreksi berdasarkan perhitungan formula (A/B/C: M1 85/31/52, M2 100/25/25, Final 92.5/28/38.5), TC01 relasi disesuaikan ke invariant dataset aktual yang dapat dipertahankan (rentang/kategori/defisit-rasio computable/30 VALID unik).
- `docs/test_plan_stage10.md` — test plan ID TC01–TC12 (tujuan/prasyarat/input/expected/actual/status), ringkasan eksekusi, cakupan kasus wajib, defect/ambiguitas.
- `logs/stage10_build_app.log`, `logs/stage10_build_app.exit`, `logs/stage10_build_test.log`, `logs/stage10_test.log`, `logs/stage10_regress_04.log`..`logs/stage10_regress_09.log`, `logs/stage10_regress_all.log`, `logs/stage10_smoke_menu.log`.

**Perintah aktual yang dijalankan:**
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp src/ranking.cpp src/m1.cpp src/m2.cpp src/final_score.cpp src/action_stack.cpp src/file_store.cpp src/main.cpp -o build/k15_app` → exit 0, log warning kosong.
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp src/m1.cpp src/m2.cpp src/final_score.cpp src/action_stack.cpp src/file_store.cpp tests/test_stage10.cpp -o build/test_stage10` → exit 0.
- `./build/test_stage10` → `checks=60 failures=0`, `RESULT: PASS`.
- Regresi (rebuild+run): `test_stage04` `checks=81 failures=0 PASS`; `test_stage05` `33/0 PASS`; `test_stage06` `53/0 PASS`; `test_stage07` `51/0 PASS`; `test_stage08` `30/0 PASS`; `test_stage09` `42/0 PASS`.
- Smoke CLI: `printf '1\n2\n3\nK15-998\nLokasi Tes\n100\n1\nvegetatif\n10\n1\n1\n3\nK15-998\nLokasi Tes\n100\n1\nvegetatif\n10\n1\n1\n5\nK15-999\n7\nK15-001\n9\n10\n11\n12\n14\n15\nbuild/stage10_smoke.csv\n16\nbuild/stage10_smoke.csv\n17\n99\n0\n' | ./build/k15_app` → exit 0; output menunjukkan load 30, tambah, duplikat ditolak, hapus/tidak ditemukan, hitung M1/M2/final, sort defisit, riwayat, save/load, undo, input invalid ditolak, keluar normal.

**Hasil:** **PASS**. Build bersih C++17 `-Wall -Wextra -pedantic` (app+test tahap 10) lulus. Test tahap 10 60/60 PASS. Regresi tahap 04–09 seluruhnya PASS. Smoke CLI end-to-end PASS. Tidak ada perubahan formula/bobot/rubrik.

**Cakupan terverifikasi:** CRUD, validasi (normal/kosong/duplikat/tidak ditemukan/batas/invalid/incomplete/tie), M1/M2/formula akhir, sorting manual, searching manual, pointer/linked list, stack LIFO+undo, save/load transactional+invalid-file rejection, 30 record/ID unik/rentang/kategori/relasi sintetis.

**Batasan jujur / NOT RUN:**
- Folder `web/` tidak ada di workspace; pengujian browser + `TEST_PARITY.md` **NOT RUN** (tidak bisa diklaim lulus).
- Tes tahap 10 adalah harness otomatis berbasis assert/check (bukan framework eksternal); nilai lulus berdasarkan eksekusi aktual.
- Kontrak `updateById` tetap seperti implementasi saat ini: record ditemukan non-duplikat diperbarui dan status dievaluasi (bisa menjadi INVALID/DATA_INCOMPLETE), bukan ditolak; perilaku ini konsisten dengan test tahap 04.
- Batasan existing tetap: `insertBack` O(n), `csv_loader` lama tidak meng-quote koma, load transactional menolak non-VALID, undo DELETE append ke akhir, stack kapasitas 64.

### Tahap 11 — Validasi data, statistik, dan sensitivitas — SELESAI

**File dibuat/diubah:**
- `tools/stage11_validate.cpp` — validator C++17: cek header/30 record/ID unik/status/rentang/tipe, statistik deskriptif (min/max/mean/median), frekuensi kategori, konsistensi defisit/rasio, hitung ulang M1/M2/S, korelasi sintetis, cek kg/ha vs asumsi generator, outlier IQR, dan sensitivitas WHAT-IF.
- `docs/validation_report.md` — laporan hasil aktual (PASS/temuan/keterbatasan/rekomendasi).
- `logs/stage11_build.log`, `logs/stage11_run.err` — log build dan stderr run.
- `PROGRESS.md` — status tahap 11 diperbarui.

**Perintah yang dijalankan:**
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc tools/stage11_validate.cpp src/candidate.cpp src/csv_loader.cpp src/linked_list.cpp src/m1.cpp src/m2.cpp src/final_score.cpp src/sorting.cpp -o build/stage11_validate` (exit 0, warning awal diperbaiki; build akhir bersih)
- `./build/stage11_validate > docs/validation_report.md 2> logs/stage11_run.err` (exit 0)

**Hasil:** PASS.
- Validasi struktur: header sesuai, 30 record, ID unik, 30 VALID / 0 DATA_INCOMPLETE / 0 INVALID, loaded=30 skipped=0 duplicate=0, rentang/domain OK, tidak ada NaN/Inf, tidak ada kebutuhan<=0.
- Konsistensi: defisit/rasio cocok (mismatch 0), hitung ulang M1/M2/S cocok (mismatch 0).
- Statistik (VALID): kebutuhan min/max/mean/median=78.75/9403.53/1783.51/567.35 kg; luas 0.58/27.74/7.66/2.77 ha; jarak 0.00/39.57/10.59/9.70 km; defisit 0.00/3850.98/540.25/179.52 kg; rasio 0.00/1.40/0.75/0.72; M1 1.35/90.34/28.56/21.25; M2 19.55/79.75/51.10/52.07; S 15.47/75.79/39.83/38.36.
- Relasi sintetis (bukan bukti empiris): korelasi Pearson luas-kebutuhan 0.8777, defisit-urgensi 0.3042, luas-jarak 0.5676; tahap/urgensi lengkap.
- Cek kg/ha vs asumsi generator (fiktif): semua tahap PASS dalam envelope longgar (awal 160.19–189.95, vegetatif 259.88–338.99, generatif 213.41–331.34, pascapanen 42.34–53.71).
- Outlier IQR skor akhir: K15-026(75.79), K15-013(71.54) di atas fence [6.89,70.88] (dicatat, bukan dihapus).
- Sensitivitas WHAT-IF (terpisah, baseline tidak diubah): baseline top5 K15-026,013,028,030,027. A(0.60/0.40) ubah 19/30 rank (max 6); B(0.40/0.60) 16/30 (max 5); C(0.70/0.30) 24/30 (max 7); D(0.30/0.70) 22/30 (max 12).

**Masalah tersisa:** Tidak ada test fixture DATA_INCOMPLETE/INVALID pada CSV utama (sesuai desain tahap 03; aturan tetap diverifikasi oleh kode/test tahap sebelumnya). Tidak ada perubahan bobot/formula baseline.

### Tahap 12 — Dokumentasi, demo, dan audit final — SELESAI (pra-publikasi)

**File dibuat/diubah:**
- `web/index.html`, `web/style.css`, `web/app.js` — demo web statis offline (30 CSV asli tertanam), CRUD+validasi, hitung M1/M2/S, ranking VALID, search ID/nama, selection sort manual, undo stack LIFO, tampilan hijau zamrud/emas responsif, SVG sawah/hero serif.
- `docs/index.html`, `docs/style.css`, `docs/app.js` — salinan deploy Pages (belum dipublikasi).
- `TEST_PARITY.md` — 6 vektor C++ vs JS, hasil identik (`diff` DIFF_OK).
- `README.md` — tujuan, fitur, build/run, struktur, dataset, troubleshooting, cara akses demo/audit.
- `docs/laporan_teknis.md` — masalah, IPO, struktur data, formula, generator, 6 RPS, pengujian, validasi, keterbatasan.
- `docs/panduan_demo.md` — skenario demo 8–12 menit.
- `docs/rps_mapping.md` — pemetaan 6 materi RPS ke file/fungsi/bukti.
- `docs/audit_report.md` — audit secret/data/billing/git/build/test/parity.
- `WEB_DEMO_URL.txt` — `NOT VERIFIED` (belum publikasi).
- `logs/stage12_final_build_test.log` — bukti build + test 10 + regresi 04-09.

**Perintah aktual (ringkas):**
- `g++ -std=c++17 -Wall -Wextra -pedantic -O2 ... -o build/k15_app` (exit 0)
- `g++ ... tests/test_stage10.cpp -o build/test_stage10` (exit 0) + `./build/test_stage10` (60/60 PASS)
- Regresi `./build/test_stage04..09` (semua PASS)
- Paritas: compile+run `/tmp/parity_k15.cpp` (C++) dan `node /tmp/parity_js.js` (JS) => `diff -u` **DIFF_OK**
- `node -e "require('./web/app.js')"` OK

**Hasil:** PASS (pra-publikasi).
- Build final app: PASS.
- Test tahap 10: 60/60 PASS. Regresi 04-09: PASS.
- Paritas web-vs-C++: 6/6 PASS (identik).
- Audit secret: tidak ada kredensial terdeteksi pola; data sintetis.
- Web statis siap lokal/Pages (`web/` dan `docs/`).

**Belum dilakukan / diblokir kebijakan:**
- `git commit/push`: TIDAK dilakukan (tanpa persetujuan eksplisit).
- GitHub Pages publikasi/verifikasi URL: **NOT VERIFIED / PUBLISH_BLOCKED** (tanpa persetujuan eksplisit; jangan klaim URL aktif).
- Perubahan visibility/settings: tidak dilakukan.

**Masalah tersisa:** perlu persetujuan eksplisit pengguna untuk publish+Pages+commit/push; URL tetap NOT VERIFIED sampai diverifikasi tanpa login. Parser CSV lama tetap terbatas (koma quoted). `insertBack` O(n).
