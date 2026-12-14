# Data Dictionary — Dataset Sintetis K15 (Optimalisasi Distribusi Pupuk)

**Tahap:** Praktik 03 — Generator 30 data sintetis C++17  
**Berkas data:** `data/dataset_synthetic.csv`  
**Generator:** `tools/generate_data.cpp` (C++17, standard library)  
**Jumlah record:** tepat 30  
**Asal data:** `data_origin = SYNTHETIC` (seluruhnya fiktif)  
**Seed default:** `42`  
**Status semua record:** `VALID`

> Dataset ini adalah simulasi UAS. Nama lokasi, kebutuhan pupuk, tahap tanaman,
> jarak, dan urgensi bersifat fiktif. Bukan data nyata, bukan rekomendasi dosis
> pupuk, dan bukan saran agronomi.

## 1. Sumber dan ketersediaan

| Sumber yang diminta | Ketersediaan | Tindakan |
|---|---|---|
| Dokumen pembagian kelompok | **Tidak tersedia** di workspace/repository | Identitas K15 dan tema diambil dari `01_analisis_spesifikasi.md`. |
| Workbook data dictionary | **Tidak tersedia** di workspace/repository | Definisi indikator, satuan, bobot, arah, dan rubrik memakai spesifikasi tertulis `PROJECT_SPEC.md` / `01_analisis_spesifikasi.md`. |

Pencarian pada workspace untuk `.xlsx`, `.xls`, `.csv`, serta nama yang memuat
"kelompok", "dictionary", "pembagian", dan "data buku" tidak menemukan sumber
resmi. Tidak ada nilai data dictionary yang dikarang; asumsi turunan ditandai
eksplisit di bawah.

## 2. Definisi kolom

Kolom dipisah koma (`,`). Desimal memakai titik (`.`) dan ditulis dengan dua
angka di belakang koma. Nama lokasi tidak memuat koma.

| Kolom | Tipe | Satuan | Rentang / domain | Wajib | Keterangan |
|---|---|---|---|---|---|
| `id` | string | — | `K15-001` … `K15-030`, unik | Ya | Kunci utama, dibuat berurutan. |
| `nama_lokasi` | string | — | fiktif, tidak kosong | Ya | `Desa Fiktif <prefiks> <nomor>`; seluruhnya fiktif. |
| `kebutuhan_pupuk_kg` | double | kg/periode | `> 0`; desain 50.00–12000.00 | Ya | Dibangun dari luas, tahap, skenario, dan noise. |
| `luas_lahan_ha` | double | hektare | `> 0`; desain 0.50–30.00 | Ya | Skenario kecil/sedang/besar. |
| `tahap_pertumbuhan` | string | kategori | `awal`, `vegetatif`, `generatif`, `pascapanen` | Ya | Rubrik skor kategori: 60, 100, 80, 0. |
| `stok_pupuk_kg` | double | kg | `>= 0`; desain 0.00–12000.00 | Ya | `kebutuhan × rasio`; boleh 0 (defisit maksimum). |
| `jarak_km` | double | km | `>= 0`; desain 0.00–80.00 | Ya | Boleh 0 (batas bawah). |
| `urgensi_level` | integer | level | `0`–`4` | Ya | Ordinal 0,25,50,75,100 pada perhitungan. |
| `status` | string | — | `VALID`, `DATA_INCOMPLETE`, `INVALID` | Ya | Dataset utama hanya berisi `VALID`. |
| `data_origin` | string | — | `SYNTHETIC` | Ya | Penanda data sintetis. |
| `seed` | integer | — | `42` | Ya | Seed generator untuk reproduksibilitas. |

## 3. Rentang aktual dataset (hasil eksekusi)

| Kolom | Min | Max |
|---|---:|---:|
| `kebutuhan_pupuk_kg` | 78.75 | 9403.53 |
| `luas_lahan_ha` | 0.58 | 27.74 |
| `stok_pupuk_kg` | 0.00 | 8017.22 |
| `jarak_km` | 0.00 | 39.57 |
| rasio stok/kebutuhan | 0.00 | 1.40 |
| defisit (`max(0, kebutuhan − stok)`) | 0.00 | 3850.98 |

Komposisi kategori tahap: `awal=7`, `vegetatif=10`, `generatif=8`,
`pascapanen=5`. Komposisi urgensi: level `0=11`, `1=7`, `2=8`, `3=3`, `4=1`.

## 4. Distribusi dan pola pembangkitan

Generator memakai `std::mt19937` dengan seed `42` (tanpa `random_device`), lalu
membangun variabel secara berantai agar tidak seluruhnya independen:

1. **Tahap pertumbuhan** — komposisi tetap (7/10/8/5) lalu diacak dengan
   Fisher-Yates manual, sehingga semua kategori dan batas rubrik terwakili.
2. **Luas lahan** — `std::discrete_distribution` memilih skenario kecil (40%),
   sedang (40%), besar (20%); tiap skenario memakai rentang uniform berbeda
   (0.5–3, 3–10, 10–30 ha) dan pengali skenario.
3. **Kebutuhan pupuk** — `luas × faktor_tahap × pengali_skenario × (1 + noise)`,
   lalu dijepit ke rentang desain. Faktor tahap (fiktif, kg/ha/periode):
   awal 170, vegetatif 300, generatif 240, pascapanen 45. Noise normal
   (sd 0.08). Akibatnya luas dan tahap berkorelasi wajar dengan kebutuhan.
4. **Rasio stok/kebutuhan** — normal (mean 0.75, sd 0.35), dijepit `[0, 1.4]`.
   `stok = kebutuhan × rasio`, sehingga sebagian besar record mengalami defisit,
   ada record surplus, dan ada record stok 0.
5. **Jarak** — `8 + 0.6 × luas + noise` (normal sd 8), dijepit `[0, 80]`.
   Hubungan dengan luas bersifat lemah/probabilistik, bukan deterministik.
6. **Urgensi** — diturunkan dari rasio defisit:
   `round(clamp(4 × defisit_rasio − penalti_pascapanen + noise, 0, 4))`,
   dengan noise normal sd 0.7. Defisit lebih besar cenderung menaikkan urgensi,
   tetapi tidak identik/linier.

Hubungan antarvariabel adalah **sebab-skenario untuk simulasi**, bukan klaim
kausalitas empiris atau agronomi.

## 5. Edge case yang disengaja

Semua record tetap `VALID`; edge case ditandai agar berguna untuk pengujian
ranking dan batas:

| Record | Edge case |
|---|---|
| `K15-028` | `stok_pupuk_kg = 0.00`, `urgensi_level = 4` → defisit maksimum pada stok nol. |
| `K15-029` | `stok_pupuk_kg > kebutuhan` (rasio 1.30) dan `urgensi_level = 0` → surplus, urgensi minimum. |
| `K15-030` | `jarak_km = 0.00` → batas bawah jarak distribusi. |

Kategori `pascapanen` (skor rubrik 0) dan seluruh level urgensi `0–4` juga
terwakili. Ini memungkinkan pengujian ranking, tie-break kategori, dan batas
perhitungan pada tahap berikutnya.

Record `DATA_INCOMPLETE`/`INVALID` **tidak** dimasukkan ke 30 record utama dan
tidak disamarkan sebagai nilai 0. Test fixture untuk status tersebut, bila
diperlukan, disiapkan terpisah pada tahap pengujian dengan status eksplisit.

## 6. Reproduksibilitas dan validasi

- Perintah kompilasi: `g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o generate_data`
- Perintah jalan: `./generate_data`
- Hasil: tepat 30 baris data + 1 header; 30 ID unik; semua `status=VALID`;
  semua `data_origin=SYNTHETIC`; semua `seed=42`; rentang nilai valid.
- Seed sama + algoritma/kompiler sama menghasilkan dataset identik (dicek
  dengan hash SHA-256 yang sama pada dua kali eksekusi).
- Log ringkas: `logs/stage03_build.log`, `logs/stage03_run.log`.

## 7. Asumsi dan keterbatasan

- Faktor kebutuhan per hektare dan rentang parameter adalah **asumsi simulasi
  fiktif**, bukan dosis atau rekomendasi pemupukan nyata.
- Tidak ada data pribadi, identitas nyata, token, atau kredensial.
- Normalisasi min–maks skor nantinya dilakukan hanya antar record `VALID` dalam
  dataset/skenario ini; skor tidak boleh dibandingkan lintas kelompok.
- Dataset sengaja dibuat bervariasi, bukan distribusi statistik riil; tidak
  untuk inferensi atau klaim empiris.
- Nilai desimal disimpan dua angka pada CSV; perhitungan skor tahap berikutnya
  tetap menjaga presisi internal dan hanya menampilkan 2 desimal.
