// K15 - Pengujian tahap 07: modul skor M2 (Distribusi).
// Mencakup turunan rasio stok, konversi COST, ordinal urgensi, agregasi manual,
// kasus max==min, pembagian nol, pengecualian status, dan dataset 30 record.
// Tanpa framework eksternal; hasil aktual dicetak PASS/FAIL.

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
#include "linked_list.h"
#include "m2.h"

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
                             double jarak, int urgensi, const std::string& tahap = "vegetatif") {
    k15::Candidate c;
    c.id = id;
    c.nama_lokasi = "Desa Fiktif " + id;
    c.kebutuhan_pupuk_kg = kebutuhan;
    c.luas_lahan_ha = 2.0;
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

void testTurunanRasio() {
    double out = -1.0;
    check(k15::rasioStok(50.0, 100.0, out) && approx(out, 0.5), "rasio: 50/100 -> 0.5");
    check(k15::rasioStok(0.0, 100.0, out) && approx(out, 0.0), "rasio: stok 0 -> 0");
    check(k15::rasioStok(150.0, 100.0, out) && approx(out, 1.5), "rasio: surplus -> 1.5");
    check(!k15::rasioStok(50.0, 0.0, out), "rasio: kebutuhan 0 -> false (pembagian nol)");
    check(!k15::rasioStok(50.0, -5.0, out), "rasio: kebutuhan negatif -> false");
}

void testKonversiCost() {
    check(approx(k15::scoreRasio(0.0, 0.0, 1.0), 100.0), "scoreRasio: rasio min -> 100");
    check(approx(k15::scoreRasio(1.0, 0.0, 1.0), 0.0), "scoreRasio: rasio max -> 0");
    check(approx(k15::scoreRasio(0.4, 0.0, 1.0), 60.0), "scoreRasio: rasio 0.4 -> 60");
    check(approx(k15::scoreRasio(-0.5, 0.0, 1.0), 100.0), "scoreRasio: bawah min clamp 100");
    check(approx(k15::scoreRasio(2.0, 0.0, 1.0), 0.0), "scoreRasio: atas max clamp 0");

    check(approx(k15::scoreJarak(0.0, 0.0, 10.0), 100.0), "scoreJarak: jarak min -> 100");
    check(approx(k15::scoreJarak(10.0, 0.0, 10.0), 0.0), "scoreJarak: jarak max -> 0");
    check(approx(k15::scoreJarak(5.0, 0.0, 10.0), 50.0), "scoreJarak: jarak tengah -> 50");
    check(approx(k15::scoreJarak(15.0, 0.0, 10.0), 0.0), "scoreJarak: atas max clamp 0");

    check(approx(k15::scoreRasio(3.0, 3.0, 3.0), 50.0), "max==min rasio -> 50");
    check(approx(k15::scoreJarak(3.0, 3.0, 3.0), 50.0), "max==min jarak -> 50");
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
    check(approx(k15::aggregateM2(100.0, 100.0, 100.0), 100.0), "agregasi: semua 100 -> 100");
    check(approx(k15::aggregateM2(0.0, 0.0, 0.0), 0.0), "agregasi: semua 0 -> 0");
    check(approx(k15::aggregateM2(80.0, 60.0, 75.0), 73.0),
          "agregasi manual: 0.5*80+0.3*60+0.2*75=73");
    check(approx(k15::aggregateM2(50.0, 50.0, 100.0), 60.0),
          "agregasi manual: 0.5*50+0.3*50+0.2*100=60");
}

void testKosongDanMaxSama() {
    std::vector<k15::Candidate> kosong;
    const k15::M2Summary empty = k15::computeM2(kosong);
    check(empty.total == 0 && empty.valid == 0 && empty.excluded == 0,
          "kosong: total/valid/excluded 0");

    std::vector<k15::Candidate> flat;
    flat.push_back(makeCandidate("K15-F1", 100.0, 50.0, 7.0, 0));
    flat.push_back(makeCandidate("K15-F2", 200.0, 100.0, 7.0, 4));
    flat.push_back(makeCandidate("K15-F3", 400.0, 200.0, 7.0, 2));
    const k15::M2Summary sf = k15::computeM2(flat);
    check(sf.rasio_flat && sf.jarak_flat, "max==min: rasio & jarak flat terdeteksi");
    check(approx(flat[0].skor_rasio, 50.0) && approx(flat[0].skor_jarak, 50.0),
          "max==min: skor indikator numerik 50");
    check(approx(flat[0].m2, 40.0) && approx(flat[1].m2, 60.0) && approx(flat[2].m2, 50.0),
          "max==min: M2 memakai ordinal urgensi (40/60/50)");
}

void testPengecualianStatus() {
    std::vector<k15::Candidate> v;
    v.push_back(makeCandidate("K15-A", 100.0, 50.0, 4.0, 2));
    v.push_back(makeCandidate("K15-B", -5.0, 50.0, 4.0, 2)); // INVALID
    k15::Candidate inc = makeCandidate("K15-C", 100.0, 50.0, 4.0, 2);
    inc.stok_pupuk_kg = std::nan("");
    k15::evaluateStatus(inc);
    v.push_back(inc); // DATA_INCOMPLETE
    v.push_back(makeCandidate("K15-Z", 0.0, 50.0, 4.0, 2)); // pembagian nol -> INVALID
    v.push_back(makeCandidate("K15-D", 200.0, 20.0, 9.0, 3));

    const k15::M2Summary s = k15::computeM2(v);
    check(s.total == 5 && s.valid == 2 && s.excluded == 3,
          "status: 5 total, 2 VALID, 3 excluded (termasuk pembagian nol)");
    check(v[1].status == "INVALID" && v[2].status == "DATA_INCOMPLETE",
          "status: INVALID & DATA_INCOMPLETE dipertahankan");
    check(v[3].status == "INVALID", "status: kebutuhan 0 -> INVALID (pembagian nol)");
    check(approx(v[1].m2, 0.0) && approx(v[2].m2, 0.0) && approx(v[3].m2, 0.0),
          "status: record excluded tidak diberi skor M2");
}

void testDatasetAsli() {
    k15::LinkedList list;
    const k15::CsvLoadReport report =
        k15::loadCandidatesCsv("data/dataset_synthetic.csv", list, true);
    check(report.loaded == 30, "dataset: loaded 30");

    std::vector<k15::Candidate> records;
    const k15::M2Summary s = k15::computeM2FromList(list, records);
    check(s.total == 30 && s.valid == 30 && s.excluded == 0,
          "dataset: 30 VALID, 0 excluded");
    check(approx(s.min_rasio, 0.0, 1e-9) && approx(s.max_rasio, 1.4000307953, 1e-6),
          "dataset: rasio min 0, max 1.400031");
    check(approx(s.min_jarak, 0.0, 1e-9) && approx(s.max_jarak, 39.57, 1e-9),
          "dataset: jarak min 0, max 39.57");

    const k15::Candidate* c28 = findById(records, "K15-028");
    check(c28 != nullptr, "dataset: K15-028 ditemukan");
    if (c28 != nullptr) {
        check(approx(c28->rasio_stok, 0.0), "dataset: K15-028 rasio 0");
        check(approx(c28->skor_rasio, 100.0), "dataset: K15-028 skor rasio 100");
        check(approx(c28->skor_jarak, 24.3113470, 1e-5), "dataset: K15-028 skor jarak 24.31");
        check(approx(c28->skor_urgensi, 100.0), "dataset: K15-028 urgensi 4 -> 100");
        check(approx(c28->m2, 77.2934041, 1e-5), "dataset: K15-028 M2 77.29");
    }

    const k15::Candidate* c26 = findById(records, "K15-026");
    check(c26 != nullptr && approx(c26->m2, 61.2261982, 1e-5),
          "dataset: K15-026 M2 61.23 (rasio 65.27, jarak 61.97, urgensi 50)");

    const k15::Candidate* c18 = findById(records, "K15-018");
    check(c18 != nullptr && approx(c18->skor_rasio, 75.6462400, 1e-5) &&
              approx(c18->m2, 66.2537498, 1e-5),
          "dataset: K15-018 skor rasio 75.65, M2 66.25");

    const k15::Candidate* c15 = findById(records, "K15-015");
    check(c15 != nullptr && approx(c15->skor_rasio, 0.0, 1e-3) &&
              approx(c15->skor_urgensi, 0.0),
          "dataset: K15-015 rasio maks -> skor rasio ~0, urgensi 0");

    const k15::Candidate* c23 = findById(records, "K15-023");
    check(c23 != nullptr && approx(c23->skor_jarak, 0.0),
          "dataset: K15-023 jarak maks -> skor jarak 0");

    bool inRange = true;
    bool validOnly = true;
    for (const k15::Candidate& c : records) {
        if (c.status != "VALID") validOnly = false;
        if (c.m2 < 0.0 || c.m2 > 100.0) inRange = false;
        if (c.skor_rasio < 0.0 || c.skor_rasio > 100.0) inRange = false;
        if (c.skor_jarak < 0.0 || c.skor_jarak > 100.0) inRange = false;
        if (c.skor_urgensi < 0.0 || c.skor_urgensi > 100.0) inRange = false;
    }
    check(validOnly, "dataset: seluruh record VALID");
    check(inRange, "dataset: semua skor indikator & M2 dalam 0-100");
}

} // namespace

int main() {
    std::cout << "=== Tes tahap 07 - Modul Skor M2 (Distribusi) ===\n";
    testTurunanRasio();
    testKonversiCost();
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
