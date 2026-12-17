# Laporan Validasi Data, Statistik, dan Sensitivitas — K15

Tanggal eksekusi: 2026-12-15 (environment lokal)
Sumber data: `data/dataset_synthetic.csv` (30 record sintetis, seed 42, fiktif)
Generator: `tools/generate_data.cpp` (C++17, `<random>`, seed 42)
Validator: `tools/stage11_validate.cpp` (C++17, memakai modul `csv_loader/m1/m2/final_score`)

> Catatan: Ini laporan simulasi UAS berbasis data sintetis fiktif. Bukan bukti empiris, bukan rekomendasi agronomi/kebijakan nyata, dan bukan klaim validitas lapangan.

## 1. Hasil validasi data

| Pemeriksaan | Hasil | Bukti |
|---|---|---|
| Header CSV | PASS | `id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed` |
| Jumlah record data | PASS | total=30 (diharapkan 30) |
| ID unik | PASS | duplikat ID=0 |
| Load report parser | PASS | loaded=30, skipped=0, duplicates=0, data_lines=30 |
| Status field | PASS | VALID=30, DATA_INCOMPLETE=0, INVALID=0, status kosong=0 |
| Rentang/domain indikator | PASS | isu=0 |
| Tipe/nilai numerik dapat diparse | PASS | parser CSV menolak token numerik tidak sah; tidak ada baris skipped |
| Konsistensi turunan (defisit/rasio) | PASS | mismatch=0 |
| Konsistensi hitung ulang skor | PASS | mismatch=0 (M1/M2/S dihitung ulang vs summary) |
| NaN/Inf pada skor | PASS | NaN/Inf=tidak ada |
| Pembagian nol (kebutuhan<=0) | PASS | kebutuhan<=0=0 |

## 2. Statistik deskriptif (record VALID)

Jumlah record dipakai statistik/ranking: **30** (DATA_INCOMPLETE/INVALID dikecualikan dari perhitungan/ranking).

### 2.1 Indikator numerik

| Indikator | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|
| Kebutuhan pupuk (kg/periode) | 78.75 | 9403.53 | 1783.51 | 567.35 |
| Luas lahan (ha) | 0.58 | 27.74 | 7.66 | 2.77 |
| Stok pupuk (kg) | 0.00 | 8017.22 | 1256.51 | 376.52 |
| Jarak distribusi (km) | 0.00 | 39.57 | 10.59 | 9.70 |
| Defisit (kg, turunan) | 0.00 | 3850.98 | 540.25 | 179.52 |
| Rasio stok/kebutuhan (turunan) | 0.00 | 1.40 | 0.75 | 0.72 |
| Urgensi (level 0-4) | 0.00 | 4.00 | 1.20 | 1.00 |

### 2.2 Skor modul dan skor akhir

| Skor | Min | Max | Mean | Median |
|---|---:|---:|---:|---:|
| Skor kebutuhan (M1) | 0.00 | 100.00 | 14.03 | 4.66 |
| Skor luas (M1) | 0.00 | 100.00 | 26.06 | 8.08 |
| Skor tahap (M1) | 0.00 | 100.00 | 68.67 | 80.00 |
| M1 | 1.35 | 90.34 | 28.56 | 21.25 |
| Skor rasio stok (M2) | 0.00 | 100.00 | 46.26 | 48.31 |
| Skor jarak (M2) | 0.00 | 100.00 | 73.25 | 75.49 |
| Skor urgensi (M2) | 0.00 | 100.00 | 30.00 | 25.00 |
| M2 | 19.55 | 79.75 | 51.10 | 52.07 |
| Skor akhir S=0.50*M1+0.50*M2 | 15.47 | 75.79 | 39.83 | 38.36 |

### 2.3 Frekuensi kategori

| Tahap pertumbuhan | Jumlah |
|---|---:|
| awal | 7 |
| generatif | 8 |
| pascapanen | 5 |
| vegetatif | 10 |

| Level urgensi | Jumlah | Bobot ordinal |
|---:|---:|---:|
| 0 | 11 | 0 |
| 1 | 7 | 25 |
| 2 | 8 | 50 |
| 3 | 3 | 75 |
| 4 | 1 | 100 |

## 3. Pemeriksaan hubungan variabel (karakteristik data sintetis)

Hubungan berikut **dirancang oleh generator** untuk variasi skenario simulasi. Ini **bukan bukti kausal/empiris**.

| Hubungan yang diperiksa | Hasil aktual | Interpretasi simulasi |
|---|---:|---|
| Korelasi Pearson luas vs kebutuhan | 0.8777 | Positif (diharapkan oleh desain generator: kebutuhan diturunkan dari luas × faktor tahap) |
| Korelasi Pearson defisit vs urgensi | 0.3042 | Positif moderat (urgensi dipengaruhi defisit + noise; tidak identik) |
| Korelasi Pearson luas vs jarak | 0.5676 | Lemah/positif kecil (jarak diberi komponen luas + noise besar) |
| Kategori tahap hadir semua | PASS | awal/vegetatif/generatif/pascapanen hadir |
| Level urgensi mencakup 0-4 | PASS (sebagian/semua) | level hadir: 0(11) 1(7) 2(8) 3(3) 4(1) |

## 4. Pemeriksaan kg/ha terhadap asumsi generator

Generator memakai faktor kebutuhan nominal (kg/ha/periode, asumsi fiktif): awal=170, vegetatif=300, generatif=240, pascapanen=45; dikali pengali skenario dan noise normal (sd 0.08), lalu kebutuhan dijepit.

| Tahap | n | kg/ha min aktual | kg/ha max aktual | Faktor nominal | Envelope longgar cek | Hasil |
|---|---:|---:|---:|---:|---|---|
| awal | 7 | 160.19 | 189.95 | 170 | [114.8, 286.9] | PASS |
| generatif | 8 | 213.41 | 331.34 | 240 | [162.0, 405.0] | PASS |
| pascapanen | 5 | 42.34 | 53.71 | 45 | [30.4, 75.9] | PASS |
| vegetatif | 10 | 259.88 | 338.99 | 300 | [202.5, 506.3] | PASS |

Kesimpulan kg/ha: PASS — nilai aktual masih dalam envelope longgar asumsi generator. Ini pemeriksaan konsistensi sintetis, bukan validasi agronomi.

## 5. Normalisasi, max==min, pembagian nol, outlier, satuan

| Pemeriksaan | Hasil | Catatan |
|---|---|---|
| Normalisasi min-max | PASS | M1/M2 menggunakan min/max dari record VALID saja; hasil hitung ulang identik. |
| Kasus max==min | TIDAK TERJADI pada dataset ini | Guard kode ada (`normalizeBenefit/Cost` mengembalikan 50.0); diuji pada tahap 06/07. |
| Pembagian nol rasio | PASS | Tidak ada `kebutuhan_pupuk_kg <= 0`; guard `rasioStok()` ada. |
| Nilai di luar rentang | PASS | Tidak ada nilai negatif/urgensi luar domain/tahap tak dikenal pada 30 record. |
| Satuan konsisten | PASS | kg/periode, ha, kg, km, level 0-4, rasio kg/kg (tanpa satuan) sesuai data dictionary. |
| Outlier skor akhir (IQR 1.5) | ada | Q1=30.89 Q3=46.89 IQR=16.00 fence=[6.89,70.88] outlier=K15-026(75.79), K15-013(71.54) |
| Ketidaksesuaian unit | PASS | Tidak ditemukan campuran unit; defisit dan rasio diturunkan dari kg dan kg/periode. |

## 6. Sensitivitas bobot (WHAT-IF, terpisah dari baseline)

Baseline spesifikasi **tetap** `S = 0.50*M1 + 0.50*M2` (tidak diubah). Skenario di bawah hanya simulasi WHAT-IF.

| Skenario | Formula | Min S | Max S | Mean S | Median S | Top 5 | Dampak rank vs baseline |
|---|---|---:|---:|---:|---:|---|---|
| Baseline (spesifikasi) | `S=0.50*M1 + 0.50*M2` | 15.47 | 75.79 | 39.83 | 38.36 | K15-026, K15-013, K15-028, K15-030, K15-027 | (baseline) |
| WHAT-IF A (M1 lebih besar) | `S=0.60*M1 + 0.40*M2` | 12.65 | 78.70 | 37.58 | 35.36 | K15-026, K15-013, K15-028, K15-030, K15-012 | rank berubah=19/30, pergeseran maks=6 (K15-023) |
| WHAT-IF B (M2 lebih besar) | `S=0.40*M1 + 0.60*M2` | 18.10 | 72.87 | 42.09 | 40.99 | K15-026, K15-013, K15-028, K15-001, K15-027 | rank berubah=16/30, pergeseran maks=5 (K15-012) |
| WHAT-IF C (M1 dominan) | `S=0.70*M1 + 0.30*M2` | 9.82 | 81.61 | 35.33 | 32.54 | K15-026, K15-013, K15-030, K15-028, K15-023 | rank berubah=24/30, pergeseran maks=7 (K15-023) |
| WHAT-IF D (M2 dominan) | `S=0.30*M1 + 0.70*M2` | 19.08 | 69.96 | 44.34 | 42.23 | K15-026, K15-028, K15-013, K15-001, K15-027 | rank berubah=22/30, pergeseran maks=12 (K15-023) |

### Detail pergeseran peringkat (Top 10 baseline)

| ID | Baseline rank | A rank | B rank | C rank | D rank | S baseline | S A | S B |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| K15-026 | 1 | 1 | 1 | 1 | 1 | 75.79 | 78.70 | 72.87 |
| K15-013 | 2 | 2 | 2 | 2 | 3 | 71.54 | 74.56 | 68.52 |
| K15-028 | 3 | 3 | 3 | 4 | 2 | 61.18 | 57.95 | 64.40 |
| K15-030 | 4 | 4 | 6 | 3 | 9 | 53.47 | 54.49 | 52.46 |
| K15-027 | 5 | 7 | 5 | 7 | 5 | 51.76 | 47.37 | 56.14 |
| K15-001 | 6 | 8 | 4 | 9 | 4 | 51.53 | 45.89 | 57.18 |
| K15-024 | 7 | 9 | 7 | 8 | 8 | 47.49 | 44.77 | 50.21 |
| K15-012 | 8 | 5 | 13 | 6 | 17 | 47.30 | 49.97 | 44.62 |
| K15-014 | 9 | 11 | 8 | 11 | 6 | 45.66 | 41.33 | 49.99 |
| K15-020 | 10 | 10 | 10 | 10 | 10 | 45.17 | 42.11 | 48.22 |

## 7. Temuan dan keterbatasan

- Dataset lolos validasi struktural: 30 baris, header sesuai, ID unik, semua VALID, rentang/domain sesuai, tidak ada NaN/Inf pada skor, tidak ada pembagian nol.
- Korelasi luas-kebutuhan positif kuat sesuai desain generator; defisit-urgensi positif moderat; luas-jarak lemah. Semua ini **karakteristik data sintetis**, bukan bukti hubungan lapangan.
- Pemeriksaan kg/ha menunjukkan nilai berada dalam envelope asumsi generator per tahap (fiktif). Bukan validasi agronomi.
- Tidak ada kasus max==min pada dataset ini; guard tetap ada di kode dan sudah diuji unit.
- Sensitivitas WHAT-IF menunjukkan perubahan bobot dapat menggeser peringkat sebagian record; baseline spesifikasi tidak diubah.
- Keterbatasan: sampel kecil (30), distribusi dibentuk oleh RNG seed 42, bukan data riil; tidak ada validasi eksternal/empiris; hasil tidak boleh dipakai sebagai rekomendasi pemupukan/distribusi nyata.

## 8. Rekomendasi

- Pertahankan baseline `S=0.50*M1+0.50*M2` sesuai spesifikasi.
- Gunakan WHAT-IF hanya sebagai bahan diskusi sensitivitas, dengan label terpisah.
- Jika data nyata digunakan di masa depan, ulangi validasi rentang/satuan/missing value dan jangan klaim hasil simulasi ini sebagai bukti lapangan.
- Simpan log eksekusi validator sebagai bukti aktual.
