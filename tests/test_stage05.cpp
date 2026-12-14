// K15 - Pengujian tahap 05: Selection Sort manual, Linear Search manual,
// ranking VALID, dan call stack runtime. Tanpa framework eksternal.
// Hasil aktual dicetak PASS/FAIL.

#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "ranking.h"
#include "searching.h"
#include "sorting.h"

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

bool contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

std::size_t posOf(const std::string& haystack, const std::string& needle) {
    const std::size_t p = haystack.find(needle);
    return p == std::string::npos ? std::string::npos : p;
}

k15::Candidate makeCandidate(const std::string& id,
                             const std::string& nama = "",
                             double kebutuhan = 100.0, double stok = 50.0,
                             const std::string& tahap = "vegetatif",
                             int urgensi = 2) {
    k15::Candidate c;
    c.id = id;
    c.nama_lokasi = nama.empty() ? ("Desa Fiktif " + id) : nama;
    c.kebutuhan_pupuk_kg = kebutuhan;
    c.luas_lahan_ha = 1.0;
    c.tahap_pertumbuhan = tahap;
    c.stok_pupuk_kg = stok;
    c.jarak_km = 5.0;
    c.urgensi_level = urgensi;
    k15::evaluateStatus(c);
    return c;
}

void setRank(k15::Candidate& c, double skor, double m1, double defisit) {
    c.skor_akhir = skor;
    c.m1 = m1;
    c.defisit_kg = defisit;
}

std::string idsJoined(const std::vector<k15::Candidate>& v) {
    std::string s;
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i != 0) s += ',';
        s += v[i].id;
    }
    return s;
}

void testSwapAndSortEmptySingle() {
    k15::Candidate a = makeCandidate("K15-A");
    k15::Candidate b = makeCandidate("K15-B");
    setRank(a, 10.0, 1.0, 5.0);
    setRank(b, 20.0, 2.0, 9.0);

    k15::swapRecord(&a, &b);
    check(a.id == "K15-B" && b.id == "K15-A", "swap: ID record tertukar penuh");
    check(a.skor_akhir == 20.0 && a.m1 == 2.0 && a.defisit_kg == 9.0,
          "swap: seluruh field ikut tertukar");
    check(b.skor_akhir == 10.0 && b.m1 == 1.0 && b.defisit_kg == 5.0,
          "swap: field record tujuan benar");

    k15::selectionSortByRanking(nullptr, 0);
    check(true, "sort: array kosong aman");

    k15::Candidate one = makeCandidate("K15-SATU");
    setRank(one, 5.0, 1.0, 1.0);
    k15::selectionSortByRanking(&one, 1);
    check(one.id == "K15-SATU", "sort: satu elemen tidak berubah");
}

void testSortReverseAndTieBreak() {
    k15::Candidate reverse[3] = {
        makeCandidate("K15-A"), makeCandidate("K15-B"), makeCandidate("K15-C")};
    setRank(reverse[0], 10.0, 1.0, 10.0);
    setRank(reverse[1], 30.0, 3.0, 30.0);
    setRank(reverse[2], 20.0, 2.0, 20.0);

    k15::selectionSortByRanking(reverse, 3);
    check(reverse[0].id == "K15-B" && reverse[1].id == "K15-C" && reverse[2].id == "K15-A",
          "sort: urutan terbalik menjadi menurun");
    check(reverse[0].defisit_kg == 30.0 && reverse[1].defisit_kg == 20.0 &&
              reverse[2].defisit_kg == 10.0,
          "sort: record utuh berpindah bersama skor");

    k15::Candidate tie[3] = {
        makeCandidate("K15-X"), makeCandidate("K15-Y"), makeCandidate("K15-Z")};
    setRank(tie[0], 50.0, 10.0, 5.0);
    setRank(tie[1], 50.0, 20.0, 1.0);
    setRank(tie[2], 50.0, 10.0, 5.0);

    k15::selectionSortByRanking(tie, 3);
    check(tie[0].id == "K15-Y", "tie-break: m1 menurun menang");
    check(tie[1].id == "K15-X" && tie[2].id == "K15-Z",
          "tie-break: skor/m1/defisit sama, ID menaik");

    k15::Candidate deficitTie[2] = {makeCandidate("K15-P"), makeCandidate("K15-Q")};
    setRank(deficitTie[0], 0.0, 0.0, 7.0);
    setRank(deficitTie[1], 0.0, 0.0, 9.0);
    k15::selectionSortByRanking(deficitTie, 2);
    check(deficitTie[0].id == "K15-Q", "tie-break: defisit lebih besar didahulukan");
}

void testSortByDeficit() {
    k15::Candidate arr[3] = {
        makeCandidate("K15-A"), makeCandidate("K15-B"), makeCandidate("K15-C")};
    setRank(arr[0], 0.0, 0.0, 5.0);
    setRank(arr[1], 0.0, 0.0, 15.0);
    setRank(arr[2], 0.0, 0.0, 10.0);

    k15::selectionSortByDeficit(arr, 3);
    check(arr[0].id == "K15-B" && arr[1].id == "K15-C" && arr[2].id == "K15-A",
          "sort defisit: 15,10,5");
}

void testLinearSearch() {
    k15::LinkedList list;
    list.insertBack(makeCandidate("K15-A", "Desa Fiktif Lembah 01"));
    list.insertBack(makeCandidate("K15-B", "Desa Fiktif Bukit 02"));
    list.insertBack(makeCandidate("K15-C", "Desa Fiktif LEMBAH 03"));

    k15::Node* found = k15::linearSearchById(list, "K15-B");
    check(found != nullptr && found->data.id == "K15-B", "search ID: ditemukan");
    k15::Node* missing = k15::linearSearchById(list, "K15-999");
    check(missing == nullptr, "search ID: tidak ditemukan");

    std::vector<k15::Node*> results;
    k15::linearSearchByNameContains(list, "lembah", results);
    check(results.size() == 2, "search nama: substring case-insensitive 2 hasil");

    k15::linearSearchByNameContains(list, "LEMBAH", results);
    check(results.size() == 2, "search nama: huruf besar tetap cocok");

    k15::linearSearchByNameContains(list, "zzz", results);
    check(results.empty(), "search nama: tidak cocok kosong");

    k15::linearSearchByNameContains(list, "", results);
    check(results.empty(), "search nama: needle kosong kosong");
}

void testRankingExclusionAndEmpty() {
    k15::LinkedList empty;
    const k15::RankingResult emptyResult = k15::buildRanking(empty);
    check(emptyResult.total == 0 && emptyResult.valid == 0 &&
              emptyResult.excluded == 0 && emptyResult.ranked.empty(),
          "ranking: list kosong");

    k15::LinkedList list;
    list.insertBack(makeCandidate("K15-A", "", 100.0, 50.0));

    k15::Candidate invalid = makeCandidate("K15-B", "", -5.0, 50.0);
    list.insertBack(invalid);

    k15::Candidate incomplete = makeCandidate("K15-C", "", 100.0, 50.0);
    incomplete.stok_pupuk_kg = std::nan("");
    k15::evaluateStatus(incomplete);
    list.insertBack(incomplete);

    list.insertBack(makeCandidate("K15-D", "", 100.0, 50.0));

    const k15::RankingResult result = k15::buildRanking(list);
    check(result.total == 4, "ranking: total 4");
    check(result.valid == 2, "ranking: valid 2");
    check(result.excluded == 2, "ranking: excluded 2");
    check(idsJoined(result.ranked) == "K15-A,K15-D", "ranking: hanya VALID, ID seri menaik");
}

void testRankingRealDataset() {
    k15::LinkedList list;
    const k15::CsvLoadReport report =
        k15::loadCandidatesCsv("data/dataset_synthetic.csv", list, true);
    check(report.loaded == 30, "dataset: loaded 30");

    const k15::RankingResult result = k15::buildRanking(list);
    check(result.total == 30 && result.valid == 30 && result.excluded == 0,
          "dataset: seluruh 30 VALID diranking");

    bool sorted = true;
    bool allValid = true;
    for (std::size_t i = 0; i < result.ranked.size(); ++i) {
        if (result.ranked[i].status != "VALID") allValid = false;
        if (i + 1 < result.ranked.size() &&
            result.ranked[i].defisit_kg < result.ranked[i + 1].defisit_kg) {
            sorted = false;
        }
    }
    check(allValid, "dataset: semua record ranking VALID");
    check(sorted, "dataset: defisit tidak naik (terurut menurun)");
    check(!result.ranked.empty() && result.ranked[0].id == "K15-026",
          "dataset: prioritas defisit tertinggi K15-026");
    check(!result.ranked.empty() &&
              std::fabs(result.ranked[0].defisit_kg - 3850.98) < 0.01,
          "dataset: defisit tertinggi 3850.98");
}

void testCallStackTrace() {
    k15::LinkedList list;
    list.insertBack(makeCandidate("K15-A", "", 100.0, 50.0));
    list.insertBack(makeCandidate("K15-B", "", 200.0, 100.0));

    std::ostringstream out;
    std::ostringstream trace;
    k15::showRanking(list, out, &trace);

    const std::string t = trace.str();
    check(contains(out.str(), "Ranking VALID"), "callstack: tabel ranking tercetak");
    check(contains(out.str(), "total=2 valid=2 excluded=0"), "callstack: ringkasan tercetak");

    const std::size_t enterShow = posOf(t, "[enter] showRanking");
    const std::size_t enterBuild = posOf(t, "[enter] buildRanking");
    const std::size_t enterCalc = posOf(t, "[enter] calculateScores");
    const std::size_t enterDef = posOf(t, "[enter] computeDeficit");
    const std::size_t exitDef = posOf(t, "[exit ] computeDeficit");
    const std::size_t exitCalc = posOf(t, "[exit ] calculateScores");
    const std::size_t exitBuild = posOf(t, "[exit ] buildRanking");
    const std::size_t exitShow = t.rfind("[exit ] showRanking");

    check(enterShow != std::string::npos && enterBuild != std::string::npos &&
              enterCalc != std::string::npos && enterDef != std::string::npos,
          "callstack: semua enter tercatat");
    check(enterShow < enterBuild && enterBuild < enterCalc && enterCalc < enterDef,
          "callstack: urutan masuk bertingkat");
    check(enterDef < exitDef && exitDef < exitCalc && exitCalc < exitBuild &&
              exitBuild < exitShow,
          "callstack: urutan keluar terbalik (LIFO)");
}

} // namespace

int main() {
    std::cout << "=== Tes tahap 05 - Selection Sort, Linear Search, Call Stack ===\n";
    testSwapAndSortEmptySingle();
    testSortReverseAndTieBreak();
    testSortByDeficit();
    testLinearSearch();
    testRankingExclusionAndEmpty();
    testRankingRealDataset();
    testCallStackTrace();

    std::cout << "\nchecks=" << checks << " failures=" << failures << "\n";
    if (failures == 0) {
        std::cout << "RESULT: PASS\n";
        return 0;
    }
    std::cout << "RESULT: FAIL\n";
    return 1;
}
