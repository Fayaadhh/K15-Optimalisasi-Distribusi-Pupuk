# M2 — Metode Skor Distribusi (K15 Optimalisasi Distribusi Pupuk)

**Modul:** M2-Distribusi
**Sumber bobot/rubrik:** `PROJECT_SPEC.md` Bagian 10–11 dan `07_implementasi_m2.md`
**Implementasi:** `src/m2.h`, `src/m2.cpp`
**Pengujian:** `tests/test_stage07.cpp` (51 pemeriksaan)

> Catatan domain: skor ini adalah **simulasi UAS** dengan data sintetis/fiktif.
> Bukan rekomendasi dosis pupuk, saran agronomi, kebijakan resmi, atau bukti empiris.

---

## 1. Indikator, bobot, arah, satuan

| Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---:|---|---|---|
| Rasio stok terhadap kebutuhan | 50% | rasio | COST | `rasio = stok / kebutuhan`; rasio lebih rendah → skor lebih tinggi |
| Jarak distribusi | 30% | km | COST | Jarak lebih pendek → skor lebih tinggi |
| Urgensi kebutuhan | 20% | level 0–4 | URGENCY | Level 0–4 = 0,25,50,75,100 |

Jumlah bobot M2 = 50 + 30 + 20 = **100%** (tidak diubah).

---

## 2. Rumus

### 2.1 Turunan indikator

```
rasio_stok = stok_pupuk_kg / kebutuhan_pupuk_kg
```

Rasio adalah indikator turunan dari variabel sumber `stok_pupuk_kg` (kg) dan
`kebutuhan_pupuk_kg` (kg/periode). Bila `kebutuhan_pupuk_kg <= 0` pembagian nol
tidak dilakukan; `rasioStok()` mengembalikan `false` dan record menjadi
`INVALID` sehingga dikecualikan (bukan skor 0).

### 2.2 Konversi indikator numerik

- **COST:** `100 * (max - x) / (max - min)` untuk rasio dan jarak.
- **URGENCY ordinal:** `level * 25` → 0,25,50,75,100.
- **max == min:** skor = **50** untuk semua record indikator tersebut.
- Nilai di luar `[min, max]` di-clamp ke 0/100.

Normalisasi min–maks hanya memakai record berstatus **VALID** dalam satu
dataset/skenario yang sama. Presisi internal penuh; pembulatan 2 desimal hanya
untuk tampilan.

### 2.3 Agregasi modul

```
M2 = 0.50 * skor_rasio + 0.30 * skor_jarak + 0.20 * skor_urgensi
```

M2 dihitung hanya untuk record VALID. `DATA_INCOMPLETE`/`INVALID` (termasuk
kebutuhan ≤ 0) tetap ditampilkan tetapi skor/M2 tidak dihitung (dibiarkan 0
sebagai nilai non-ranking).

---

## 3. Contoh perhitungan pada dataset (seed 42)

Rentang VALID: rasio `min=0.000000` (K15-028), `max=1.4000307953` (K15-015);
jarak `min=0.00`, `max=39.57` km.

**K15-028** (stok 0.00, kebutuhan 1217.69, jarak 29.95, urgensi 4):

- Rasio = `0 / 1217.69` = `0.00` → skor rasio = `100.00`
- Skor jarak = `100*(39.57-29.95)/(39.57-0)` = `24.3113470…`
- Skor urgensi level 4 = `100`
- M2 = `0.5*100 + 0.3*24.3113470 + 0.2*100` = `50 + 7.2934041 + 20` = **77.2934041**

**K15-018** (stok 178.97, kebutuhan 524.90, jarak 15.26, urgensi 2):

- Rasio = `178.97/524.90` = `0.34096018…` → skor rasio = `75.6462400…`
- Skor jarak = `61.4354314…`; skor urgensi = `50`
- M2 = `37.8231200 + 18.4306294 + 10` = **66.2537494**

**K15-026** (stok 3644.01, kebutuhan 7494.99, jarak 15.05, urgensi 2):
rasio `0.4861930…` → skor rasio `65.2727131…`, skor jarak `61.9661359…`,
M2 = **61.2261982**.

**K15-015** (rasio maksimum 1.4000307953, urgensi 0): skor rasio `0`, skor
urgensi `0`, skor jarak `73.3636593…`, M2 = **22.0090978**.

Contoh max==min: tiga record dengan rasio dan jarak identik → skor rasio dan
jarak `50`; M2 untuk urgensi 0/4/2 = `40/60/50`.

---

## 4. Fungsi terpisah (mudah diuji)

| Fungsi | Kegunaan |
|---|---|
| `rasioStok(stok, kebutuhan, out)` | Turunan rasio + penjaga pembagian nol |
| `scoreRasio(rasio, min, max)` | Indikator rasio (COST) |
| `scoreJarak(jarak, min, max)` | Indikator jarak (COST) |
| `urgencyOrdinalScore(level, out)` | Ordinal urgensi 0–4 (dipakai bersama M1) |
| `aggregateM2(rasio, jarak, urgensi)` | Agregasi bobot 50/30/20 |

`computeM2()` mengevaluasi ulang status, menghitung min/max dari VALID,
mengisi `rasio_stok`, `skor_rasio`, `skor_jarak`, `skor_urgensi`, dan `m2`.
`computeM2FromList()` menyalin isi Linked List lalu memanggil `computeM2()`.

---

## 5. Asumsi dan keterbatasan

- Rasio `stok/kebutuhan` adalah asumsi turunan resmi pada `PROJECT_SPEC.md`
  Bagian 11; bukan rasio empiris di lapangan.
- Record dengan `kebutuhan_pupuk_kg <= 0` tidak dibagi (pembagian nol) dan
  dikecualikan sebagai `INVALID`.
- Normalisasi hanya dalam satu dataset/skenario; skor tidak boleh dibandingkan
  lintas kelompok seolah skala mentahnya identik.
- Data stok, jarak, dan tahap adalah skenario fiktif; bukan rekomendasi
  agronomi atau kebijakan distribusi nyata.
- M2 belum digabung dengan M1 menjadi `S = 0.50M1 + 0.50M2`; integrasi dan
  ranking akhir menyusul tahap 08.

---

## 6. Bukti pengujian aktual (tahap 07)

Perintah dan log ringkas tersimpan di `logs/stage07_*.log`.

| Perintah | Hasil |
|---|---|
| Build app + test dengan `-Wall -Wextra -pedantic` | exit 0, tanpa warning/error |
| `./build/test_stage07` | `checks=51 failures=0`, `RESULT: PASS` |
| ASan/UBSan (`detect_leaks=1`, `halt_on_error=1`) | `RESULT: PASS`, tanpa error/leak |
| `./build/k15_app --demo07` | 30 VALID, K15-028 M2=77.29, rasio 0–1.40, jarak 0–39.57 |
| Smoke menu `1,12,0` | M2 30 VALID tampil, keluar tanpa crash |
| Regresi tahap 04 / 05 / 06 | 81/81 / 33/33 / 53/53 PASS |

Cakupan tes: turunan rasio dan penjaga pembagian nol, konversi COST (min/max/
tengah/clamp), max==min, ordinal urgensi, agregasi manual, list kosong,
pengecualian `INVALID`/`DATA_INCOMPLETE`, dan dataset 30 record.
