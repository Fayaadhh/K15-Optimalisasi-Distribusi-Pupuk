# AGENTS.md — Aturan Kerja OpenCode untuk K15

**Proyek:** K15 — Optimalisasi Distribusi Pupuk
**Implementasi utama:** C++17 console
**Dokumen acuan:** `00_README.md`, `01_analisis_spesifikasi.md` … `12_dokumentasi_demo_audit.md`, `PROJECT_SPEC.md`

---

## 1. Batas keras (tidak boleh dilanggar)

1. **Hanya Big Pickle melalui OpenCode.** Jangan memakai, menawarkan, mengonfigurasi, atau berpindah ke provider/model AI lain, termasuk fallback/auto-switch.
2. **FULL STOP** jika Big Pickle mencapai limit/kuota, rate limit, tidak tersedia, meminta upgrade/pembayaran/API key berbayar, atau status gratis tidak pasti. Jangan retry berulang, jangan pindah model, jangan membuat akun/layanan baru.
3. **Full gratis.** Jangan membeli API, mengaktifkan billing, memasukkan kartu kredit, upgrade, atau memakai hosting/database/domain berbayar.
4. Kuota Codespaces/GitHub Pages hanya boleh dipakai dalam batas gratis. Jika berisiko biaya atau habis, hentikan dan laporkan.
5. **Tanpa persetujuan eksplisit**, jangan melakukan `git commit`, `git push`, mengubah visibility repository, atau memublikasikan GitHub Pages.
6. Jangan menaruh token, password, API key, secret, atau kredensial di source, konfigurasi, README, commit, atau repository.
7. Dataset wajib **tepat 30 record sintetis**, seluruhnya fiktif. Jangan memakai data pribadi/nyata.

---

## 2. Alur kerja

1. Baca `00_README.md` dan `PROJECT_SPEC.md` sebelum mengerjakan tahap apa pun.
2. Kerjakan **satu tahap per prompt**, berurutan 01 → 12. Jangan melompati atau menggabungkan tahap tanpa instruksi.
3. Baca file proyek yang relevan sebelum mengubahnya. Jangan menimpa pekerjaan yang sudah ada tanpa memeriksa isi.
4. Ubah hanya file yang diperlukan untuk tahap aktif. Jangan membuat ulang semua file tanpa alasan.
5. Perbarui `PROGRESS.md` setelah setiap tahap berdasarkan bukti aktual.
6. Laporkan: file dibuat/diubah, perintah dijalankan, hasil aktual, dan masalah yang belum selesai.
7. Hemat token: jangan mencetak seluruh dataset atau seluruh source ke percakapan; gunakan ringkasan/log file.

---

## 3. Aturan implementasi

1. Bahasa utama **C++17**, compiler `g++`, standard library.
2. Aplikasi console/menu teks yang kecil, modular, dapat dikompilasi, dijalankan, diuji, dan didemonstrasikan.
3. Jangan memakai `std::sort`, `std::find`, `std::list`, atau `std::stack` sebagai pengganti implementasi manual.
4. Enam materi RPS harus terintegrasi bermakna:
   - Sorting manual (mis. Selection Sort)
   - Searching manual (mis. Linear Search)
   - Pointer
   - Linked List manual
   - Stack LIFO manual
   - Call Stack melalui pemanggilan fungsi bertingkat
5. Simpan presisi internal; tampilkan skor 2 desimal. Jangan membulatkan nilai indikator sebelum agregasi.
6. Data kosong/tidak diketahui = `DATA_INCOMPLETE`, bukan skor 0. Nilai di luar rentang = `INVALID`. Hanya `VALID` yang dihitung dan diranking.
7. Jangan mengubah bobot, formula, atau rubrik pada `PROJECT_SPEC.md`.
8. Formula/bobot/rubrik adalah simulasi UAS; jangan menyebut output sebagai rekomendasi agronomi/klinis atau kebijakan resmi.
9. Python tidak boleh menjadi implementasi, generator, atau validator utama.
10. Demo web statis tidak boleh mengklaim menjalankan binary C++17.

---

## 4. Aturan bukti dan pengujian

1. Jangan mengklaim build/test berhasil jika belum benar-benar dijalankan.
2. Catat status `PASS`, `FAIL`, atau `NOT RUN` berdasarkan eksekusi nyata.
3. Simpan log ringkas (mis. `logs/`) dan catat perintah aktual.
4. Untuk parity web-vs-C++, gunakan minimal 5 test vector dan catat hasil aktual di `TEST_PARITY.md`.
5. Jika sebuah tahap gagal, perbaiki hanya selama Big Pickle masih tersedia gratis; jika tidak, FULL STOP dan catat di `PROGRESS.md`.

---

## 5. Aturan file dan git

1. Struktur dokumentasi mengikuti urutan prompt; jangan mengganti nama file acuan.
2. Jangan commit/push/publikasi tanpa izin eksplisit pengguna dan pemeriksaan tidak ada secret/data pribadi.
3. Jika publikasi diblokir, catat `PUBLISH_BLOCKED`/`DEPLOY_BLOCKED`/`NOT VERIFIED` secara jujur. Jangan mengarang URL atau status sukses.
4. Jangan mengubah visibility, permission, billing, atau pengaturan organisasi tanpa kewenangan.

---

## 6. Format pelaporan tiap tahap

Gunakan ringkasan singkat:

```text
Tahap: 0X — <nama>
File dibuat/diubah: <daftar>
Perintah: <perintah aktual>
Hasil: PASS/FAIL/NOT RUN + ringkas bukti
Masalah tersisa: <daftar atau "-">
Status PROGRESS.md: <status>
```
