// K15 - Implementasi ranking dan demonstrasi call stack runtime.
#include "ranking.h"

#include <iomanip>
#include <ostream>
#include <string>

#include "sorting.h"

namespace k15 {
namespace {

// Mencetak jejak masuk/keluar fungsi bertingkat. Ini hanya observer; rantai
// pemanggilan sebenarnya tetap call stack mesin (bukan struktur data palsu).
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

double computeDeficit(const Candidate& c, int depth, std::ostream* trace) {
    TraceScope scope(trace, depth, "computeDeficit");
    const double deficit = c.kebutuhan_pupuk_kg - c.stok_pupuk_kg;
    return deficit > 0.0 ? deficit : 0.0;
}

void calculateScores(Candidate& c, int depth, std::ostream* trace) {
    TraceScope scope(trace, depth, "calculateScores");
    c.defisit_kg = computeDeficit(c, depth + 1, trace);
    // Skor M1/M2 dan skor akhir final diisi pada tahap 06-08. Untuk tahap 05,
    // ranking memakai kriteria prioritas defisit setelah skor_akhir/m1 yang ada.
}

RankingResult buildRankingImpl(const LinkedList& list, int depth, std::ostream* trace) {
    TraceScope scope(trace, depth, "buildRanking");

    RankingResult result;
    for (const Node* cur = list.head(); cur != nullptr; cur = cur->next) {
        ++result.total;
        if (cur->data.status == "VALID") {
            result.ranked.push_back(cur->data);
        }
    }
    result.valid = static_cast<int>(result.ranked.size());
    result.excluded = result.total - result.valid;

    for (Candidate& c : result.ranked) {
        calculateScores(c, depth + 1, trace);
    }

    if (result.ranked.size() > 1) {
        selectionSortByRanking(result.ranked.data(), result.valid);
    }
    return result;
}

} // namespace

RankingResult buildRanking(const LinkedList& list, std::ostream* trace) {
    return buildRankingImpl(list, 0, trace);
}

void showRanking(const LinkedList& list, std::ostream& os, std::ostream* trace) {
    TraceScope scope(trace, 0, "showRanking");
    const RankingResult result = buildRankingImpl(list, 1, trace);

    os << "\nRanking VALID (Selection Sort manual)\n";
    if (result.ranked.empty()) {
        os << "(tidak ada record VALID untuk diranking)\n";
    } else {
        os << std::left << std::setw(5) << "Rank"
           << std::setw(8) << "ID"
           << std::setw(24) << "Nama Lokasi"
           << std::right << std::setw(12) << "Defisit"
           << std::setw(9) << "M1"
           << std::setw(9) << "M2"
           << std::setw(10) << "Skor" << '\n';
        int rank = 0;
        for (const Candidate& c : result.ranked) {
            ++rank;
            os << std::left << std::setw(5) << rank
               << std::setw(8) << c.id
               << std::setw(24) << c.nama_lokasi
               << std::right << std::fixed << std::setprecision(2)
               << std::setw(12) << c.defisit_kg
               << std::setw(9) << c.m1
               << std::setw(9) << c.m2
               << std::setw(10) << c.skor_akhir << '\n';
        }
    }
    os << "total=" << result.total << " valid=" << result.valid
       << " excluded=" << result.excluded << '\n';
}

} // namespace k15
