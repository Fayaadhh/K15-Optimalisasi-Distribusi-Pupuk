// K15 - Simpan/muat CSV dengan escaping konsisten dan load transactional.
// Simpan menulis ke file sementara lalu rename agar file lama tidak rusak.
// Muat memvalidasi seluruh baris ke LinkedList sementara; data aktif hanya
// diganti jika seluruh file valid (semua record VALID, ID unik).

#ifndef K15_FILE_STORE_H
#define K15_FILE_STORE_H

#include <string>
#include <vector>

#include "linked_list.h"

namespace k15 {

struct FileIoResult {
    std::string path;
    bool ok = false;
    int records = 0;              // record tersimpan/termuat
    std::vector<std::string> errors;
};

// Simpan 30 record (atau isi list apa pun) ke CSV 11 kolom. Field teks yang
// mengandung koma/kutip di-escape dengan tanda kutip ganda.
FileIoResult saveCandidatesCsv(const std::string& path, const LinkedList& list);

// Muat CSV secara transactional. File tidak ditemukan, kosong, rusak, kolom
// kurang, ID duplikat, angka tidak sah, atau record non-VALID -> gagal dan
// list aktif TIDAK diubah.
FileIoResult loadCandidatesCsvTransactional(const std::string& path, LinkedList& target);

} // namespace k15

#endif // K15_FILE_STORE_H
