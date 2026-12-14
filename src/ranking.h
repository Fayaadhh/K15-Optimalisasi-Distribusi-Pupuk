// K15 - Ranking VALID dengan Selection Sort manual dan demonstrasi call stack runtime.
// Rantai pemanggilan nyata: showRanking -> buildRanking -> calculateScores -> computeDeficit.
#ifndef K15_RANKING_H
#define K15_RANKING_H

#include <iosfwd>
#include <vector>

#include "candidate.h"
#include "linked_list.h"

namespace k15 {

struct RankingResult {
    std::vector<Candidate> ranked; // hanya VALID, sudah terurut
    int total = 0;                 // seluruh record di list
    int valid = 0;                 // record VALID yang diranking
    int excluded = 0;              // DATA_INCOMPLETE + INVALID
};

// Bangun ranking dari record VALID. Defisit dihitung lewat rantai fungsi
// bertingkat. Jika trace tidak null, jejak masuk/keluar fungsi ditulis ke sana.
RankingResult buildRanking(const LinkedList& list, std::ostream* trace = nullptr);

// Cetak tabel ranking dan (opsional) jejak call stack runtime.
void showRanking(const LinkedList& list, std::ostream& os, std::ostream* trace = nullptr);

} // namespace k15

#endif // K15_RANKING_H
