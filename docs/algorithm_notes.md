# Catatan Algoritma — Tahap 05: Sorting, Searching, dan Call Stack

**Kelompok:** K15 — Optimalisasi Distribusi Pupuk  
**Implementasi utama:** C++17 console  
**Catatan:** Skor M1/M2 dan skor akhir final baru diisi pada tahap 06–08. Pada tahap 05 ranking memakai kriteria prioritas domain **defisit** sebagai fallback setelah `skor_akhir`/`m1` yang tersedia. Formula/bobot tetap simulasi UAS, bukan rekomendasi agronomi.

---

## 1. Lokasi kode

| Materi | File | Fungsi |
|---|---|---|
| Selection Sort manual | `src/sorting.cpp` | `selectionSortByRanking`, `selectionSortByDeficit` |
| Pertukaran record via pointer | `src/sorting.cpp` | `swapRecord` |
| Pembanding prioritas / tie-break | `src/sorting.cpp` | `isBetterForRanking` |
| Linear Search ID | `src/searching.cpp` | `linearSearchById` |
| Linear Search nama (substring, case-insensitive) | `src/searching.cpp` | `linearSearchByNameContains` |
| Rantai fungsi bertingkat | `src/ranking.cpp` | `showRanking` → `buildRanking` → `calculateScores` → `computeDeficit` |
| Penghitung defisit | `src/ranking.cpp` | `computeDeficit` |
| Menu/demo | `src/main.cpp` | `handleFind`, `handleFindByName`, `handleShowRanking`, `runDemo05` |
| Pengujian | `tests/test_stage05.cpp` | 33 pemeriksaan |

Tidak memakai `std::sort`, `std::find`, `std::list`, atau `std::stack`.

---

## 2. Selection Sort manual (ranking)

### Pseudocode

```text
PROCEDURE selectionSortByRanking(arr, n)
    FOR i <- 0 TO n-2
        best <- i
        FOR j <- i+1 TO n-1
            IF isBetterForRanking(arr[j], arr[best]) THEN
                best <- j
            END IF
        END FOR
        IF best != i THEN
            swapRecord(&arr[i], &arr[best])
        END IF
    END FOR
END PROCEDURE

FUNCTION isBetterForRanking(a, b) -> bool
    IF a.skor_akhir != b.skor_akhir THEN RETURN a.skor_akhir > b.skor_akhir
    IF a.m1 != b.m1             THEN RETURN a.m1 > b.m1
    IF a.defisit_kg != b.defisit_kg THEN RETURN a.defisit_kg > b.defisit_kg
    RETURN a.id < b.id
END FUNCTION

PROCEDURE swapRecord(a, b)
    tmp <- *a
    *a  <- *b
    *b  <- tmp
END PROCEDURE
```

### Aturan tie-break
1. `skor_akhir` menurun.
2. Jika sama, `m1` menurun.
3. Jika masih sama, `defisit_kg` menurun (kriteria prioritas domain pada `PROJECT_SPEC.md`).
4. Jika masih sama, `id` menaik (leksikografis).

`swapRecord` menukar **seluruh record** (semua field), bukan hanya kunci. Pointer `Candidate*` dipakai untuk mengakses record yang ditukar.

### Kompleksitas
- Waktu: `O(n²)` untuk semua kasus (loop bersarang tanpa early-exit).
- Ruang tambahan: `O(1)` — hanya variabel indeks dan satu record sementara saat swap.
- Jumlah pertukaran: paling banyak `n-1` (Selection Sort).

---

## 3. Linear Search manual

### 3.1 Berdasarkan ID

```text
FUNCTION linearSearchById(list, id) -> Node*
    cur <- list.head
    WHILE cur != NULL
        IF cur.data.id == id THEN RETURN cur
        cur <- cur.next
    END WHILE
    RETURN NULL
END FUNCTION
```

- Waktu: `O(n)`; tidak ditemukan menelusuri seluruh list.
- Ruang: `O(1)`.

### 3.2 Berdasarkan nama (substring, case-insensitive)

```text
PROCEDURE linearSearchByNameContains(list, needle, out)
    out.clear()
    IF needle == "" THEN RETURN
    needleLower <- toLowerAscii(needle)
    cur <- list.head
    WHILE cur != NULL
        nameLower <- toLowerAscii(cur.data.nama_lokasi)
        IF substringManual(nameLower, needleLower) THEN out.push(cur)
        cur <- cur.next
    END WHILE
END PROCEDURE
```

- Pencocokan substring dilakukan char-per-char manual (tanpa `std::string::find`).
- Mengumpulkan **semua** hasil, bukan berhenti di hasil pertama.
- Waktu: `O(n·m)` dengan `m` panjang needle; ruang `O(1)` di luar penampung hasil.

---

## 4. Ranking dan Call Stack runtime

### 4.1 Rantai pemanggilan

```text
showRanking(list, os, trace)
└── buildRankingImpl(list, depth=1, trace)
    ├── pindai Linked List, kumpulkan record VALID, hitung total/excluded
    ├── FOR setiap record VALID:
    │   └── calculateScores(c, depth=2, trace)
    │       └── computeDeficit(c, depth=3, trace)
    └── selectionSortByRanking(ranked.data(), valid)
```

Fungsi-fungsi ini benar-benar saling memanggil (call stack mesin). `TraceScope` hanya menulis jejak `[enter]`/`[exit]`; ia **bukan** struktur `CallStack` pengganti.

### 4.2 Pseudocode

```text
FUNCTION showRanking(list, os, trace)
    ENTER showRanking
    result <- buildRankingImpl(list, depth=1, trace)
    cetak tabel ranking VALID
    EXIT showRanking
END FUNCTION

FUNCTION buildRankingImpl(list, depth, trace)
    ENTER buildRanking
    total <- 0; ranked <- []
    FOR cur IN list
        total <- total + 1
        IF cur.data.status == "VALID" THEN ranked.push(cur.data)
    END FOR
    excluded <- total - |ranked|
    FOR c IN ranked
        calculateScores(c, depth+1, trace)
    END FOR
    SelectionSortRanking(ranked)
    EXIT buildRanking
    RETURN {ranked, total, valid=|ranked|, excluded}
END FUNCTION

FUNCTION calculateScores(c, depth, trace)
    ENTER calculateScores
    c.defisit_kg <- computeDeficit(c, depth+1, trace)
    // skor_akhir/m1/m2 final: tahap 06-08
    EXIT calculateScores
END FUNCTION

FUNCTION computeDeficit(c, depth, trace)
    ENTER computeDeficit
    d <- c.kebutuhan_pupuk_kg - c.stok_pupuk_kg
    EXIT computeDeficit
    RETURN max(0, d)
END FUNCTION
```

### 4.3 Trace aktual (ringkas, 2 record)

```text
[enter] showRanking
  [enter] buildRanking
    [enter] calculateScores
      [enter] computeDeficit
      [exit ] computeDeficit
    [exit ] calculateScores
    [enter] calculateScores
      [enter] computeDeficit
      [exit ] computeDeficit
    [exit ] calculateScores
  [exit ] buildRanking
[exit ] showRanking
```

Urutan keluar terbalik terhadap urutan masuk (LIFO), sesuai perilaku call stack. Jejak lengkap 30 record tersimpan di `logs/stage05_app.log`.

### 4.4 Kompleksitas ranking

- `buildRanking`: pemindaian list `O(n)`, perhitungan defisit `O(v)`, Selection Sort `O(v²)` dengan `v` = jumlah VALID. Total `O(n + v²)`.
- Ruang: `O(v)` untuk salinan record ranking.
- Record `DATA_INCOMPLETE`/`INVALID` dihitung ke `excluded` dan tidak pernah masuk ranking.

---

## 5. Bukti pengujian

Perintah dan hasil aktual:

```text
g++ -std=c++17 -Wall -Wextra -pedantic -O2 \
  src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp \
  src/sorting.cpp src/searching.cpp src/ranking.cpp tests/test_stage05.cpp \
  -o build/test_stage05
./build/test_stage05
```

Hasil: `checks=33 failures=0`, `RESULT: PASS`.

Cakupan:
- array kosong dan satu elemen;
- urutan terbalik;
- seri skor → tie-break `m1`, defisit, lalu ID;
- swap seluruh record;
- defisit tertinggi dataset `K15-026 = 3850.98`;
- pencarian ID ditemukan/tidak ditemukan;
- pencarian nama substring case-insensitive, termasuk needle kosong;
- record `INVALID`/`DATA_INCOMPLETE` dikecualikan dari ranking;
- urutan `[enter]`/`[exit]` call stack bertingkat dan LIFO.

Build sanitizer (ASan/UBSan): `RESULT: PASS`, tanpa laporan error/leak. Regresi tahap 04 tetap `checks=81 failures=0`. Log: `logs/stage05_*.log`.

---

## 6. Batasan tahap ini

- `skor_akhir`, `m1`, `m2` masih `0.00` sampai formula M1/M2 diimplementasikan pada tahap 06–08. Ranking saat ini efektif memakai prioritas defisit (fallback yang didokumentasikan).
- Stack riwayat (undo), penyimpanan file, dan integrasi menu penuh menyusul pada tahap 08–09.
- Dataset sintetis 30 record; tidak ada data pribadi/nyata.
