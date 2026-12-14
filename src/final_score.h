// K15 - Integrasi M1 + M2 menjadi skor akhir dan ranking final (tahap 08).
// Formula final kelompok: S = 0.50*M1 + 0.50*M2.
// Hanya record VALID yang diberi skor akhir dan masuk ranking. Presisi internal
// penuh; pembulatan 2 desimal hanya untuk tampilan.
#ifndef K15_FINAL_SCORE_H
#define K15_FINAL_SCORE_H

#include <iosfwd>
#include <vector>

#include "candidate.h"
#include "linked_list.h"

namespace k15 {

constexpr double FINAL_M1_WEIGHT = 0.50;
constexpr double FINAL_M2_WEIGHT = 0.50;

// Skor akhir S = 0.50*M1 + 0.50*M2 (tanpa pembulatan).
double combineFinalScore(double m1, double m2);

struct FinalScoreSummary {
    std::vector<Candidate> all;              // seluruh record + skor komponen
    std::vector<Candidate> ranked;           // hanya VALID, sudah terurut
    std::vector<Candidate> excluded_records; // DATA_INCOMPLETE + INVALID
    int total = 0;
    int valid = 0;
    int excluded = 0;
};

// Hitung M1, M2, dan skor akhir untuk sekumpulan record. Status dievaluasi
// ulang; record non-VALID dipisahkan beserta alasannya.
FinalScoreSummary computeFinalScores(std::vector<Candidate> records);
FinalScoreSummary computeFinalScoresFromList(const LinkedList& list);

// Bangun ranking final dengan rantai call stack runtime:
// buildFinalRanking -> calculateFinalScores -> combineFinalScore.
// Jejak [enter]/[exit] ditulis ke trace bila tidak null (observer call stack).
FinalScoreSummary buildFinalRanking(const LinkedList& list, std::ostream* trace = nullptr);

// Cetak tabel ranking final, jumlah excluded, dan alasan non-VALID.
// Rantai: showFinalRanking -> buildFinalRanking -> calculateFinalScores ->
// combineFinalScore (call stack bertingkat, LIFO).
void showFinalRanking(const LinkedList& list, std::ostream& os, std::ostream* trace = nullptr);

// Tabel seluruh record: skor komponen M1/M2, skor akhir, dan status.
void printFinalScoreTable(std::ostream& os, const FinalScoreSummary& summary);

// Daftar record yang tidak masuk ranking beserta alasan statusnya.
void printExcludedReasons(std::ostream& os, const FinalScoreSummary& summary);

} // namespace k15

#endif // K15_FINAL_SCORE_H
