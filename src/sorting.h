// K15 - Sorting manual (Selection Sort). Tanpa std::sort.
#ifndef K15_SORTING_H
#define K15_SORTING_H

#include "candidate.h"

namespace k15 {

// Perbandingan prioritas ranking (tahap 05):
// 1) skor_akhir menurun
// 2) m1 menurun
// 3) defisit_kg menurun (kriteria prioritas domain; spesifikasi proyek)
// 4) id menaik (lexicographic)
bool isBetterForRanking(const Candidate& a, const Candidate& b);

// Pertukaran seluruh isi record melalui pointer (materi Pointer).
void swapRecord(Candidate* a, Candidate* b);

// Selection Sort manual: urutkan array record menurun berdasarkan prioritas
// ranking. Menukar seluruh record (bukan hanya kunci).
void selectionSortByRanking(Candidate* arr, int n);

// Selection Sort manual alternatif berdasarkan defisit menurun, lalu id menaik.
void selectionSortByDeficit(Candidate* arr, int n);

} // namespace k15

#endif // K15_SORTING_H
