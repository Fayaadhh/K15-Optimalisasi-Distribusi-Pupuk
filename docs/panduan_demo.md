# Panduan Demo (8–12 Menit) — K15 Optimalisasi Distribusi Pupuk

## Persiapan (sebelum demo)
- Buka Codespaces di root repo.
- Pastikan `data/dataset_synthetic.csv` ada (30 record).
- Terminal siap di `/workspaces/K15-lanjutan`.

## Menit 0–1: Konteks singkat
- Jelaskan masalah: prioritas distribusi pupuk (simulasi UAS, data fiktif).
- Sebut formula: `S = 0.50*M1 + 0.50*M2`, hanya VALID yang masuk ranking.

## Menit 1–2: Build C++17
```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp src/ranking.cpp src/m1.cpp src/m2.cpp src/final_score.cpp src/action_stack.cpp src/file_store.cpp src/main.cpp -o build/k15_app
./build/k15_app
```
Tunjukkan build berhasil (tanpa error).

## Menit 2–3: Load & tampilkan 30 data
- Pilih menu `1` (muat CSV) lalu `2` (tampilkan semua).
- Tunjukkan 30 record, status VALID, field utama.

## Menit 3–4: CRUD + validasi
- Menu `3` tambah record contoh (ID baru). Tunjukkan masuk list.
- Menu `4` ubah record (atau ubah jadi nilai invalid, mis. jarak -1) lalu tampilkan status menjadi `INVALID` + alasan.
- Menu `5` hapus record.
- Tekankan: `DATA_INCOMPLETE`/`INVALID` tidak masuk ranking.

## Menit 4–5: Hitung skor & ranking
- Menu `11` hitung M1, menu `12` hitung M2, menu `13` tampilkan komponen+final.
- Menu `10` ranking final VALID. Tunjukkan top (K15-026) dan excluded.

## Menit 5–6: Searching & Sorting
- Menu `6` cari ID `K15-013` (Linear Search). 
- Menu `7` cari nama `pesisir` (Linear Search substring).
- Tunjukkan menu sorting (ranking/defisit) lewat menu 10/13 flow (Selection Sort manual).

## Menit 6–7: Pointer, Linked List, Stack, Call Stack
- Pointer: jelaskan `Node*`, traversal, swap pointer di sorting (`src/sorting.cpp`).
- Linked List: CRUD node manual (`src/linked_list.cpp`).
- Stack: menu `14` tampilkan riwayat, lakukan aksi lalu menu `17` Undo (LIFO).
- Call Stack: menu `10` tunjukkan trace `[enter]/[exit]` `buildFinalRanking -> calculateFinalScores -> combineFinalScore`.

## Menit 7–8: Save/Load
- Menu `15` simpan ke `build/demo_save.csv`.
- Menu `16` muat kembali (transactional). Tunjukkan pesan sukses/gagal validasi.

## Menit 8–9: Bukti test & parity
```bash
./build/test_stage10
```
- Tunjukkan `RESULT: PASS`.
- Buka `TEST_PARITY.md` (6 vektor, diff C++ vs JS identik).

## Menit 9–10: Demo web statis
- Buka `web/index.html` (Live Server/ browser lokal).
- Tunjukkan 30 data, hitung ranking, cari, sort, tambah/edit/hapus, undo, status invalid.
- Tegaskan batas: web statis JS, bukan binary C++; URL GitHub Pages status NOT VERIFIED.

## Penutup
- Sebut keterbatasan dan bukti aktual (log/test/parity).
