// K15 - CSV loader dengan validasi per baris.
// Baris yang gagal diparse dilaporkan nomor barisnya dan tidak dimasukkan
// sebagai record parsial.

#ifndef K15_CSV_LOADER_H
#define K15_CSV_LOADER_H

#include <string>
#include <vector>

#include "linked_list.h"

namespace k15 {

struct CsvLoadReport {
    std::string path;
    int data_lines = 0;   // baris data (di luar header/kosong)
    int loaded = 0;       // record berhasil masuk list
    int skipped = 0;      // baris gagal/duplikat, tidak dimasukkan
    int duplicates = 0;   // subset dari skipped yang karena ID duplikat
    std::vector<std::string> errors;
};

// Memuat CSV format K15 (header 11 kolom). Jika clearBeforeLoad true,
// list lama dikosongkan sebelum memuat.
CsvLoadReport loadCandidatesCsv(const std::string& path, LinkedList& list,
                                bool clearBeforeLoad = true);

} // namespace k15

#endif // K15_CSV_LOADER_H
