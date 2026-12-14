# 02 — Desain IPO, Pseudocode, Flowchart, dan Kompleksitas

**Kelompok:** K15 — Optimalisasi Distribusi Pupuk  
**Tahap:** Praktik 02 (desain; belum ada coding aplikasi)  
**Acuan:** `00_README.md`, `PROJECT_SPEC.md`, `01_analisis_spesifikasi.md`

## 1. Sumber dan catatan ketersediaan

| Sumber | Ketersediaan | Tindakan |
|---|---|---|
| Dokumen pembagian kelompok | Tidak tersedia di workspace | Identitas K15 dan tema dipakai dari spesifikasi tertulis. |
| Workbook data dictionary | Tidak tersedia di workspace | Definisi indikator/bobot/arah/rubrik disalin dari `PROJECT_SPEC.md` dan `01_analisis_spesifikasi.md`. Tidak ada nilai yang dikarang. |

Pencarian dilakukan pada workspace (`/workspaces`) untuk `.xlsx`, `.xls`, `.csv`, dan nama berisi "kelompok", "dictionary", "pembagian", "data buku"; **tidak ada hasil**. Asumsi turunan ditandai eksplisit (Bagian 5 dan 6).

---

## 2. IPO keseluruhan

| Komponen | Isi |
|---|---|
| **Input** | Dataset sintetis tepat 30 record fiktif (seed default `42`). Field per record: `id`, `nama_lokasi`, `kebutuhan_pupuk_kg` (kg/periode), `luas_lahan_ha` (ha), `tahap_pertumbuhan` (awal/vegetatif/generatif/pascapanen), `stok_pupuk_kg`, `jarak_km`, `urgensi_level` (0–4). Input menu pengguna: pilihan menu, data tambah/ubah, kata kunci/ID pencarian, konfirmasi hapus/simpan. |
| **Proses** | 1) Muat/bangkitkan 30 data sintetis (seed 42). 2) Validasi field dan tetapkan status `VALID`/`DATA_INCOMPLETE`/`INVALID`. 3) Simpan record pada Linked List manual (node berisi `Candidate`; akses via pointer). 4) Untuk record `VALID`: hitung defisit = `max(0, kebutuhan - stok)`, konversi skor indikator M1/M2 (BENEFIT/COST/URGENCY/CATEGORY), normalisasi min–maks antar record `VALID` dalam satu dataset/skenario, agregasi `M1 = Σ(bobot/100*skor)`, `M2 = Σ(bobot/100*skor)`, `S = 0.50*M1 + 0.50*M2`. 5) Selection Sort manual menurun berdasarkan `S` untuk ranking (hanya `VALID`). 6) Linear Search manual untuk cari berdasarkan ID/nama. 7) Stack LIFO manual mencatat aksi CRUD untuk undo. 8) Simpan/muat berkas teks. 9) Tampilkan call stack melalui fungsi bertingkat. |
| **Output** | Daftar record + status; nilai indikator/skor M1, M2, S (tampil 2 desimal); ranking record `VALID`; hasil pencarian; pesan validasi/error; riwayat aksi/hasil undo; ringkasan statistik; file data/riwayat; log/bukti call stack. Record `DATA_INCOMPLETE`/`INVALID` dilaporkan tetapi tidak masuk ranking. |

---

## 3. IPO per modul

### 3.1 M1 — Kebutuhan

| Komponen | Isi |
|---|---|
| **Input** | Record `VALID`: `kebutuhan_pupuk_kg`, `luas_lahan_ha`, `tahap_pertumbuhan`, `stok_pupuk_kg` (untuk defisit). Statistik dataset `VALID`: min/max defisit, min/max luas lahan. |
| **Proses** | Hitung `defisit = max(0, kebutuhan_pupuk_kg - stok_pupuk_kg)`. Skor kebutuhan (50%, URGENCY/BENEFIT): normalisasi min–maks defisit. Skor luas lahan (30%, BENEFIT): normalisasi min–maks luas. Skor tahap pertumbuhan (20%, CATEGORY): awal=60, vegetatif=100, generatif=80, pascapanen=0. Jika `max==min` pada indikator numerik, skor=50 untuk semua record `VALID`. Agregasi: `M1 = 0.50*skor_kebutuhan + 0.30*skor_luas + 0.20*skor_tahap`. |
| **Output** | `skor_kebutuhan`, `skor_luas`, `skor_tahap`, `M1` (internal presisi penuh; tampil 2 desimal). |

### 3.2 M2 — Distribusi

| Komponen | Isi |
|---|---|
| **Input** | Record `VALID`: `stok_pupuk_kg`, `kebutuhan_pupuk_kg`, `jarak_km`, `urgensi_level`. Statistik dataset `VALID`: min/max rasio stok/kebutuhan, min/max jarak. |
| **Proses** | Hitung `rasio = stok_pupuk_kg / kebutuhan_pupuk_kg` (kebutuhan > 0 dijamin validasi). Skor rasio (50%, COST): `100*(max-rasio)/(max-min)`. Skor jarak (30%, COST): `100*(max-jarak)/(max-min)`. Skor urgensi (20%, URGENCY ordinal): 0→0, 1→25, 2→50, 3→75, 4→100. Jika `max==min` pada indikator numerik, skor=50. Agregasi: `M2 = 0.50*skor_rasio + 0.30*skor_jarak + 0.20*skor_urgensi`. |
| **Output** | `rasio`, `skor_rasio`, `skor_jarak`, `skor_urgensi`, `M2` (internal presisi penuh; tampil 2 desimal). |

### 3.3 Skor akhir dan ranking

| Komponen | Isi |
|---|---|
| **Input** | `M1`, `M2` dari record `VALID`. |
| **Proses** | `S = 0.50*M1 + 0.50*M2`. Kumpulkan pointer/indeks record `VALID` ke daftar ranking. Selection Sort manual menurun berdasarkan `S` (tie-breaker: defisit lebih besar, lalu ID lebih kecil). Beri peringkat 1..N. |
| **Output** | Tabel ranking `VALID`; jumlah valid/incomplete/invalid; pesan bahwa non-VALID tidak diranking. |

---

## 4. Struktur data

### 4.1 `Candidate` (record utama)

```text
struct Candidate {
    string id;                  // unik, mis. "K15-001"
    string nama_lokasi;         // fiktif
    double kebutuhan_pupuk_kg;  // kg/periode, > 0
    double luas_lahan_ha;       // ha, > 0
    string tahap_pertumbuhan;   // awal|vegetatif|generatif|pascapanen
    double stok_pupuk_kg;       // >= 0
    double jarak_km;            // >= 0
    int    urgensi_level;       // 0-4
    string status;              // VALID | DATA_INCOMPLETE | INVALID
    string alasan_status;       // penjelasan singkat

    // nilai turunan/hasil (diisi saat hitung, hanya bermakna untuk VALID)
    double defisit_kg;
    double rasio_stok;
    double skor_kebutuhan;
    double skor_luas;
    double skor_tahap;
    double skor_rasio;
    double skor_jarak;
    double skor_urgensi;
    double m1;
    double m2;
    double skor_akhir;
}
```

Catatan: field numerik yang tidak diketahui saat input dapat direpresentasikan dengan sentinel (mis. `NaN`/flag boolean pendamping) agar status `DATA_INCOMPLETE` dapat dibedakan dari nilai 0. Keputusan representasi final ditetapkan saat implementasi, tanpa mengubah makna status.

### 4.2 `Node` (Linked List manual)

```text
struct Node {
    Candidate data;
    Node* next;
};
```

- `head` bertipe `Node*` adalah pintu masuk list.
- List menyimpan seluruh 30 record (termasuk non-VALID) agar dapat ditampilkan/diperbaiki.
- Operasi: `insertBack(head, data)`, `insertAfter`, `deleteById(head, id)`, `findById(head, id)`, `traverse(head)`, `destroyList(head)`.
- `deleteById` mengembalikan data terhapus (untuk undo) dan memperbarui pointer dengan benar (`prev->next = cur->next; delete cur;`).

### 4.3 Daftar ranking (array/vector pointer)

```text
vector<Candidate*> ranking; // atau array pointer berukuran jumlah VALID
```

- Berisi pointer ke `Candidate` milik node yang berstatus `VALID` saja.
- Selection Sort menukar pointer (atau menukar isi melalui pointer sesuai kebutuhan), menunjukkan penggunaan pointer secara nyata.
- Tidak memakai `std::sort`.

### 4.4 Stack LIFO manual (riwayat/undo)

```text
struct Action {
    string jenis;       // ADD | UPDATE | DELETE
    Candidate before;   // snapshot sebelum aksi (untuk UPDATE/DELETE)
    Candidate after;    // snapshot sesudah aksi (untuk ADD/UPDATE)
}

struct ActionStack {
    Action items[MAX_STACK];
    int top;            // -1 jika kosong
};
```

- Operasi: `push(stack, action)`, `pop(stack)`, `peek(stack)`, `isEmpty(stack)`, `isFull(stack)`.
- `push/pop/peek/isEmpty` O(1).
- Undo: pop aksi terakhir, lalu balikkan efeknya pada Linked List.

---

## 5. Penggunaan Pointer dan Linked List (desain)

| Kebutuhan | Rancangan penggunaan |
|---|---|
| Penyimpanan utama | Linked List manual: `Node* head = nullptr;` setiap record berada di node heap (`new Node`). |
| Traversal | `Node* cur = head; while (cur != nullptr) { ... cur = cur->next; }`. |
| Tambah | Alokasi node baru; jika list kosong `head = newNode`, else traversal ke tail lalu `tail->next = newNode`. |
| Cari | `findById` mengembalikan `Node*` (atau `nullptr`) agar pemanggil dapat membaca/mengubah data langsung. |
| Ubah | Setelah node ditemukan, field diubah melalui pointer ke node/data. |
| Hapus | Simpan `prev` dan `cur`; sambung `prev->next = cur->next`; `delete cur`; tangani kasus hapus head. |
| Swap saat sorting | `swapRecord(Candidate* a, Candidate* b)` menukar isi record; Selection Sort memanggilnya saat perlu. |
| Agregasi | Fungsi hitung menerima `Candidate*`/referensi untuk memperbarui field skor tanpa salin berlebihan. |
| Call stack demo | Fungsi bertingkat meneruskan pointer record/list secara eksplisit. |

Semua alokasi `new` harus memiliki pasangan pelepasan (`delete`/`destroyList`) saat keluar program.

---

## 6. Menu aplikasi (rencana)

```text
=== K15 - Optimalisasi Distribusi Pupuk ===
1. Muat/bangkitkan 30 data sintetis (seed 42)
2. Tampilkan semua data
3. Tambah data
4. Ubah data
5. Hapus data
6. Cari data (ID/nama)
7. Hitung skor M1, M2, dan Skor Akhir
8. Tampilkan ranking prioritas (VALID saja)
9. Undo aksi terakhir
10. Simpan data ke file
11. Muat data dari file
0. Keluar
Pilih menu:
```

Aturan menu:
- Input menu non-angka/di luar rentang → pesan error, kembali ke menu.
- Menu 7/8 sebelum data ada → pesan "Data belum tersedia".
- Ranking hanya menampilkan `VALID`; jumlah `DATA_INCOMPLETE`/`INVALID` ditampilkan terpisah.
- Menu 0 melepaskan memori linked list sebelum keluar.

---

## 7. Validasi, error handling, dan aturan ranking

### 7.1 Validasi field

| Field | Aturan | Jika gagal |
|---|---|---|
| `id` | tidak kosong, unik | kosong → `DATA_INCOMPLETE`; duplikat → tolak input/`INVALID` sesuai konteks |
| `nama_lokasi` | tidak kosong | `DATA_INCOMPLETE` |
| `kebutuhan_pupuk_kg` | numerik, > 0 | kosong/tidak diketahui → `DATA_INCOMPLETE`; <=0/non-numerik → `INVALID` |
| `luas_lahan_ha` | numerik, > 0 | kosong → `DATA_INCOMPLETE`; <=0 → `INVALID` |
| `tahap_pertumbuhan` | awal/vegetatif/generatif/pascapanen (case-insensitive) | kosong → `DATA_INCOMPLETE`; nilai lain → `INVALID` |
| `stok_pupuk_kg` | numerik, >= 0 | kosong → `DATA_INCOMPLETE`; <0 → `INVALID` |
| `jarak_km` | numerik, >= 0 | kosong → `DATA_INCOMPLETE`; <0 → `INVALID` |
| `urgensi_level` | integer 0–4 | kosong → `DATA_INCOMPLETE`; di luar rentang → `INVALID` |

### 7.2 Penentuan status

```text
jika ada field wajib kosong/tidak diketahui -> DATA_INCOMPLETE
else jika ada field di luar rentang/domain   -> INVALID
else                                          -> VALID
```

`DATA_INCOMPLETE` dievaluasi lebih dulu. `alasan_status` menyebut field bermasalah.

### 7.3 Error handling

- Input numerik gagal parse: bersihkan state input, tampilkan pesan, minta ulang/tolak aksi.
- ID tidak ditemukan saat ubah/hapus/cari: tampilkan "data tidak ditemukan".
- Hapus/undo pada list/stack kosong: tampilkan pesan aman.
- File gagal dibuka: tampilkan error, jangan crash, jangan ubah data yang sudah ada di memori.
- Pembagian saat normalisasi: jika `max==min`, skor 50 dan catat keterangan.
- Rasio: `kebutuhan_pupuk_kg` harus > 0 untuk `VALID`; record dengan kebutuhan <=0 menjadi `INVALID` sehingga pembagian nol tidak terjadi pada record yang dihitung.

### 7.4 Aturan ranking

- Hanya record berstatus `VALID` yang dihitung dan masuk ranking.
- Urutan menurun berdasarkan `S` (prioritas lebih tinggi = `S` lebih besar).
- Tie-breaker: defisit lebih besar lebih prioritas; jika masih sama, `id` leksikografis naik.
- `DATA_INCOMPLETE` dan `INVALID` ditampilkan pada laporan terpisah dengan alasan.
- Skor internal tidak dibulatkan sebelum agregasi; tampilan 2 desimal.

---

## 8. Pseudocode

### 8.1 Alur utama

```text
FUNCTION main()
    head <- NULL
    stack.top <- -1
    seed <- 42
    REPEAT
        tampilkanMenu()
        pilih <- bacaInputMenu()
        SWITCH pilih
            CASE 1: head <- menuGenerateData(head, seed, stack)
            CASE 2: tampilkanSemua(head)
            CASE 3: head <- menuTambah(head, stack)
            CASE 4: menuUbah(head, stack)
            CASE 5: head <- menuHapus(head, stack)
            CASE 6: menuCari(head)
            CASE 7: hitungSemuaSkor(head)
            CASE 8: tampilkanRanking(head)
            CASE 9: head <- undoAksi(head, stack)
            CASE 10: simpanKeFile(head)
            CASE 11: head <- muatDariFile(head, stack)
            CASE 0: tampilkan "Keluar"
            DEFAULT: tampilkan "Pilihan tidak valid"
        END SWITCH
    UNTIL pilih == 0
    destroyList(head)
END FUNCTION
```

### 8.2 Input/validasi

```text
FUNCTION tentukanStatus(c: Candidate) -> string
    IF adaFieldWajibKosong(c) THEN
        c.alasan_status <- "field wajib kosong/tidak diketahui"
        RETURN "DATA_INCOMPLETE"
    END IF
    IF c.kebutuhan_pupuk_kg <= 0 OR c.luas_lahan_ha <= 0 OR c.stok_pupuk_kg < 0
       OR c.jarak_km < 0 OR c.urgensi_level < 0 OR c.urgensi_level > 4
       OR NOT tahapValid(c.tahap_pertumbuhan) OR idKosong(c.id) THEN
        c.alasan_status <- "nilai di luar rentang/domain"
        RETURN "INVALID"
    END IF
    c.alasan_status <- "-"
    RETURN "VALID"
END FUNCTION
```

### 8.3 Hitung skor (call stack bertingkat)

```text
FUNCTION hitungSemuaSkor(head: Node*)
    kumpulkanStatistikValid(head, stats)          // min/max defisit, luas, rasio, jarak
    cur <- head
    WHILE cur != NULL DO
        IF cur.data.status == "VALID" THEN
            computeScore(&cur.data, stats)         // level 1
        END IF
        cur <- cur.next
    END WHILE
END FUNCTION

FUNCTION computeScore(p: Candidate*, stats)
    computeM1(p, stats)                            // level 2
    computeM2(p, stats)                            // level 2
    p.skor_akhir <- 0.50 * p.m1 + 0.50 * p.m2
END FUNCTION

FUNCTION computeM1(p: Candidate*, stats)
    p.defisit_kg <- max(0, p.kebutuhan_pupuk_kg - p.stok_pupuk_kg)
    p.skor_kebutuhan <- normalizeBenefit(p.defisit_kg, stats.minDefisit, stats.maxDefisit) // level 3
    p.skor_luas <- normalizeBenefit(p.luas_lahan_ha, stats.minLuas, stats.maxLuas)         // level 3
    p.skor_tahap <- scoreStage(p.tahap_pertumbuhan)                                        // level 3
    p.m1 <- 0.50*p.skor_kebutuhan + 0.30*p.skor_luas + 0.20*p.skor_tahap
END FUNCTION

FUNCTION computeM2(p: Candidate*, stats)
    p.rasio_stok <- p.stok_pupuk_kg / p.kebutuhan_pupuk_kg
    p.skor_rasio <- normalizeCost(p.rasio_stok, stats.minRasio, stats.maxRasio)
    p.skor_jarak <- normalizeCost(p.jarak_km, stats.minJarak, stats.maxJarak)
    p.skor_urgensi <- p.urgensi_level * 25
    p.m2 <- 0.50*p.skor_rasio + 0.30*p.skor_jarak + 0.20*p.skor_urgensi
END FUNCTION

FUNCTION normalizeBenefit(x, min, max) -> double
    IF max == min THEN RETURN 50.0 END IF
    RETURN 100.0 * (x - min) / (max - min)
END FUNCTION

FUNCTION normalizeCost(x, min, max) -> double
    IF max == min THEN RETURN 50.0 END IF
    RETURN 100.0 * (max - x) / (max - min)
END FUNCTION

FUNCTION scoreStage(tahap) -> double
    SWITCH lower(tahap)
        CASE "awal": RETURN 60.0
        CASE "vegetatif": RETURN 100.0
        CASE "generatif": RETURN 80.0
        CASE "pascapanen": RETURN 0.0
        DEFAULT: RETURN 0.0   // seharusnya sudah tertangkap sebagai INVALID
    END SWITCH
END FUNCTION
```

### 8.4 Selection Sort manual (ranking)

```text
FUNCTION selectionSortRanking(arr: array of Candidate*, n)
    FOR i <- 0 TO n-2 DO
        best <- i
        FOR j <- i+1 TO n-1 DO
            IF lebihPrioritas(arr[j], arr[best]) THEN
                best <- j
            END IF
        END FOR
        IF best != i THEN
            swapPointerRecord(arr[i], arr[best])   // memakai pointer/swap
        END IF
    END FOR
END FUNCTION

FUNCTION lebihPrioritas(a: Candidate*, b: Candidate*) -> bool
    IF a.skor_akhir != b.skor_akhir THEN RETURN a.skor_akhir > b.skor_akhir END IF
    IF a.defisit_kg != b.defisit_kg THEN RETURN a.defisit_kg > b.defisit_kg END IF
    RETURN a.id < b.id
END FUNCTION
```

### 8.5 Linear Search manual

```text
FUNCTION linearSearchById(head: Node*, key) -> Node*
    cur <- head
    WHILE cur != NULL DO
        IF cur.data.id == key THEN
            RETURN cur
        END IF
        cur <- cur.next
    END WHILE
    RETURN NULL
END FUNCTION

FUNCTION linearSearchByName(head: Node*, key) -> Node*
    cur <- head
    WHILE cur != NULL DO
        IF containsIgnoreCase(cur.data.nama_lokasi, key) THEN
            RETURN cur   // varian daftar: kumpulkan semua hasil
        END IF
        cur <- cur.next
    END WHILE
    RETURN NULL
END FUNCTION
```

### 8.6 CRUD Linked List + Stack undo

```text
FUNCTION tambahRecord(head: Node*, stack, input)
    c <- buatCandidateDariInput(input)
    c.status <- tentukanStatus(c)
    nodeBaru <- new Node(c, NULL)
    head <- insertBack(head, nodeBaru)
    push(stack, Action("ADD", empty, c))
    RETURN head
END FUNCTION

FUNCTION hapusRecord(head: Node*, id, stack) -> Node*
    target <- linearSearchById(head, id)
    IF target == NULL THEN tampilkan "Tidak ditemukan"; RETURN head END IF
    push(stack, Action("DELETE", target.data, empty))
    head <- deleteNodeById(head, id)
    RETURN head
END FUNCTION

FUNCTION undoAksi(head: Node*, stack) -> Node*
    IF isEmpty(stack) THEN tampilkan "Riwayat kosong"; RETURN head END IF
    aksi <- pop(stack)
    IF aksi.jenis == "ADD" THEN head <- deleteNodeById(head, aksi.after.id)
    ELSE IF aksi.jenis == "DELETE" THEN head <- insertBack(head, new Node(aksi.before,NULL))
    ELSE IF aksi.jenis == "UPDATE" THEN replaceById(head, aksi.before.id, aksi.before)
    END IF
    RETURN head
END FUNCTION
```

### 8.7 Simpan/muat file

```text
FUNCTION simpanKeFile(head, path)
    buka file untuk tulis
    IF gagal THEN tampilkan error; RETURN END IF
    cur <- head
    WHILE cur != NULL DO
        tulis satu baris CSV/TSV field Candidate
        cur <- cur.next
    END WHILE
    tutup file
END FUNCTION

FUNCTION muatDariFile(head, path, stack) -> Node*
    buka file untuk baca
    IF gagal THEN tampilkan error; RETURN head END IF
    listBaru <- NULL
    WHILE masih ada baris DO
        c <- parseBaris(baris)
        c.status <- tentukanStatus(c)
        listBaru <- insertBack(listBaru, new Node(c,NULL))
    END WHILE
    IF jumlahRecord(listBaru) != 30 THEN tampilkan peringatan jumlah tidak sesuai END IF
    destroyList(head); resetStack(stack)
    RETURN listBaru
END FUNCTION
```

---

## 9. Flowchart Mermaid

### 9.1 Alur utama

```mermaid
flowchart TD
    A([Mulai]) --> B[Inisialisasi head=NULL, stack kosong, seed=42]
    B --> C[Tampilkan menu]
    C --> D{Pilihan}
    D -->|1| E[Generate/muat 30 data sintetis]
    D -->|2| F[Tampilkan semua record + status]
    D -->|3| G[Tambah record]
    D -->|4| H[Ubah record]
    D -->|5| I[Hapus record]
    D -->|6| J[Cari record]
    D -->|7| K[Hitung skor M1/M2/S]
    D -->|8| L[Ranking VALID]
    D -->|9| M[Undo aksi terakhir]
    D -->|10| N[Simpan ke file]
    D -->|11| O[Muat dari file]
    D -->|0| P[destroyList & keluar]
    D -->|lain| Q[Pesan pilihan tidak valid]
    E --> C
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
    M --> C
    N --> C
    O --> C
    Q --> C
    P --> R([Selesai])
```

### 9.2 Input dan validasi record

```mermaid
flowchart TD
    A([Mulai input/ambil record]) --> B{Ada field wajib kosong/tidak diketahui?}
    B -->|Ya| C[Set status=DATA_INCOMPLETE\nisi alasan_status]
    B -->|Tidak| D{Semua nilai dalam rentang/domain?}
    D -->|Tidak| E[Set status=INVALID\nisi alasan_status]
    D -->|Ya| F[Set status=VALID\nalasan_status='-']
    C --> G[Simpan record ke node]
    E --> G
    F --> G
    G --> H([Selesai])
```

### 9.3 Hitung skor dan agregasi

```mermaid
flowchart TD
    A([Mulai hitung]) --> B{head kosong?}
    B -->|Ya| Z[Tampilkan: data belum tersedia]
    B -->|Tidak| C[Scan list VALID: hitung min/max defisit, luas, rasio, jarak]
    C --> D[cur = head]
    D --> E{cur != NULL?}
    E -->|Tidak| Y[Tampilkan ringkasan hitung]
    E -->|Ya| F{status VALID?}
    F -->|Tidak| X[cur = cur.next]
    F -->|Ya| G[computeScore(cur.data)\ncall stack: computeM1/computeM2/normalize/scoreStage]
    G --> H[S = 0.50*M1 + 0.50*M2]
    H --> X
    X --> E
    Y --> W([Selesai])
    Z --> W
```

### 9.4 Sorting/ranking

```mermaid
flowchart TD
    A([Mulai ranking]) --> B[Kumpulkan pointer record VALID ke array ranking]
    B --> C{jumlah VALID > 0?}
    C -->|Tidak| D[Tampilkan: tidak ada record VALID untuk ranking]
    C -->|Ya| E[Selection Sort menurun berdasarkan S\ntie-breaker: defisit desc, id asc]
    E --> F[Tampilkan peringkat 1..N\nskor tampil 2 desimal]
    F --> G[Tampilkan jumlah DATA_INCOMPLETE/INVALID]
    D --> H([Selesai])
    G --> H
```

### 9.5 Searching

```mermaid
flowchart TD
    A([Mulai cari]) --> B[Baca kunci ID/nama]
    B --> C[cur = head]
    C --> D{cur != NULL?}
    D -->|Tidak| E[Tampilkan: data tidak ditemukan]
    D -->|Ya| F{cocok dengan kunci?}
    F -->|Ya| G[Tampilkan record ditemukan]
    F -->|Tidak| H[cur = cur.next]
    H --> D
    G --> I([Selesai])
    E --> I
```

### 9.6 Penyimpanan (simpan/muat)

```mermaid
flowchart TD
    A([Mulai simpan/muat]) --> B{Mode}
    B -->|Simpan| C[Buka file tulis]
    C --> D{Berhasil buka?}
    D -->|Tidak| E[Tampilkan error file]
    D -->|Ya| F[cur=head; tulis tiap baris]
    F --> G[Tutup file\nTampilkan sukses]
    B -->|Muat| H[Buka file baca]
    H --> I{Berhasil buka?}
    I -->|Tidak| E
    I -->|Ya| J[Parse baris, validasi status, buat list baru]
    J --> K{Jumlah = 30?}
    K -->|Tidak| L[Tampilkan peringatan jumlah]
    K -->|Ya| M[Ganti list lama, reset stack]
    L --> M
    M --> N[Tampilkan sukses muat]
    E --> O([Selesai])
    G --> O
    N --> O
```

---

## 10. Analisis kompleksitas

Notasi: `n` = jumlah record dalam list (target 30), `k` = jumlah record `VALID` (`k <= n`), `m` = jumlah aksi dalam stack.

| Operasi | Struktur/Algoritma | Waktu | Ruang tambahan | Keterangan |
|---|---|---:|---:|---|
| Tampilkan semua | Traversal Linked List | O(n) | O(1) | Kunjungi tiap node sekali. |
| Tambah (insert back) | Linked List | O(n) | O(1) | O(n) karena traversal ke tail; bisa O(1) jika simpan pointer tail. |
| Cari by ID/nama | Linear Search manual | O(n) | O(1) | Periksa node satu per satu sampai ketemu/akhir. |
| Ubah | Linear Search + update | O(n) | O(1) | Cari node lalu ubah field. |
| Hapus by ID | Linear Search + unlink | O(n) | O(1) | Cari node, perbaiki pointer, `delete` node. |
| Kumpulkan statistik min/max | Traversal list | O(n) | O(1) | Scan record `VALID`. |
| Hitung skor semua | Traversal + rumus konstanta per record | O(n) | O(1) | Setelah min/max diketahui. |
| Ranking | Selection Sort manual | O(k^2) | O(k) | Array/pointer berisi record `VALID`; dua loop bersarang. |
| Push stack | Stack LIFO manual | O(1) | O(1) | Tambah di `top+1`. |
| Pop stack | Stack LIFO manual | O(1) | O(1) | Ambil dari `top`, lalu `top--`. |
| Peek/top | Stack LIFO manual | O(1) | O(1) | Baca elemen `top` tanpa hapus. |
| Undo | Pop + operasi list | O(1) untuk pop, O(n) untuk balikkan aksi list | O(1) | Pembalikan ADD/DELETE/UPDATE butuh cari/insert/delete list. |
| Simpan file | Traversal list | O(n) | O(1) | Tulis satu baris per record. |
| Muat file | Baca + insert | O(n) atau O(n^2) | O(n) | O(n^2) jika insert back tanpa tail; O(n) jika pakai tail pointer. |
| Destroy list | Traversal + delete | O(n) | O(1) | Bebaskan semua node. |

Catatan kompleksitas:
- Selection Sort dipilih karena sederhana dan mudah ditunjukkan manual; untuk n=30 biaya O(n^2) masih kecil dan sesuai konteks praktikum.
- Linear Search dipilih karena struktur data utama Linked List/array kecil tanpa indeks terurut khusus; sesuai materi dan mudah diaudit.
- Stack LIFO memenuhi O(1) untuk `push`/`pop`/`peek` karena akses langsung indeks `top`.
- Implementasi final harus mencatat asumsi insert-back (dengan/ tanpa tail) agar analisis tetap akurat.

---

## 11. Rencana demonstrasi Call Stack

Jalur pemanggilan bertingkat yang akan ditunjukkan (contoh menu hitung/ranking):

```text
main()
  -> tampilkanRanking()
    -> hitungSemuaSkor(head)
      -> computeScore(candidate*)
        -> computeM1(candidate*, stats)
          -> normalizeBenefit(...)
          -> normalizeBenefit(...)
          -> scoreStage(...)
        -> computeM2(candidate*, stats)
          -> normalizeCost(...)
          -> normalizeCost(...)
    -> selectionSortRanking(arr, n)
      -> lebihPrioritas(a, b)
      -> swapPointerRecord(a, b)
```

Bukti dapat berupa output terformat/log debug yang menampilkan masuk/keluar fungsi saat mode demo.

---

## 12. Batasan desain (tahap 02)

- Belum ada source code aplikasi C++17 pada tahap ini.
- Belum ada generator dataset, CRUD, sorting/searching, scoring, stack, atau file handling yang diimplementasikan.
- Belum ada pengujian build/run; status pengujian tahap ini: **NOT RUN** (tidak ada kode yang dieksekusi).
- Formula/bobot/rubrik tetap sesuai `PROJECT_SPEC.md`.
- Demo web (tahap lanjut) tidak boleh mengklaim menjalankan binary C++17.
- Semua pekerjaan tetap full gratis; tidak ada commit/push/publikasi.

*Disiapkan untuk Praktik 02 — K15 Optimalisasi Distribusi Pupuk.*