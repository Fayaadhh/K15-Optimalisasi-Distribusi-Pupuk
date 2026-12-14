# Catatan Stack, Riwayat, dan File Handling — Tahap 09

**Kelompok:** K15 — Optimalisasi Distribusi Pupuk  
**Implementasi utama:** C++17 console  
**Catatan:** Seluruh data bersifat sintetis/fiktif untuk simulasi UAS. Output bukan
rekomendasi agronomi, bukan kebijakan resmi, dan bukan bukti empiris.

---

## 1. Lokasi kode

| Materi/fungsi | File | Simbol |
|---|---|---|
| Stack LIFO manual (array fixed-capacity) | `src/action_stack.h`, `src/action_stack.cpp` | `ActionStack::push/pop/peek/isEmpty/size/atFromTop` |
| Riwayat aksi dan undo | `src/action_stack.cpp` | `Action`, `ActionType`, `undoLastAction` |
| Simpan CSV + escaping | `src/file_store.cpp` | `saveCandidatesCsv`, `csvEscape` |
| Muat CSV transactional | `src/file_store.cpp` | `loadCandidatesCsvTransactional`, `splitCsvLine` |
| Integrasi menu | `src/main.cpp` | `handleHistory`, `handleSaveFile`, `handleLoadFile`, `handleUndo`, `runDemo09` |
| Pengujian | `tests/test_stage09.cpp` | 42 pemeriksaan |

Tidak memakai `std::stack`, `std::list`, atau library CSV eksternal.

---

## 2. Stack data aplikasi vs Call Stack runtime

| Aspek | Stack data aplikasi (`ActionStack`) | Call Stack runtime |
|---|---|---|
| Wujud | Struktur data eksplisit: array `Action items_[64]` + indeks `size_` | Mekanisme mesin/prosesor saat fungsi saling memanggil |
| Dibuat oleh | Kode aplikasi (push/pop manual) | Compiler/runtime setiap pemanggilan fungsi |
| Isi | Riwayat aksi CRUD/load/save beserta snapshot | Stack frame: alamat kembali, parameter, variabel lokal |
| LIFO terlihat dari | `push` menambah di puncak, `pop` mengambil puncak terakhir | Fungsi terakhir yang dipanggil selesai lebih dulu |
| Digunakan untuk | Riwayat aktivitas dan undo sederhana | Alur eksekusi fungsi, termasuk trace `showFinalRanking -> buildFinalRanking -> calculateFinalScores -> combineFinalScore` |
| Bukti | 42 tes tahap 09 dan menu 14/17 | `docs/algorithm_notes.md`, demo `--demo08`/`--demo09` |

Keduanya sama-sama LIFO, tetapi bukan objek yang sama. `ActionStack` **tidak**
menggantikan call stack dan tidak dipakai untuk melacak pemanggilan fungsi.

---

## 3. Stack LIFO manual

```text
ActionStack
+-------------------------------+
| items_[0] | ... | items_[n-1] |   <- puncak = items_[size_-1]
+-------------------------------+
                         size_ -->
```

- Kapasitas tetap `CAPACITY = 64`; `push` mengembalikan `false` saat penuh
  (**overflow**) tanpa mengubah isi stack.
- `pop`/`peek` mengembalikan `false` saat kosong.
- `atFromTop(0)` adalah puncak, `atFromTop(1)` elemen di bawahnya, dan seterusnya;
  dipakai untuk menampilkan riwayat dari terbaru ke terlama.
- Kompleksitas `push`, `pop`, `peek`: **O(1)**; pencarian/undo memakai linked list
  O(n).

### Jenis aksi

| Tipe | Undo? | Cara undo |
|---|---|---|
| `ADD` | Ya | Hapus record baru berdasarkan ID |
| `UPDATE` | Ya | Kembalikan snapshot `before` ke record saat ini (termasuk bila ID berubah) |
| `DELETE` | Ya | `insertBack(before)` memulihkan record (ditaruh di akhir list, urutan asli tidak dijamin) |
| `LOAD` | Tidak | Tidak disimpan snapshot seluruh list; dilaporkan jujur |
| `SAVE` | Tidak | Tidak mengubah data aktif |
| `CLEAR` | Tidak | Tidak disimpan snapshot seluruh list |

`undoLastAction` selalu mem-pop puncak. Jika aksi non-undo, hasil `ok=false`
dengan pesan yang menyatakan aksi tersebut tidak dapat di-undo. Riwayat penuh
dengan 64 aksi: aksi baru ditolak (overflow) dan dilaporkan lewat nilai balik
`push`.

---

## 4. Format file dan escaping

Header konsisten dengan dataset (11 kolom):

```text
id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed
```

- Field teks yang mengandung koma, kutip, CR, atau LF ditulis di dalam tanda
  kutip ganda; kutip internal digandakan (`"` → `""`). Parser memulihkannya.
- Angka ditulis dengan presisi 17 digit signifikan agar round-trip `double`
  tidak kehilangan nilai. Nilai kosong/`NaN` ditulis sebagai field kosong.
- `status` dihitung ulang dari field inti saat menyimpan.
- `data_origin=SYNTHETIC`, `seed=42` ditulis untuk konsistensi metadata.

### Simpan semi-atomik

`saveCandidatesCsv` menulis ke `<path>.tmp`, memeriksa `good()`/`fail()`, menutup
file, lalu `std::rename` ke path tujuan. Jika gagal di tengah, file lama tidak
tertimpa dan file sementara dihapus. Error membuka/menulis/rename dilaporkan di
`FileIoResult.errors`.

---

## 5. Load transactional

Alur:

1. Buka file; gagal → error, data aktif tidak berubah.
2. Baca baris per baris (dukung field ber-kutip). Header `id,...` wajib.
3. Setiap baris divalidasi: jumlah kolom minimal 8, angka sah, ID unik, dan
   `evaluateStatus` harus menghasilkan `VALID`.
4. Semua record valid dimasukkan ke `LinkedList temp` (struktur sementara).
5. **Hanya jika tidak ada error** dan ada record, `target = std::move(temp)`
   mengganti data aktif. Jika ada satu saja error, hasil `ok=false` dan list
   aktif tetap utuh.

Kasus yang ditangani dan diuji: file tidak ditemukan, file kosong, hanya header,
field kurang, ID duplikat, angka rusak, record `INVALID`/`DATA_INCOMPLETE`,
header hilang, dan error tulis (direktori tujuan tidak ada). Record
`DATA_INCOMPLETE`/`INVALID` ditolak agar ranking tidak pernah menerima data
setengah jadi.

---

## 6. Batasan jujur

- CSV ini berbasis baris; nama dengan karakter newline di dalam kutip tidak
  didukung oleh parser baris-per-baris. Nama dari input console juga tidak dapat
  mengandung newline.
- Undo `DELETE` menambahkan record di akhir list, bukan posisi semula.
- `LOAD`/`SAVE`/`CLEAR` tidak dapat di-undo; hanya dicatat sebagai riwayat.
- Kapasitas riwayat 64 aksi; aksi setelah penuh ditolak.
- Load transactional menolak record non-VALID, sehingga file berisi record
  `DATA_INCOMPLETE` tidak dapat dimuat (sesuai aturan ranking).
- Parser CSV baru dipakai untuk simpan/muat tahap 09; menu 1 (dataset bawaan)
  tetap memakai `csv_loader` lama yang sudah diuji tahap 04.

---

## 7. Bukti pengujian aktual (2026-12-14)

- Build aplikasi dan tes: `g++ -std=c++17 -Wall -Wextra -pedantic -O2 ...` → exit 0,
  log build 0 byte (tanpa warning/error).
- `./build/test_stage09` → `checks=42 failures=0`, `RESULT: PASS`.
- ASan/UBSan: `./build/test_stage09_san` → `RESULT: PASS`, tanpa error/leak.
- `./build/k15_app --demo09` → riwayat 3 aksi LIFO (DELETE/UPDATE/ADD), 3 undo
  berurutan, `count 30 -> 30`, round-trip 30 record `sama=ya`, load file tidak ada
  ditolak dan count tetap 30.
- Menu: tambah → riwayat top ADD → undo ADD → simpan 30 → muat transactional 30 →
  undo LOAD dilaporkan non-undo → keluar tanpa crash.
- Regresi: `test_stage04` 81/81, `test_stage05` 33/33, `test_stage06` 53/53,
  `test_stage07` 51/51, `test_stage08` 30/30 — semua `PASS`.
