# M1 — Metode Skor Kebutuhan (K15 Optimalisasi Distribusi Pupuk)

**Modul:** M1-Kebutuhan
**Sumber bobot/rubrik:** `PROJECT_SPEC.md` Bagian 10–11 dan `06_implementasi_m1.md`
**Implementasi:** `src/m1.h`, `src/m1.cpp`
**Pengujian:** `tests/test_stage06.cpp` (53 pemeriksaan)

> Catatan domain: skor ini adalah **simulasi UAS** dengan data sintetis/fiktif.
> Bukan rekomendasi dosis pupuk, saran agronomi, kebijakan resmi, atau bukti empiris.

---

## 1. Indikator, bobot, arah, satuan

| Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---:|---|---|---|
| Kebutuhan pupuk | 50% | kg/periode | URGENCY | Nilai mentah = defisit `max(0, kebutuhan - stok)`, dinormalisasi BENEFIT antar record VALID |
| Luas lahan | 30% | hektare | BENEFIT | Normalisasi min–maks BENEFIT antar record VALID |
| Tahap pertumbuhan | 20% | kategori | CATEGORY | awal=60; vegetatif=100; generatif=80; pascapanen=0 |

Jumlah bobot M1 = 50 + 30 + 20 = **100%** (tidak diubah).

---

## 2. Rumus

### 2.1 Konversi indikator numerik

- **BENEFIT:** `100 * (x - min) / (max - min)`
- **COST:** `100 * (max - x) / (max - min)` (disiapkan untuk M2; aturan sama)
- **URGENCY:** diperlakukan seperti BENEFIT pada nilai defisit/urgensi.
- **max == min:** skor = **50** untuk semua record indikator tersebut.

Nilai di luar `[min, max]` di-clamp ke 0 atau 100. Normalisasi min–maks hanya
dihitung dari record berstatus **VALID** dalam satu dataset/skenario yang sama.
Presisi internal penuh; pembulatan 2 desimal hanya untuk tampilan.

### 2.2 Rubrik kategori tahap

Mapping eksplisit (case-insensitive): `awal=60`, `vegetatif=100`,
`generatif=80`, `pascapanen=0`. Kategori kosong/tak dikenal **tidak** diberi
angka default; record menjadi `DATA_INCOMPLETE`/`INVALID` dan dikecualikan.

### 2.3 Agregasi modul

```
M1 = 0.50 * skor_kebutuhan + 0.30 * skor_luas + 0.20 * skor_tahap
```

M1 dihitung hanya untuk record VALID. `DATA_INCOMPLETE` dan `INVALID` tetap
ditampilkan tetapi skor indikator/M1-nya tidak dihitung (dibiarkan 0 sebagai
nilai non-ranking, bukan nilai default yang dipakai).

### 2.4 Ordinal urgensi (0–4)

`0,25,50,75,100` disediakan melalui `urgencyOrdinalScore()` untuk dipakai modul
M2 (urgensi 20%). Fungsi menolak level di luar 0–4.

---

## 3. Contoh perhitungan pada dataset (seed 42)

Rentang VALID: defisit `min=0.00`, `max=3850.98`; luas `min=0.58`, `max=27.74`.

**K15-026** (kebutuhan 7494.99, stok 3644.01, luas 22.62, generatif):

- Defisit = 7494.99 − 3644.01 = `3850.98` → skor kebutuhan = `100.00`
- Skor luas = `100*(22.62-0.58)/(27.74-0.58)` = `81.1487467…`
- Skor tahap generatif = `80`
- M1 = `0.5*100 + 0.3*81.1487467 + 0.2*80` = `50 + 24.344624 + 16` = **90.344624**

**K15-023** (luas 27.74, vegetatif): skor luas = `100`, skor tahap = `100`,
defisit 1386.31 → skor kebutuhan `35.9989…`, M1 ≈ **68.00**.

**K15-004** (defisit 0, pascapanen): skor kebutuhan `0`, skor tahap `0`,
skor luas `4.49`, M1 ≈ **1.35**.

Contoh max==min: tiga record identik (defisit & luas sama) → skor kebutuhan dan
luas `50`; M1 berturut vegetatif/generatif/awal = `60/56/52`.

---

## 4. Fungsi konversi terpisah (mudah diuji)

| Fungsi | Kegunaan |
|---|---|
| `normalizeBenefit(x, min, max)` | Aturan BENEFIT + max==min → 50 |
| `normalizeCost(x, min, max)` | Aturan COST + max==min → 50 (dipakai M2) |
| `scoreKebutuhan(defisit, min, max)` | Indikator kebutuhan (URGENCY→BENEFIT) |
| `scoreLuas(luas, min, max)` | Indikator luas lahan (BENEFIT) |
| `stageCategoryScore(stage, out)` | Rubrik kategori, `false` bila tak dikenal |
| `urgencyOrdinalScore(level, out)` | Ordinal urgensi 0–4 |
| `aggregateM1(keb, luas, tahap)` | Agregasi bobot 50/30/20 |

`computeM1()` mengevaluasi ulang status, menghitung min/max dari VALID,
mengisi `defisit_kg`, `skor_kebutuhan`, `skor_luas`, `skor_tahap`, dan `m1`.
`computeM1FromList()` menyalin isi Linked List lalu memanggil `computeM1()`.

---

## 5. Asumsi dan keterbatasan

- Defisit `max(0, kebutuhan - stok)` adalah asumsi turunan resmi pada
  `PROJECT_SPEC.md` Bagian 11.
- Normalisasi hanya dalam satu dataset/skenario; skor tidak boleh dibandingkan
  lintas kelompok seolah skala mentahnya identik.
- Kebutuhan dan tahap pertumbuhan adalah skenario fiktif; bukan rekomendasi
  agronomi.
- Nilai `DATA_INCOMPLETE`/`INVALID` tidak masuk perhitungan/ranking; tidak
  disamarkan sebagai skor 0 yang sah.
- Rasio stok dan jarak adalah indikator M2, belum dihitung pada tahap ini.

---

## 6. Bukti pengujian aktual (tahap 06)

Perintah dan log ringkas tersimpan di `logs/stage06_*.log`.

| Perintah | Hasil |
|---|---|
| Build app + test dengan `-Wall -Wextra -pedantic` | exit 0, tanpa warning/error |
| `./build/test_stage06` | `checks=53 failures=0`, `RESULT: PASS` |
| ASan/UBSan (`detect_leaks=1`, `halt_on_error=1`) | `RESULT: PASS`, tanpa error/leak |
| `./build/k15_app --demo06` | 30 VALID, K15-026 M1=90.34, ringkasan min/max benar |
| Smoke menu `1,11,0` | M1 30 VALID tampil, keluar tanpa crash |
| Regresi tahap 04 / 05 | 81/81 PASS / 33/33 PASS |

Cakupan tes: nilai minimum, maksimum, tengah, clamp, max==min, seluruh batas
kategori, kategori tak dikenal, ordinal urgensi, contoh agregasi manual,
pengecualian `INVALID`/`DATA_INCOMPLETE`, list kosong, dan dataset 30 record.
