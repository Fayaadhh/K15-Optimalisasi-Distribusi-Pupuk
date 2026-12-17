# Laporan Teknis — K15 Optimalisasi Distribusi Pupuk

## 1. Masalah
Distribusi pupuk perlu diprioritaskan saat stok terbatas. Lokasi memiliki kebutuhan, luas lahan, tahap pertumbuhan, stok, jarak, dan urgensi yang berbeda sehingga perlu perhitungan yang konsisten, transparan, dan dapat diuji.

## 2. Kebutuhan
- Input: 30 record sintetis CSV (seed 42) + CRUD manual.
- Proses: validasi status, hitung M1/M2, skor akhir, sort, search, undo.
- Output: tabel data, ranking VALID, alasan exclusion, log/bukti uji.
- Batas: C++17 utama, tanpa library eksternal, tanpa layanan berbayar.

## 3. Desain IPO
- Input: CSV/record kandidat (`id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,stok_pupuk_kg,jarak_km,urgensi_level`).
- Process: evaluasi status -> normalisasi min/max antar VALID -> skor indikator -> agregasi M1/M2 -> `S=0.5*M1+0.5*M2` -> Selection Sort ranking -> tampilan.
- Output: ranking final VALID, tabel komponen, status/alasan DATA_INCOMPLETE/INVALID.

Detail IPO/pseudocode/flowchart: `docs/design.md`.

## 4. Struktur Data
- `Candidate` (struct): field input + turunan (defisit, rasio, skor indikator, M1, M2, skor akhir, status, alasan).
- `Node` + `LinkedList` manual (pointer `next`): penyimpanan record dan CRUD.
- `ActionStack` (array fixed 64, LIFO): snapshot aksi CRUD untuk undo.
- `std::vector<Candidate>` sementara untuk perhitungan/ranking (bukan pengganti linked list).

## 5. Formula
### M1 (Kebutuhan) — bobot 50/30/20
- Kebutuhan/defisit (URGENCY/BENEFIT): `100*(defisit-min)/(max-min)`, defisit=`max(kebutuhan-stok,0)`.
- Luas lahan (BENEFIT): `100*(luas-min)/(max-min)`.
- Tahap pertumbuhan (CATEGORY): awal=60, vegetatif=100, generatif=80, pascapanen=0.
- `M1 = 0.50*skor_kebutuhan + 0.30*skor_luas + 0.20*skor_tahap`.

### M2 (Distribusi) — bobot 50/30/20
- Rasio stok/kebutuhan (COST): rasio=`stok/kebutuhan` (kebutuhan<=0 => INVALID), skor `100*(max-rasio)/(max-min)`.
- Jarak (COST): `100*(max-jarak)/(max-min)`.
- Urgensi (URGENCY ordinal 0-4): level*25.
- `M2 = 0.50*skor_rasio + 0.30*skor_jarak + 0.20*skor_urgensi`.

### Final
- `S = 0.50*M1 + 0.50*M2`.
- max==min pada indikator numerik => skor 50.
- Normalisasi min/max pada himpunan record VALID.

## 6. Generator Data
- `tools/generate_data.cpp` (C++17, `<random>`, seed 42) menghasilkan `data/dataset_synthetic.csv`.
- 30 record fiktif, ID unik K15-001..030, distribusi tahap/urgensi terkontrol, nilai turunan (defisit/rasio) konsisten.
- Laporan generator: `docs/data_dictionary.md`.

## 7. Enam Materi RPS (Integrasi)
| Materi | Implementasi | Bukti |
|---|---|---|
| Sorting manual | Selection Sort ranking/defisit + swap pointer | `src/sorting.cpp`, menu 10/13 |
| Searching manual | Linear Search ID/nama substring manual | `src/searching.cpp`, menu 6/7 |
| Pointer | `Node*`, parameter pointer, swap pointer | `src/linked_list.*`, `src/sorting.cpp` |
| Linked List manual | Singly linked list CRUD + traverse | `src/linked_list.*` |
| Stack LIFO manual | Array fixed ActionStack push/pop/peek | `src/action_stack.*`, menu 14/17 |
| Call Stack | `showFinalRanking -> buildFinalRanking -> calculateFinalScores -> combineFinalScore` | `src/final_score.cpp`, menu 10 trace |

## 8. Implementasi
- Modul: `candidate`, `csv_loader/file_store`, `linked_list`, `searching/sorting/ranking`, `m1/m2/final_score`, `action_stack`, `main`.
- Status data: `DATA_INCOMPLETE` (field kosong/sentinel) sebelum `INVALID` (domain/rentang).

## 9. Pengujian
- Build C++17: PASS (`logs/stage12_final_build_test.log`).
- Test tahap 04-10: PASS (81,33,53,51,30,42,60 checks).
- Paritas C++ vs JS: 6 vektor PASS (`TEST_PARITY.md`, `diff` identik).

## 10. Validasi
- Stage 11: struktur CSV 30/30 VALID, hitung ulang M1/M2/S cocok, statistik deskriptif, outlier IQR, sensitivitas WHAT-IF A-D (`docs/validation_report.md`).

## 11. Keterbatasan
- Demo web statis bukan backend/binary C++.
- Parser CSV sederhana (koma dalam field tidak didukung oleh loader lama).
- `insertBack` O(n); stack max 64; undo DELETE menambah ke akhir list.
- Dataset utama berisi 30 VALID (kasus incomplete/invalid diverifikasi via test/skenario).
- URL GitHub Pages belum diverifikasi (NOT VERIFIED).
