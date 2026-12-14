# 04 — Pointer, Linked List Manual, dan CRUD

**Kelompok:** K15 — Optimalisasi Distribusi Pupuk  
**Tahap:** Praktik 04  
**Bahasa:** C++17, `g++`, standard library  
**Batas tahap:** Hanya Pointer, Linked List, CRUD, validasi/load CSV, dan pengujiannya. Sorting, searching lanjutan, call stack, skor M1/M2, stack riwayat, dan file handling dikerjakan pada tahap berikutnya.

> Dataset dan seluruh nama lokasi bersifat fiktif untuk simulasi UAS. Output bukan rekomendasi dosis pupuk, bukan saran agronomi, dan bukan kebijakan resmi.

## 1. Sumber dan ketersediaan

| Sumber yang diminta | Ketersediaan | Tindakan |
|---|---|---|
| Dokumen pembagian kelompok | Tidak tersedia di workspace/repository | Identitas K15 dan tema diambil dari spesifikasi tertulis `01_analisis_spesifikasi.md`. |
| Workbook data dictionary | Tidak tersedia di workspace/repository | Definisi field, satuan, status, dan aturan validasi memakai `PROJECT_SPEC.md` serta `01_analisis_spesifikasi.md`. |
| Dataset | Tersedia | `data/dataset_synthetic.csv` (tepat 30 record, seed 42, seluruhnya `VALID`). |

Tidak ada nilai data dictionary yang dikarang. Asumsi turunan (defisit, normalisasi) sudah dicatat di `PROJECT_SPEC.md` dan tidak diubah pada tahap ini.

## 2. File tahap ini

| File | Isi |
|---|---|
| `src/candidate.h`, `src/candidate.cpp` | `struct Candidate`, sentinel data kosong, aturan status, tampilan record. |
| `src/linked_list.h`, `src/linked_list.cpp` | `struct Node`, `class LinkedList` manual dengan `head_`/`next`, insert, traversal, find, update, delete awal/tengah/akhir, count, clear/destructor, move ownership. |
| `src/csv_loader.h`, `src/csv_loader.cpp` | Parser CSV manual 11 kolom, validasi per baris, laporan nomor baris, penolakan record parsial/duplikat. |
| `src/main.cpp` | Aplikasi console CRUD tahap 04 dan mode `--demo` non-interaktif. |
| `tests/test_stage04.cpp` | 81 pemeriksaan: list kosong, satu node, banyak node, duplikat, ID tidak ditemukan, hapus semua posisi, CSV valid/gagal parse/status, move. |
| `tests/fixtures/*.csv` | Fixture baris rusak, kolom kurang, duplikat, dan status `DATA_INCOMPLETE`/`INVALID`. |
| `logs/stage04_*.log` | Log build, tes, sanitizer, dan demo aktual. |

## 3. Struktur data

### 3.1 `Candidate`

Field domain (sesuai `PROJECT_SPEC.md`):

```text
id, nama_lokasi, kebutuhan_pupuk_kg, luas_lahan_ha,
tahap_pertumbuhan, stok_pupuk_kg, jarak_km, urgensi_level
```

Field status:

```text
status          -> VALID | DATA_INCOMPLETE | INVALID
alasan_status   -> penjelasan field yang bermasalah
```

Data yang tidak diketahui direpresentasikan eksplisit, bukan angka 0:

- `double` kosong/tidak diketahui = `quiet_NaN()`;
- `urgensi_level` kosong/tidak diketahui = `URGENCY_MISSING` (`numeric_limits<int>::min()`).

Field hasil skor (`defisit_kg`, `rasio_stok`, `m1`, `m2`, `skor_akhir`, dan skor indikator) sudah disediakan sebagai tempat nilai turunan tahap berikutnya, tetapi belum dihitung pada tahap 04.

### 3.2 `Node`

```cpp
struct Node {
    Candidate data;
    Node* next;
    explicit Node(const Candidate& c, Node* nextNode = nullptr);
};
```

`LinkedList` menyimpan satu pointer masuk `Node* head_`. List kosong berarti `head_ == nullptr`.

## 4. Pointer secara konseptual

Istilah alamat di bawah adalah **label konseptual** (`H0`, `H1`, …), bukan alamat memori nyata.

```text
Frame fungsi (stack)                 Heap
+------------------+
| head_ = H0 ------+-------------->  +----------------------+
+------------------+                 | H0: Candidate        |
                                     |     next = H1 ------+----+
                                     +----------------------+    |
                                                                 v
                                     +----------------------+
                                     | H1: Candidate        |
                                     |     next = H2 ------+----+
                                     +----------------------+    |
                                                                 v
                                     +----------------------+
                                     | H2: Candidate        |
                                     |     next = nullptr    |
                                     +----------------------+
```

Poin penting:

- `head_` disimpan pada objek `LinkedList` (biasanya di stack); node dialokasikan di heap dengan `new`.
- `cur->next` berarti “ambil field `next` dari node yang ditunjuk `cur`”.
- `nullptr` menandai akhir list dan wajib diperiksa sebelum dereference.
- Menyalin `LinkedList` secara dangkal akan menggandakan `head_` dan berisiko double free. Karena itu copy constructor/assignment dihapus; perpindahan kepemilikan memakai move (`std::move`).
- Setiap `new` memiliki pasangan `delete`: `deleteById`, `deleteFront`, `deleteBack`, atau `clear()`.

## 5. Operasi dan traversal

### 5.1 Traversal

```text
cur = head_
while cur != nullptr:
    proses cur->data
    cur = cur->next
```

Traversal dipakai oleh `count()`, `findById()`, `traverse()`, dan `clear()`. Tidak ada `std::find` atau `std::list`.

### 5.2 Insert

| Operasi | Langkah pointer | Kompleksitas |
|---|---|---|
| `insertFront` | `node->next = head_; head_ = node;` | O(1) |
| `insertBack` | jika kosong `head_ = node`, else traversal ke tail lalu `tail->next = node` | O(n) |
| `insertAfter` | cari `anchor`, lalu `node->next = anchor->next; anchor->next = node;` | O(n) |

Semua insert memeriksa ID duplikat lebih dulu. Jika duplikat, fungsi mengembalikan `nullptr` dan list tidak berubah.

### 5.3 Find dan update

`findById` mengembalikan `Node*` atau `nullptr`. `updateById` mencari target, memvalidasi ulang status record baru, menolak perubahan ID yang menabrak ID lain, lalu mengganti `target->data` melalui pointer.

### 5.4 Delete awal, tengah, akhir

```text
prev = nullptr
cur = head_
while cur != nullptr and cur->data.id != id:
    prev = cur
    cur = cur->next
if cur == nullptr: return false
if prev == nullptr: head_ = cur->next      // hapus head
else:               prev->next = cur->next // hapus tengah/akhir
delete cur
```

`deleteFront` dan `deleteBack` disediakan eksplisit agar ketiga posisi teruji. Sebelum `delete`, pointer `next` yang masih diperlukan disimpan lebih dulu sehingga tidak ada dangling pointer aktif.

### 5.5 Count, clear, dan destructor

`count()` menelusuri seluruh node O(n). `clear()` menyimpan `next` sebelum `delete`, lalu mengeset `head_ = nullptr`. Destructor memanggil `clear()` sehingga tidak ada memory leak saat objek keluar scope.

## 6. Validasi status

Urutan evaluasi (`evaluateStatus`):

1. Jika ada field wajib kosong/tidak diketahui → `DATA_INCOMPLETE`.
2. Selain itu, jika ada nilai di luar rentang/domain → `INVALID`.
3. Selain itu → `VALID`.

Aturan yang dipakai:

| Field | Tidak tersedia | Tidak valid |
|---|---|---|
| `id` | kosong | — (keunikan diperiksa saat insert/update) |
| `nama_lokasi` | kosong | — |
| `kebutuhan_pupuk_kg` | NaN | `<= 0` |
| `luas_lahan_ha` | NaN | `<= 0` |
| `tahap_pertumbuhan` | kosong | bukan `awal`/`vegetatif`/`generatif`/`pascapanen` |
| `stok_pupuk_kg` | NaN | `< 0` |
| `jarak_km` | NaN | `< 0` |
| `urgensi_level` | sentinel | `< 0` atau `> 4` |

Status tidak disamarkan sebagai skor 0. Record `DATA_INCOMPLETE`/`INVALID` tetap dapat ditampilkan dan diperbaiki, tetapi belum dihitung/diranking pada tahap ini.

## 7. Load CSV dan penanganan baris gagal

Format yang diharapkan: header 11 kolom

```text
id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,
stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed
```

Perilaku loader:

- Header `id,...` pada baris pertama dilewati.
- Baris kosong dilewati.
- Jumlah kolom bukan 11 → baris dilaporkan (`baris N: jumlah kolom ...`) dan **tidak** dimasukkan.
- Angka tidak sah (mis. `abc`) → baris dilaporkan dan **tidak** dimasukkan.
- Token kosong/`tidak diketahui` → menjadi data tidak tersedia (`NaN`/sentinel), record tetap dimuat dengan status `DATA_INCOMPLETE`.
- ID duplikat → baris dilaporkan dan **tidak** dimasukkan; record pertama tetap ada.
- Nilai di luar rentang tetap dimuat sebagai `INVALID` agar dapat diperbaiki.
- Tidak ada record parsial: baris yang gagal tidak meninggalkan node setengah jadi.

Contoh hasil aktual pada fixture:

```text
baris data=6 loaded=3 skipped=3 duplicates=1
! baris 4: kebutuhan_pupuk_kg bukan angka: 'abc'
! baris 5: jumlah kolom 7, seharusnya 11
! baris 6: ID duplikat: 'K15-901'
```

## 8. CRUD dan menu tahap 04

Menu console (`src/main.cpp`) menyediakan:

1. Muat 30 record dari `data/dataset_synthetic.csv`.
2. Tampilkan semua record + status.
3. Tambah record.
4. Ubah record berdasarkan ID (input kosong mempertahankan nilai lama).
5. Hapus record berdasarkan ID (dengan konfirmasi).
6. Cari record berdasarkan ID.
7. Hitung jumlah record.
8. Kosongkan list.
0. Keluar (destructor/clear membebaskan memori).

Mode `./build/k15_app --demo` menjalankan urutan CRUD singkat tanpa input interaktif. Menu penuh dengan scoring/ranking/riwayat/file akan diintegrasikan pada tahap 08–09.

## 9. Kompleksitas

`n` = jumlah node.

| Operasi | Waktu | Ruang tambahan | Catatan |
|---|---:|---:|---|
| Traversal/tampil | O(n) | O(1) | Kunjungi tiap node sekali. |
| `count` | O(n) | O(1) | Traversal. |
| `findById` / `containsId` | O(n) | O(1) | Pencarian linear manual. |
| `insertFront` | O(1) | O(1) | Ubah `head_`. |
| `insertBack` | O(n) | O(1) | Traversal ke tail. |
| `insertAfter` | O(n) | O(1) | Cari anchor. |
| `updateById` | O(n) | O(1) | Cari node lalu ganti data. |
| `deleteById` | O(n) | O(1) | Cari, sambung `prev->next`, `delete`. |
| `deleteFront` / `deleteBack` | O(1) / O(n) | O(1) | `deleteBack` mencari node sebelum tail. |
| `clear` / destructor | O(n) | O(1) | Simpan `next`, lalu `delete`. |
| Load CSV | O(n²) | O(n) | `insertBack` tanpa pointer tail. |

## 10. Bukti pengujian aktual

Perintah dan hasil lengkap tersimpan di `logs/`:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -O2 \
    src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp src/main.cpp \
    -o build/k15_app

g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc \
    src/candidate.cpp src/linked_list.cpp src/csv_loader.cpp tests/test_stage04.cpp \
    -o build/test_stage04

./build/test_stage04
./build/k15_app --demo
```

Hasil aktual:

- Kompilasi aplikasi: **PASS**, tanpa warning/error (`logs/stage04_build_app.log`).
- Kompilasi tes: **PASS**, tanpa warning/error (`logs/stage04_build_test.log`).
- Tes: **PASS**, `checks=81 failures=0` (`logs/stage04_test.log`).
- AddressSanitizer + UndefinedBehaviorSanitizer: **PASS**, tanpa error/leak (`logs/stage04_test_san.log`).
- Demo CRUD: **PASS**, CSV `loaded=30 skipped=0`; insert/duplikat/update/delete/clear berjalan sesuai harapan (`logs/stage04_app.log`).
- Menu smoke test: **PASS**, load 30 lalu keluar tanpa crash (`logs/stage04_menu.log`).

Kasus yang diuji:

- list kosong: find/delete/update aman, traverse menampilkan pesan kosong;
- satu node: insert, find, update valid→invalid, delete;
- banyak node: urutan A,B,C, pointer `next`, insertFront/insertAfter;
- ID duplikat: insert dan update ditolak;
- ID tidak ditemukan: find/update/delete mengembalikan hasil aman;
- hapus awal/tengah/akhir dan hapus semua node;
- CSV utama: 30 loaded, 30 ID unik, semua `VALID`;
- CSV rusak: laporan nomor baris 4/5/6, record parsial tidak masuk;
- status: `VALID`, `INVALID`, `DATA_INCOMPLETE`, stok kosong tetap NaN (bukan 0);
- move ownership: source kosong, target memiliki data (mencegah double free).

## 11. Batasan dan rencana lanjut

- Belum ada Selection Sort, Linear Search fitur penuh, ranking, call stack demo, skor M1/M2, stack riwayat, atau simpan/muat file (tahap 05–09).
- `insertBack` masih O(n) karena belum menyimpan pointer tail; analisis kompleksitas di atas mencatat asumsi ini.
- Loader CSV memakai pemisah koma sederhana karena dataset tidak memuat koma di dalam field. Jika nanti field teks mengandung koma/kutip, parser perlu diperluas.
- Tidak ada commit, push, publikasi, atau layanan berbayar pada tahap ini.
