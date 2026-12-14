// K15 - Implementasi Selection Sort manual.
#include "sorting.h"

#include <algorithm>
#include <string>

namespace k15 {

bool isBetterForRanking(const Candidate* a, const Candidate* b) {
    // 1) skor_akhir menurun
    if (a->skor_akhir != b->skor_akhir) {
        return a->skor_akhir > b->skor_akhir;
    }
    // 2) jika sama, m1 menurun
    if (a->m1 != b->m1) {
        return a->m1 > b->m1;
    }
    // 3) id menaik
    return a->id < b->id;
}

void selectionSortByRanking(Candidate** arr, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int best = i;
        for (int j = i + 1; j < n; ++j) {
            if (isBetterForRanking(arr[j], arr[best])) {
                best = j;
            }
        }
        if (best != i) {
            Candidate* tmp = arr[i];
            arr[i] = arr[best];
            arr[best] = tmp;
        }
    }
}

} // namespace k15