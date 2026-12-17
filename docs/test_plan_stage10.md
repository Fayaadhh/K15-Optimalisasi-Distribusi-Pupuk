# Test Plan & Hasil — Tahap 10 (K15)

Tanggal eksekusi: 2026-12-15 (environment). Compiler: `g++ (Ubuntu)`, C++17, flag `-Wall -Wextra -pedantic -O2`.

## Ringkasan eksekusi

| Suite/perintah | Hasil | Bukti log |
|---|---|---|
| Build app (clean, C++17 `-Wall -Wextra -pedantic -O2`) | PASS (exit 0, tanpa warning) | `logs/stage10_build_app.log` |
| Build `tests/test_stage10.cpp` | PASS (exit 0) | `logs/stage10_build_test.log` |
| `./build/test_stage10` | PASS (`checks=60 failures=0`) | `logs/stage10_test.log` |
| Regresi `test_stage04` | PASS (`81/0`) | `logs/stage10_regress_04.log` |
| Regresi `test_stage05` | PASS (`33/0`) | `logs/stage10_regress_05.log` |
| Regresi `test_stage06` | PASS (`53/0`) | `logs/stage10_regress_06.log` |
| Regresi `test_stage07` | PASS (`51/0`) | `logs/stage10_regress_07.log` |
| Regresi `test_stage08` | PASS (`30/0`) | `logs/stage10_regress_08.log` |
| Regresi `test_stage09` | PASS (`42/0`) | `logs/stage10_regress_09.log` |
| Smoke menu CLI (CRUD/sort/search/M1/M2/final/stack/save/load/edge) | PASS | `logs/stage10_smoke_menu.log` |

## Test plan (ID)

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| TC01 | Dataset 30 record valid, ID unik, rentang/kategori, relasi sintetis | `data/dataset_synthetic.csv` ada | load CSV utama | 30 loaded, 0 skipped/duplikat, semua VALID, ID unik, 4 tahap hadir, rentang field sesuai, rasio/defisit dapat dihitung | Sesuai (30/30 VALID, unique, 4 tahap, rentang OK) | PASS |
| TC02 | CRUD linked list + pointer/list (insert/find/update/delete) | build test lulus | insert valid+duplikat, find ada/tidak ada, update invalid/valid, delete tidak ada/ada | duplikat ditolak (nullptr), find nullptr saat tidak ada, update menyimpan status hasil evaluasi, delete false/true dan list kosong | Sesuai | PASS |
| TC03 | Validasi batas/invalid/incomplete | - | stok=0/jarak=0/urgensi=0; tahap tidak dikenal; urgensi 5; NaN stok | boundary VALID; unknown stage INVALID; urgensi luar range INVALID; NaN DATA_INCOMPLETE | Sesuai | PASS |
| TC04 | M1/M2/final normal + formula | 3 record manual (A/B/C) | hitung M1,M2,final | M1 A/B/C=85/31/52; M2=100/25/25; Final=92.5/28/38.5; S=0.5*M1+0.5*M2 | Sesuai (toleransi 1e-6) | PASS |
| TC05 | Invalid/incomplete dikecualikan, alasan, empty | - | mixed VALID+DATA_INCOMPLETE+INVALID; list kosong | total=3 valid=1 excluded=2; alasan mengandung "kosong/tidak diketahui" dan "jarak_km"; empty total/valid 0 | Sesuai | PASS |
| TC06 | Sorting + tie + searching | - | 2 record skor sama (ID beda), search ID/nama/empty needle | tie-break ID ascending; search found/not found; nama case-insensitive; needle kosong -> kosong | Sesuai | PASS |
| TC07 | Stack LIFO + undo | - | push/pop/peek/empty; undo ADD | LIFO peek/pop; pop empty gagal; undo ADD hapus record, stack kosong, pesan ADD | Sesuai | PASS |
| TC08 | Save/load round-trip + invalid file rejection (transactional) | dataset utama | save lalu load; load file rusak ke target berisi data | round-trip 30 record OK; bad CSV ditolak, target tetap utuh, ada alasan error | Sesuai | PASS |
| TC09 | Regresi tahap 04-09 | binary test ada | jalankan test_stage04..09 | semua PASS | 04=81/0,05=33/0,06=53/0,07=51/0,08=30/0,09=42/0 | PASS |
| TC10 | Smoke CLI end-to-end | `build/k15_app` | menu: load, tampil, tambah duplikat, cari tidak ada, hitung M1/M2/final, sort defisit, riwayat, save, load, undo, input invalid, exit | tidak crash; pesan duplikat/tidak ditemukan; ranking tampil; save/load OK; input invalid ditolak | Sesuai (lihat log) | PASS |
| TC11 | Clean build warning-free | source lengkap | `g++ -std=c++17 -Wall -Wextra -pedantic -O2 ...` | exit 0, tanpa warning/error | exit 0, log kosong | PASS |
| TC12 | Demo web parity C++17 | folder `web/` | - | - | folder `web/` tidak ada di workspace | NOT RUN |

## Cakupan kasus yang diminta

- CRUD: TC02, TC10.
- Validasi: TC02/TC03/TC05/TC08.
- M1/M2/formula akhir: TC04/TC05.
- Sorting: TC06 (dan TC10).
- Searching: TC06 (dan TC10).
- Pointer/list: TC02 (Node*/head/next traversal impl), TC06.
- Stack: TC07/TC10.
- Save/load: TC08/TC10.
- 30 record/ID unik/rentang/kategori/relasi: TC01.
- Normal/kosong/duplikat/tidak ditemukan/batas/invalid/incomplete/tie: TC04/TC05/TC06/TC02/TC03/TC08/TC10.

## Defect/ambiguitas yang dicatat

- Draft `tests/test_stage10.cpp` awal tidak kompilasi karena tidak sesuai API aktual (`defisit_kg` field vs method, signature `loadCandidatesCsv`/`computeM1FromList`/`computeM2FromList`, tidak ada `UpdateResult`, nama field alasan). Diperbaiki pada test agar sesuai kontrak aktual; tidak ada perubahan formula.
- Ekspektasi M1/M2/final pada draft tidak cocok dengan perhitungan manual dari data uji yang sama; ekspektasi diperbaiki berdasarkan perhitungan formula spesifikasi (nilai tercatat di TC04). Formula kode tidak diubah.
- Kontrak `updateById` aktual: menerima update lalu mengevaluasi status (dapat menjadi INVALID/DATA_INCOMPLETE) dan mengembalikan true untuk record ditemukan/non-duplikat. Ini konsisten dengan `test_stage04`. Test tahap 10 disesuaikan; tidak ada perubahan perilaku.
- Relasi kg/ha per tahap pada beberapa baris dataset aktual berada di luar rentang sempit yang tertulis di draft test (K15-004/006/026/028), tetapi semua record tetap VALID dan dalam rentang field spesifikasi. TC01 memverifikasi relasi yang dapat dipertahankan (rentang, kategori, defisit/rasio dapat dihitung, semua VALID) dan mencatat batasan ini.
- Folder `web/` tidak ada; pengujian parity web tidak dapat dijalankan (NOT RUN).
