# K15 — Optimalisasi Distribusi Pupuk

Simulasi UAS (data sintetis/fiktif) untuk memprioritaskan distribusi pupuk berdasarkan **M1 (Kebutuhan)** dan **M2 (Distribusi)**. Implementasi algoritma utama: **C++17 console**. Demo web statis disediakan untuk tampilan/ujicoba logika (bukan eksekusi binary C++).

## Tujuan
- Menghitung M1, M2, dan skor akhir `S = 0.50*M1 + 0.50*M2` untuk 30 record sintetis.
- Menampilkan ranking prioritas hanya untuk record `VALID`.
- Mendemonstrasikan 6 materi RPS: Sorting manual, Searching manual, Pointer, Linked List manual, Stack LIFO manual, Call Stack.

## Fitur Utama (C++17)
- Muat dataset CSV 30 record (`data/dataset_synthetic.csv`, seed 42).
- CRUD Linked List manual (tambah/ubah/hapus/tampil) + validasi status.
- Pencarian Linear Search manual (ID, nama mengandung).
- Sorting manual Selection Sort (ranking, defisit).
- Perhitungan M1/M2/final, ranking VALID, pengecualian DATA_INCOMPLETE/INVALID.
- Stack LIFO manual untuk riwayat/undo aksi CRUD.
- Simpan/muat CSV (transactional load untuk file).
- Trace call stack runtime (`buildFinalRanking -> calculateFinalScores -> combineFinalScore`).

## Kebutuhan
- `g++` dengan dukungan C++17 (Linux/Codespaces). 
- Tidak ada dependency eksternal/library pihak ketiga.
- Browser modern untuk demo web statis (opsional).

## Build & Run (Codespaces/Linux)
```bash
# build app
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic -O2 \
  src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp \
  src/ranking.cpp src/m1.cpp src/m2.cpp src/final_score.cpp src/action_stack.cpp src/file_store.cpp \
  src/main.cpp -o build/k15_app

# run
./build/k15_app
```

## Menjalankan Tes
```bash
# contoh: test tahap 10
g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc \
  src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/sorting.cpp src/searching.cpp \
  src/m1.cpp src/m2.cpp src/final_score.cpp src/action_stack.cpp src/file_store.cpp \
  tests/test_stage10.cpp -o build/test_stage10
./build/test_stage10
```
Tes tahap lain: `tests/test_stage04.cpp` s.d. `tests/test_stage09.cpp` (kompilasi dengan source yang relevan).

## Struktur Folder
```text
.
├── src/                    # Source C++17 (modular)
├── tests/                  # Test harness per tahap
├── data/dataset_synthetic.csv  # 30 record sintetis (seed 42)
├── docs/                   # Design, data dictionary, method, test plan, validasi, demo guide
├── web/                    # Demo web statis (index.html, style.css, app.js)
├── build/                  # Binary hasil build (lokal)
├── logs/                   # Log build/test ringkas
├── tools/                  # Generator/validator C++
├── README.md
├── TEST_PARITY.md
├── WEB_DEMO_URL.txt
└── PROGRESS.md
```

## Dataset
- File: `data/dataset_synthetic.csv`
- Tepat 30 record, seluruhnya fiktif (`SYNTHETIC`, seed 42).
- Kolom: `id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed`
- Status: `VALID` / `DATA_INCOMPLETE` / `INVALID`. Hanya `VALID` yang dihitung dan masuk ranking.

## Demo Web Statis
- Lokasi source: `web/index.html`, `web/style.css`, `web/app.js` (salinan deploy: `docs/`).
- Fitur: lihat 30 data CSV, tambah/edit/hapus, validasi status, hitung M1/M2/S, ranking VALID, pencarian ID/nama, sorting manual, undo stack LIFO.
- Batas: GitHub Pages hanya meng-host file statis. Browser menjalankan JavaScript, **bukan** binary C++17. Hasil harus dicek paritas terhadap C++ (lihat `TEST_PARITY.md`).

### Cara Akses Dosen
- URL demo: lihat `WEB_DEMO_URL.txt`.
- Status saat ini: **NOT VERIFIED** (belum dipublikasi; tidak ada URL aktif yang diklaim).

### Cara Menjalankan Audit C++17
1. Buka Codespaces/repo.
2. Jalankan perintah build/run di atas.
3. Jalankan test stage dan bandingkan dengan `TEST_PARITY.md`.

## Troubleshooting
- **Build gagal**: pastikan `g++ --version` mendukung C++17 dan perintah dijalankan dari root repo.
- **CSV tidak termuat**: pastikan path `data/dataset_synthetic.csv` ada; cek format header/kolom.
- **Record tidak masuk ranking**: cek status `DATA_INCOMPLETE`/`INVALID` dan alasan di tabel.
- **Undo tidak tersedia**: stack kosong atau aksi non-undo (Load/Save/Clear).
- **Load file gagal**: loader transactional menolak file dengan record non-VALID/duplikat/format rusak; perbaiki file sumber.

## Catatan Etika & Batasan
- Data fiktif untuk simulasi UAS; bukan data nyata.
- Rumus/bobot/rubrik adalah simulasi, **bukan** rekomendasi pemupukan/dosis/ kebijakan nyata.
- Jangan klaim parity/build/test tanpa bukti eksekusi.
