// K15 - Sorting manual (Selection Sort). Tanpa std::sort.
#ifndef K15_SORTING_H
#define K15_SORTING_H

#include "candidate.h"

namespace k15 {

// Selection Sort manual: urutkan array pointer Candidate* menurun berdasarkan
// kriteria prioritas ranking (sesuai tahap 05):
// 1) skor_akhir menurun
// 2) jika sama, m1 menurun
// 3) jika masih sama, id menaik (lexicographic)
// Tukar seluruh record (di sini tukar pointer).
void selectionSortByRanking(Candidate** arr, int n);

} // namespace k15

#endif // K15_SORTING_H