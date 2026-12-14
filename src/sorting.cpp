// K15 - Implementasi Selection Sort manual.
#include "sorting.h"

namespace k15 {

bool isBetterForRanking(const Candidate& a, const Candidate& b) {
    if (a.skor_akhir != b.skor_akhir) {
        return a.skor_akhir > b.skor_akhir;
    }
    if (a.m1 != b.m1) {
        return a.m1 > b.m1;
    }
    if (a.defisit_kg != b.defisit_kg) {
        return a.defisit_kg > b.defisit_kg;
    }
    return a.id < b.id;
}

void swapRecord(Candidate* a, Candidate* b) {
    if (a == nullptr || b == nullptr || a == b) return;
    const Candidate tmp = *a;
    *a = *b;
    *b = tmp;
}

void selectionSortByRanking(Candidate* arr, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int best = i;
        for (int j = i + 1; j < n; ++j) {
            if (isBetterForRanking(arr[j], arr[best])) {
                best = j;
            }
        }
        if (best != i) {
            swapRecord(&arr[i], &arr[best]);
        }
    }
}

void selectionSortByDeficit(Candidate* arr, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int best = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j].defisit_kg > arr[best].defisit_kg ||
                (arr[j].defisit_kg == arr[best].defisit_kg && arr[j].id < arr[best].id)) {
                best = j;
            }
        }
        if (best != i) {
            swapRecord(&arr[i], &arr[best]);
        }
    }
}

} // namespace k15
