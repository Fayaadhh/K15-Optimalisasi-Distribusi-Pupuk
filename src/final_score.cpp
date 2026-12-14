// K15 - Implementasi integrasi M1 + M2, skor akhir, dan ranking final.
#include "final_score.h"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <string>

#include "m1.h"
#include "m2.h"
#include "sorting.h"

namespace k15 {
namespace {

const char* const STATUS_VALID = "VALID";

// Observer jejak call stack runtime (bukan struktur data CallStack palsu).
struct TraceScope {
    std::ostream* os;
    int depth;
    const char* name;

    TraceScope(std::ostream* trace, int level, const char* fn)
        : os(trace), depth(level), name(fn) {
        if (os != nullptr) {
            *os << std::string(static_cast<std::size_t>(depth) * 2, ' ')
                << "[enter] " << name << '\n';
        }
    }

    ~TraceScope() {
        if (os != nullptr) {
            *os << std::string(static_cast<std::size_t>(depth) * 2, ' ')
                << "[exit ] " << name << '\n';
        }
    }
};

double applyFinalScore(Candidate& c, int depth, std::ostream* trace) {
    TraceScope scope(trace, depth, "combineFinalScore");
    return combineFinalScore(c.m1, c.m2);
}

void calculateFinalScores(std::vector<Candidate>& records, int depth, std::ostream* trace) {
    TraceScope scope(trace, depth, "calculateFinalScores");
    // M1 dan M2 dinormalisasi pada himpunan VALID yang sama.
    computeM1(records);
    computeM2(records);
    for (Candidate& c : records) {
        if (c.status == STATUS_VALID) {
            c.skor_akhir = applyFinalScore(c, depth + 1, trace);
        }
    }
}

FinalScoreSummary buildFinalRankingImpl(const LinkedList& list, int depth, std::ostream* trace) {
    TraceScope scope(trace, depth, "buildFinalRanking");

    FinalScoreSummary summary;
    summary.total = list.count();
    summary.all.reserve(static_cast<std::size_t>(summary.total));
    for (const Node* cur = list.head(); cur != nullptr; cur = cur->next) {
        summary.all.push_back(cur->data);
    }

    calculateFinalScores(summary.all, depth + 1, trace);

    for (const Candidate& c : summary.all) {
        if (c.status == STATUS_VALID) {
            summary.ranked.push_back(c);
        } else {
            summary.excluded_records.push_back(c);
        }
    }
    summary.valid = static_cast<int>(summary.ranked.size());
    summary.excluded = summary.total - summary.valid;

    if (summary.ranked.size() > 1) {
        selectionSortByRanking(summary.ranked.data(), summary.valid);
    }
    return summary;
}

void printFinalTableImpl(std::ostream& os, const FinalScoreSummary& summary) {
    os << std::left << std::setw(5) << "Rank"
       << std::setw(8) << "ID"
       << std::setw(24) << "Nama Lokasi"
       << std::right << std::setw(9) << "M1"
       << std::setw(9) << "M2"
       << std::setw(10) << "Skor" << '\n';

    os << std::fixed << std::setprecision(2);
    int rank = 0;
    for (const Candidate& c : summary.ranked) {
        ++rank;
        os << std::left << std::setw(5) << rank
           << std::setw(8) << c.id
           << std::setw(24) << c.nama_lokasi
           << std::right << std::setw(9) << c.m1
           << std::setw(9) << c.m2
           << std::setw(10) << c.skor_akhir << '\n';
    }
}

std::string componentText(bool valid, double value) {
    if (!valid) return "-";
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << value;
    return oss.str();
}

} // namespace

double combineFinalScore(double m1, double m2) {
    return FINAL_M1_WEIGHT * m1 + FINAL_M2_WEIGHT * m2;
}

FinalScoreSummary computeFinalScores(std::vector<Candidate> records) {
    FinalScoreSummary summary;
    summary.total = static_cast<int>(records.size());
    calculateFinalScores(records, 0, nullptr);

    for (const Candidate& c : records) {
        if (c.status == STATUS_VALID) {
            summary.ranked.push_back(c);
        } else {
            summary.excluded_records.push_back(c);
        }
    }
    summary.valid = static_cast<int>(summary.ranked.size());
    summary.excluded = summary.total - summary.valid;
    if (summary.ranked.size() > 1) {
        selectionSortByRanking(summary.ranked.data(), summary.valid);
    }
    summary.all = records;
    return summary;
}

FinalScoreSummary computeFinalScoresFromList(const LinkedList& list) {
    std::vector<Candidate> records;
    records.reserve(static_cast<std::size_t>(list.count()));
    for (const Node* cur = list.head(); cur != nullptr; cur = cur->next) {
        records.push_back(cur->data);
    }
    return computeFinalScores(records);
}

FinalScoreSummary buildFinalRanking(const LinkedList& list, std::ostream* trace) {
    return buildFinalRankingImpl(list, 0, trace);
}

void showFinalRanking(const LinkedList& list, std::ostream& os, std::ostream* trace) {
    TraceScope scope(trace, 0, "showFinalRanking");
    const FinalScoreSummary summary = buildFinalRankingImpl(list, 1, trace);

    os << "\nRanking final VALID (S = 0.50*M1 + 0.50*M2)\n";
    if (summary.ranked.empty()) {
        os << "(tidak ada record VALID untuk diranking)\n";
    } else {
        printFinalTableImpl(os, summary);
    }
    os << "total=" << summary.total << " valid=" << summary.valid
       << " excluded=" << summary.excluded << '\n';
    printExcludedReasons(os, summary);
}

void printFinalScoreTable(std::ostream& os, const FinalScoreSummary& summary) {
    os << std::left << std::setw(8) << "ID"
       << std::setw(16) << "Status"
       << std::right << std::setw(9) << "Sk.Keb"
       << std::setw(9) << "Sk.Luas"
       << std::setw(10) << "Sk.Tahap"
       << std::setw(9) << "M1"
       << std::setw(10) << "Sk.Rasio"
       << std::setw(10) << "Sk.Jarak"
       << std::setw(9) << "Sk.Urg"
       << std::setw(9) << "M2"
       << std::setw(10) << "Skor" << '\n';

    os << std::fixed << std::setprecision(2);
    for (const Candidate& c : summary.all) {
        const bool valid = (c.status == STATUS_VALID);
        os << std::left << std::setw(8) << c.id
           << std::setw(16) << c.status
           << std::right << std::setw(9) << componentText(valid, c.skor_kebutuhan)
           << std::setw(9) << componentText(valid, c.skor_luas)
           << std::setw(10) << componentText(valid, c.skor_tahap)
           << std::setw(9) << componentText(valid, c.m1)
           << std::setw(10) << componentText(valid, c.skor_rasio)
           << std::setw(10) << componentText(valid, c.skor_jarak)
           << std::setw(9) << componentText(valid, c.skor_urgensi)
           << std::setw(9) << componentText(valid, c.m2)
           << std::setw(10) << componentText(valid, c.skor_akhir) << '\n';
    }
}

void printExcludedReasons(std::ostream& os, const FinalScoreSummary& summary) {
    if (summary.excluded_records.empty()) return;
    os << "Tidak masuk ranking (incomplete/invalid):\n";
    for (const Candidate& c : summary.excluded_records) {
        os << "  " << c.id << " [" << c.status << "] " << c.alasan_status << '\n';
    }
}

} // namespace k15
