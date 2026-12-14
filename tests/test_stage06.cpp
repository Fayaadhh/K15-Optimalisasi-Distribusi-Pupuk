// K15 - Pengujian tahap 06: modul skor M1 (Kebutuhan).
// Mencakup konversi BENEFIT/COST, aturan max==min, rubrik kategori, ordinal
// urgensi, agregasi manual, pengecualian status, dan dataset 30 record.
// Tanpa framework eksternal; hasil aktual dicetak PASS/FAIL.

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "m1.h"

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

k15::Candidate makeCandidate(const std::string& id, double kebutuhan, double stok,
                             double luas, const std::string& tahap) {
    k15::Candidate c;
    c.id = id;
    c.nama_lokasi = "Desa Fiktif " + id;
    c.kebutuhan_pupuk_kg = kebutuhan;
    c.luas_lahan_ha = luas;
    c.tahap_pertumbuhan = tahap;
    c.stok_pupuk_kg = stok;
    c.jarak_km = 5.0;
    c.urgensi_level = 2;
    k15::evaluateStatus(c);
    return c;
}

const k15::Candidate* findById(const std::vector<k15::Candidate>& v, const std::string& id) {
    for (const k15::Candidate& c : v) {
        if (c.id == id) return &c;
    }
    return nullptr;
}

void testNormalisasi() {
    check(approx(k15::normalizeBenefit(0.0, 0.0, 10.0), 0.0), "benefit: minimum -> 0");
    check(approx(k15::normalizeBenefit(10.0, 0.0, 10.0), 100.0), "benefit: maksimum -> 100");
    check(approx(k15::normalizeBenefit(5.0, 0.0, 10.0), 50.0), "benefit: tengah -> 50");
    check(approx(k15::normalizeBenefit(7.0, 0.0, 10.0), 70.0), "benefit: nilai 7 -> 70");
    check(approx(k15::normalizeBenefit(-5.0, 0.0, 10.0), 0.0), "benefit: di bawah min di-clamp 0");
    check(approx(k15::normalizeBenefit(15.0, 0.0, 10.0), 100.0), "benefit: di atas max di-clamp 100");

    check(approx(k15::normalizeCost(0.0, 0.0, 10.0), 100.0), "cost: minimum -> 100");
    check(approx(k15::normalizeCost(10.0, 0.0, 10.0), 0.0), "cost: maksimum -> 0");
    check(approx(k15::normalizeCost(5.0, 0.0, 10.0), 50.0), "cost: tengah -> 50");

    check(approx(k15::normalizeBenefit(3.0, 3.0, 3.0), 50.0), "max==min benefit -> 50");
    check(approx(k15::normalizeCost(3.0, 3.0, 3.0), 50.0), "max==min cost -> 50");

    check(approx(k15::scoreKebutuhan(3850.98, 0.0, 3850.98), 100.0),
          "kebutuhan: defisit maksimum -> 100");
    check(approx(k15::scoreLuas(0.58, 0.58, 27.74), 0.0), "luas: minimum -> 0");
}

void testRubrikKategori() {
    double out = -1.0;
    check(k15::stageCategoryScore("awal", out) && approx(out, 60.0), "kategori: awal=60");
    check(k15::stageCategoryScore("vegetatif", out) && approx(out, 100.0),
          "kategori: vegetatif=100");
    check(k15::stageCategoryScore("generatif", out) && approx(out, 80.0),
          "kategori: generatif=80");
    check(k15::stageCategoryScore("pascapanen", out) && approx(out, 0.0),
          "kategori: pascapanen=0");
    check(k15::stageCategoryScore("Vegetatif", out) && approx(out, 100.0),
          "kategori: case-insensitive");
    check(!k15::stageCategoryScore("bunga", out), "kategori: tak dikenal -> false");
    check(!k15::stageCategoryScore("", out), "kategori: kosong -> false");
}

void testOrdinalUrgensi() {
    double out = -1.0;
    check(k15::urgencyOrdinalScore(0, out) && approx(out, 0.0), "urgensi: 0 -> 0");
    check(k15::urgencyOrdinalScore(1, out) && approx(out, 25.0), "urgensi: 1 -> 25");
    check(k15::urgencyOrdinalScore(2, out) && approx(out, 50.0), "urgensi: 2 -> 50");
    check(k15::urgencyOrdinalScore(3, out) && approx(out, 75.0), "urgensi: 3 -> 75");
    check(k15::urgencyOrdinalScore(4, out) && approx(out, 100.0), "urgensi: 4 -> 100");
    check(!k15::urgencyOrdinalScore(-1, out), "urgensi: -1 -> false");
    check(!k15::urgencyOrdinalScore(5, out), "urgensi: 5 -> false");
}

void testAgregasi() {
    check(approx(k15::aggregateM1(100.0, 100.0, 100.0), 100.0), "agregasi: semua 100 -> 100");
    check(approx(k15::aggregateM1(0.0, 0.0, 0.0), 0.0), "agregasi: semua 0 -> 0");
    check(approx(k15::aggregateM1(80.0, 60.0, 100.0), 78.0),
          "agregasi manual: 0.5*80+0.3*60+0.2*100=78");
    check(approx(k15::aggregateM1(50.0, 50.0, 60.0), 52.0),
          "agregasi manual: 0.5*50+0.3*50+0.2*60=52");
}

void testKosongDanMaxSama() {
    std::vector<k15::Candidate> kosong;
    const k15::M1Summary empty = k15::computeM1(kosong);
    check(empty.total == 0 && empty.valid == 0 && empty.excluded == 0,
          "kosong: total/valid/excluded 0");

    std::vector<k15::Candidate> flat;
    flat.push_back(makeCandidate("K15-F1", 100.0, 40.0, 2.0, "vegetatif"));
    flat.push_back(makeCandidate("K15-F2", 100.0, 40.0, 2.0, "generatif"));
    flat.push_back(makeCandidate("K15-F3", 100.0, 40.0, 2.0, "awal"));
    const k15::M1Summary sf = k15::computeM1(flat);
    check(sf.defisit_flat && sf.luas_flat, "max==min: defisit & luas flat terdeteksi");
    check(approx(flat[0].skor_kebutuhan, 50.0) && approx(flat[0].skor_luas, 50.0),
          "max==min: skor indikator numerik 50");
    check(approx(flat[0].m1, 60.0) && approx(flat[1].m1, 56.0) && approx(flat[2].m1, 52.0),
          "max==min: M1 memakai rubrik kategori (60/56/52)");
}

void testPengecualianStatus() {
    std::vector<k15::Candidate> v;
    v.push_back(makeCandidate("K15-A", 100.0, 50.0, 1.0, "vegetatif"));
    v.push_back(makeCandidate("K15-B", -5.0, 50.0, 1.0, "vegetatif")); // INVALID
    k15::Candidate inc = makeCandidate("K15-C", 100.0, 50.0, 1.0, "vegetatif");
    inc.stok_pupuk_kg = std::nan("");
    k15::evaluateStatus(inc);
    v.push_back(inc); // DATA_INCOMPLETE
    v.push_back(makeCandidate("K15-D", 200.0, 20.0, 3.0, "awal"));

    const k15::M1Summary s = k15::computeM1(v);
    check(s.total == 4 && s.valid == 2 && s.excluded == 2,
          "status: 4 total, 2 VALID, 2 excluded");
    check(v[1].status == "INVALID" && v[2].status == "DATA_INCOMPLETE",
          "status: INVALID & DATA_INCOMPLETE dipertahankan");
    check(approx(v[1].m1, 0.0) && approx(v[2].m1, 0.0),
          "status: record excluded tidak diberi skor M1");
    check(approx(v[1].skor_kebutuhan, 0.0) && approx(v[2].skor_luas, 0.0),
          "status: skor indikator excluded tetap 0, bukan nilai default");
}

void testDatasetAsli() {
    k15::LinkedList list;
    const k15::CsvLoadReport report =
        k15::loadCandidatesCsv("data/dataset_synthetic.csv", list, true);
    check(report.loaded == 30, "dataset: loaded 30");

    std::vector<k15::Candidate> records;
    const k15::M1Summary s = k15::computeM1FromList(list, records);
    check(s.total == 30 && s.valid == 30 && s.excluded == 0,
          "dataset: 30 VALID, 0 excluded");
    check(approx(s.min_defisit, 0.0) && approx(s.max_defisit, 3850.98, 0.01),
          "dataset: defisit min 0, max 3850.98");
    check(approx(s.min_luas, 0.58, 0.01) && approx(s.max_luas, 27.74, 0.01),
          "dataset: luas min 0.58, max 27.74");

    const k15::Candidate* c26 = findById(records, "K15-026");
    check(c26 != nullptr, "dataset: K15-026 ditemukan");
    if (c26 != nullptr) {
        check(approx(c26->skor_kebutuhan, 100.0), "dataset: K15-026 defisit maks -> 100");
        check(approx(c26->skor_luas, 81.1487467, 1e-5), "dataset: K15-026 skor luas 81.15");
        check(approx(c26->skor_tahap, 80.0), "dataset: K15-026 tahap generatif 80");
        check(approx(c26->m1, 90.3446240, 1e-5), "dataset: K15-026 M1 90.34");
    }

    const k15::Candidate* c23 = findById(records, "K15-023");
    check(c23 != nullptr && approx(c23->skor_luas, 100.0) && approx(c23->skor_tahap, 100.0),
          "dataset: K15-023 luas maks & vegetatif -> 100/100");

    const k15::Candidate* c11 = findById(records, "K15-011");
    check(c11 != nullptr && approx(c11->skor_luas, 0.0), "dataset: K15-011 luas min -> 0");

    const k15::Candidate* c04 = findById(records, "K15-004");
    check(c04 != nullptr && approx(c04->skor_kebutuhan, 0.0) && approx(c04->skor_tahap, 0.0),
          "dataset: K15-004 defisit 0 & pascapanen -> 0/0");

    bool inRange = true;
    bool validOnly = true;
    for (const k15::Candidate& c : records) {
        if (c.status != "VALID") validOnly = false;
        if (c.m1 < 0.0 || c.m1 > 100.0) inRange = false;
        if (c.skor_kebutuhan < 0.0 || c.skor_kebutuhan > 100.0) inRange = false;
        if (c.skor_luas < 0.0 || c.skor_luas > 100.0) inRange = false;
    }
    check(validOnly, "dataset: seluruh record VALID");
    check(inRange, "dataset: semua skor indikator & M1 dalam 0-100");
}

} // namespace

int main() {
    std::cout << "=== Tes tahap 06 - Modul Skor M1 (Kebutuhan) ===\n";
    testNormalisasi();
    testRubrikKategori();
    testOrdinalUrgensi();
    testAgregasi();
    testKosongDanMaxSama();
    testPengecualianStatus();
    testDatasetAsli();

    std::cout << "\nchecks=" << checks << " failures=" << failures << "\n";
    if (failures == 0) {
        std::cout << "RESULT: PASS\n";
        return 0;
    }
    std::cout << "RESULT: FAIL\n";
    return 1;
}
