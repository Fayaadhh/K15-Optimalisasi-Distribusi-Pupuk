// K15 - Pengujian tahap 08: integrasi M1/M2, skor akhir, ranking final, menu.
// Mencakup formula S=0.50*M1+0.50*M2, pengecualian non-VALID, urutan ranking,
// dataset 30 record, list kosong, dan urutan call stack bertingkat (LIFO).
// Tanpa framework eksternal; hasil aktual dicetak PASS/FAIL.

#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
#include "final_score.h"
#include "linked_list.h"

namespace {

int checks = 0;
int failures = 0;

void check(bool condition, const std::string& name) {
    ++checks;
    if (condition) {
        std::cout << "PASS " << name << "\n";
    } else {
        ++failures;
        std::cout << "FAIL " << name << "\n";
    }
}

bool approx(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) <= eps;
}

k15::Candidate makeCandidate(const std::string& id, double kebutuhan, double luas,
                             double stok, double jarak, int urgensi,
                             const std::string& tahap) {
    k15::Candidate c;
    c.id = id;
    c.nama_lokasi = "Desa Fiktif " + id;
    c.kebutuhan_pupuk_kg = kebutuhan;
    c.luas_lahan_ha = luas;
    c.tahap_pertumbuhan = tahap;
    c.stok_pupuk_kg = stok;
    c.jarak_km = jarak;
    c.urgensi_level = urgensi;
    k15::evaluateStatus(c);
    return c;
}

const k15::Candidate* findById(const std::vector<k15::Candidate>& v, const std::string& id) {
    for (const k15::Candidate& c : v) {
        if (c.id == id) return &c;
    }
    return nullptr;
}

void testCombineFormula() {
    check(approx(k15::combineFinalScore(90.0, 70.0), 80.0), "formula: 0.5*90+0.5*70=80");
    check(approx(k15::combineFinalScore(0.0, 0.0), 0.0), "formula: minimum 0");
    check(approx(k15::combineFinalScore(100.0, 100.0), 100.0), "formula: maksimum 100");
    check(approx(k15::FINAL_M1_WEIGHT + k15::FINAL_M2_WEIGHT, 1.0),
          "formula: total bobot 0.50+0.50=1.00");
}

void testManualIntegration() {
    std::vector<k15::Candidate> records;
    records.push_back(makeCandidate("K15-A", 100.0, 2.0, 50.0, 10.0, 4, "vegetatif"));
    records.push_back(makeCandidate("K15-B", 100.0, 4.0, 0.0, 20.0, 0, "awal"));

    const k15::FinalScoreSummary summary = k15::computeFinalScores(records);
    check(summary.total == 2 && summary.valid == 2 && summary.excluded == 0,
          "manual: total 2 valid 2 excluded 0");
    check(summary.ranked.size() == 2 && summary.ranked[0].id == "K15-B",
          "manual: skor akhir tertinggi K15-B");

    const k15::Candidate* a = findById(summary.all, "K15-A");
    const k15::Candidate* b = findById(summary.all, "K15-B");
    check(a != nullptr && b != nullptr, "manual: record hasil tersedia");

    if (a != nullptr && b != nullptr) {
        check(approx(a->m1, 20.0), "manual: M1 K15-A = 20.00");
        check(approx(b->m1, 92.0), "manual: M1 K15-B = 92.00");
        check(approx(a->m2, 50.0), "manual: M2 K15-A = 50.00");
        check(approx(b->m2, 50.0), "manual: M2 K15-B = 50.00");
        check(approx(a->skor_akhir, 35.0), "manual: S K15-A = 35.00");
        check(approx(b->skor_akhir, 71.0), "manual: S K15-B = 71.00");
    }
}

void testExclusion() {
    std::vector<k15::Candidate> records;
    records.push_back(makeCandidate("K15-V", 100.0, 2.0, 50.0, 10.0, 3, "vegetatif"));

    k15::Candidate invalid = makeCandidate("K15-I", 0.0, 2.0, 0.0, 10.0, 3, "vegetatif");
    records.push_back(invalid);

    k15::Candidate incomplete = makeCandidate("K15-N", 100.0, 2.0, 50.0, 10.0, 3, "vegetatif");
    incomplete.stok_pupuk_kg = std::nan("");
    k15::evaluateStatus(incomplete);
    records.push_back(incomplete);

    const k15::FinalScoreSummary summary = k15::computeFinalScores(records);
    check(summary.total == 3 && summary.valid == 1 && summary.excluded == 2,
          "exclusion: total 3 valid 1 excluded 2");
    check(summary.ranked.size() == 1 && summary.ranked[0].id == "K15-V",
          "exclusion: hanya VALID masuk ranking");
    check(findById(summary.ranked, "K15-I") == nullptr &&
              findById(summary.ranked, "K15-N") == nullptr,
          "exclusion: INVALID/DATA_INCOMPLETE tidak diranking");

    bool reasonsPresent = true;
    for (const k15::Candidate& c : summary.excluded_records) {
        if (c.status == "VALID" || c.alasan_status.empty() || c.alasan_status == "-") {
            reasonsPresent = false;
        }
    }
    check(reasonsPresent, "exclusion: alasan non-VALID tercatat");
}

void testEmptyList() {
    k15::LinkedList empty;
    const k15::FinalScoreSummary summary = k15::computeFinalScoresFromList(empty);
    check(summary.total == 0 && summary.valid == 0 && summary.excluded == 0 &&
              summary.ranked.empty() && summary.excluded_records.empty(),
          "empty: list kosong aman");
}

void testDataset() {
    k15::LinkedList list;
    const k15::CsvLoadReport report =
        k15::loadCandidatesCsv("data/dataset_synthetic.csv", list, true);
    check(report.loaded == 30, "dataset: loaded 30");

    const k15::FinalScoreSummary summary = k15::computeFinalScoresFromList(list);
    check(summary.total == 30 && summary.valid == 30 && summary.excluded == 0,
          "dataset: total 30 valid 30 excluded 0");
    check(summary.ranked.size() == 30, "dataset: 30 record diranking");

    bool sorted = true;
    bool formulaOk = true;
    bool rangeOk = true;
    for (std::size_t i = 0; i < summary.ranked.size(); ++i) {
        const k15::Candidate& c = summary.ranked[i];
        if (c.status != "VALID") sorted = false;
        if (!approx(c.skor_akhir, k15::combineFinalScore(c.m1, c.m2), 1e-9)) formulaOk = false;
        if (c.skor_akhir < 0.0 || c.skor_akhir > 100.0) rangeOk = false;
        if (i + 1 < summary.ranked.size() &&
            summary.ranked[i].skor_akhir < summary.ranked[i + 1].skor_akhir) {
            sorted = false;
        }
    }
    check(sorted, "dataset: skor akhir terurut menurun");
    check(formulaOk, "dataset: S=0.5*M1+0.5*M2 konsisten semua VALID");
    check(rangeOk, "dataset: skor akhir dalam 0-100");
    check(!summary.ranked.empty() && summary.ranked[0].id == "K15-026",
          "dataset: peringkat 1 K15-026");
}

bool contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

std::size_t posOf(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle);
}

void testCallStackTrace() {
    k15::LinkedList list;
    list.insertBack(makeCandidate("K15-A", 100.0, 2.0, 50.0, 10.0, 4, "vegetatif"));
    list.insertBack(makeCandidate("K15-B", 100.0, 4.0, 0.0, 20.0, 0, "awal"));

    std::ostringstream out;
    std::ostringstream trace;
    k15::showFinalRanking(list, out, &trace);

    const std::string t = trace.str();
    check(contains(out.str(), "Ranking final VALID"), "callstack: tabel ranking final tercetak");
    check(contains(out.str(), "total=2 valid=2 excluded=0"), "callstack: ringkasan final tercetak");

    const std::size_t enterShow = posOf(t, "[enter] showFinalRanking");
    const std::size_t enterBuild = posOf(t, "[enter] buildFinalRanking");
    const std::size_t enterCalc = posOf(t, "[enter] calculateFinalScores");
    const std::size_t enterCombine = posOf(t, "[enter] combineFinalScore");
    const std::size_t exitCombine = posOf(t, "[exit ] combineFinalScore");
    const std::size_t exitCalc = posOf(t, "[exit ] calculateFinalScores");
    const std::size_t exitBuild = posOf(t, "[exit ] buildFinalRanking");
    const std::size_t exitShow = t.rfind("[exit ] showFinalRanking");

    check(enterShow != std::string::npos && enterBuild != std::string::npos &&
              enterCalc != std::string::npos && enterCombine != std::string::npos,
          "callstack: semua enter tercatat");
    check(enterShow < enterBuild && enterBuild < enterCalc && enterCalc < enterCombine,
          "callstack: urutan masuk bertingkat");
    check(enterCombine < exitCombine && exitCombine < exitCalc && exitCalc < exitBuild &&
              exitBuild < exitShow,
          "callstack: urutan keluar terbalik (LIFO)");
}

} // namespace

int main() {
    std::cout << "=== Tes tahap 08 - Integrasi M1/M2, skor akhir, ranking ===\n";
    testCombineFormula();
    testManualIntegration();
    testExclusion();
    testEmptyList();
    testDataset();
    testCallStackTrace();

    std::cout << "\nchecks=" << checks << " failures=" << failures << "\n";
    if (failures == 0) {
        std::cout << "RESULT: PASS\n";
        return 0;
    }
    std::cout << "RESULT: FAIL\n";
    return 1;
}
