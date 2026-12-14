// K15 - Pengujian tahap 04: Linked List manual, Pointer, CRUD, dan CSV loader.
// Tidak memakai framework eksternal; hasil aktual dicetak PASS/FAIL.

#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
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

bool contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

std::string errorsJoined(const k15::CsvLoadReport& report) {
    std::string all;
    for (const std::string& error : report.errors) {
        all += error;
        all += '\n';
    }
    return all;
}

k15::Candidate makeCandidate(const std::string& id, double kebutuhan = 100.0,
                             double luas = 1.0, double stok = 50.0,
                             double jarak = 5.0, int urgensi = 2,
                             const std::string& tahap = "vegetatif") {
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

std::vector<std::string> idsOf(const k15::LinkedList& list) {
    std::vector<std::string> ids;
    for (k15::Node* cur = list.head(); cur != nullptr; cur = cur->next) {
        ids.push_back(cur->data.id);
    }
    return ids;
}

bool idsEqual(const std::vector<std::string>& got, const std::vector<std::string>& want) {
    if (got.size() != want.size()) return false;
    for (std::size_t i = 0; i < got.size(); ++i) {
        if (got[i] != want[i]) return false;
    }
    return true;
}

void testEmptyList() {
    k15::LinkedList list;
    check(list.isEmpty(), "empty: isEmpty true");
    check(list.count() == 0, "empty: count 0");
    check(list.findById("X") == nullptr, "empty: findById nullptr");
    check(!list.containsId("X"), "empty: containsId false");

    k15::Candidate removed;
    check(!list.deleteById("X", &removed), "empty: deleteById false");
    check(!list.deleteFront(&removed), "empty: deleteFront false");
    check(!list.deleteBack(&removed), "empty: deleteBack false");

    std::string error;
    check(!list.updateById("X", makeCandidate("X"), &error), "empty: updateById false");
    check(!error.empty(), "empty: updateById memberi pesan");

    std::ostringstream os;
    list.traverse(os);
    check(contains(os.str(), "list kosong"), "empty: traverse menampilkan list kosong");

    list.clear();
    check(list.count() == 0, "empty: clear aman");
}

void testSingleNode() {
    k15::LinkedList list;
    k15::Node* inserted = list.insertBack(makeCandidate("K15-A"));
    check(inserted != nullptr, "satu: insert berhasil");
    check(list.count() == 1, "satu: count 1");
    check(list.head() != nullptr && list.head()->data.id == "K15-A", "satu: head K15-A");
    check(list.findById("K15-A") != nullptr, "satu: findById menemukan");

    k15::Candidate updated = makeCandidate("K15-A", 250.0, 2.0, 200.0, 3.0, 1, "generatif");
    std::string error;
    check(list.updateById("K15-A", updated, &error), "satu: update berhasil");
    check(list.findById("K15-A")->data.kebutuhan_pupuk_kg == 250.0, "satu: update nilai berlaku");

    k15::Candidate invalid = makeCandidate("K15-A", -5.0);
    check(list.updateById("K15-A", invalid, &error), "satu: update invalid diterima sebagai status");
    check(list.findById("K15-A")->data.status == "INVALID", "satu: status INVALID setelah update");

    k15::Candidate removed;
    check(list.deleteFront(&removed), "satu: deleteFront berhasil");
    check(removed.id == "K15-A", "satu: removed = K15-A");
    check(list.isEmpty(), "satu: list kosong setelah hapus");
}

void testManyNodesAndDuplicate() {
    k15::LinkedList list;
    list.insertBack(makeCandidate("K15-A"));
    list.insertBack(makeCandidate("K15-B"));
    list.insertBack(makeCandidate("K15-C"));

    check(list.count() == 3, "banyak: count 3");
    check(idsEqual(idsOf(list), {"K15-A", "K15-B", "K15-C"}), "banyak: urutan A,B,C");

    k15::Node* middle = list.findById("K15-B");
    check(middle != nullptr && middle->next != nullptr && middle->next->data.id == "K15-C",
          "banyak: pointer next B ke C");

    check(list.insertBack(makeCandidate("K15-B")) == nullptr, "duplikat: insertBack ditolak");
    check(list.count() == 3, "duplikat: count tetap 3");

    list.insertFront(makeCandidate("K15-Z"));
    check(idsEqual(idsOf(list), {"K15-Z", "K15-A", "K15-B", "K15-C"}), "insertFront: Z di awal");

    list.insertAfter("K15-A", makeCandidate("K15-X"));
    check(idsEqual(idsOf(list), {"K15-Z", "K15-A", "K15-X", "K15-B", "K15-C"}),
          "insertAfter: X setelah A");

    std::string error;
    check(!list.updateById("K15-A", makeCandidate("K15-B"), &error), "duplikat: update ke ID lain ditolak");
    check(!error.empty(), "duplikat: update memberi pesan");

    check(!list.updateById("K15-TIDAK-ADA", makeCandidate("K15-Q"), &error),
          "tidak ditemukan: update false");
    check(list.findById("K15-TIDAK-ADA") == nullptr, "tidak ditemukan: findById nullptr");
    check(!list.containsId("K15-TIDAK-ADA"), "tidak ditemukan: containsId false");
}

void testDeleteAllPositions() {
    k15::LinkedList list;
    list.insertBack(makeCandidate("K15-A"));
    list.insertBack(makeCandidate("K15-B"));
    list.insertBack(makeCandidate("K15-C"));
    list.insertBack(makeCandidate("K15-D"));
    list.insertBack(makeCandidate("K15-E"));

    k15::Candidate removed;
    check(list.deleteFront(&removed) && removed.id == "K15-A", "hapus awal: A");
    check(idsEqual(idsOf(list), {"K15-B", "K15-C", "K15-D", "K15-E"}), "hapus awal: urutan sisa");

    check(list.deleteBack(&removed) && removed.id == "K15-E", "hapus akhir: E");
    check(idsEqual(idsOf(list), {"K15-B", "K15-C", "K15-D"}), "hapus akhir: urutan sisa");

    check(list.deleteById("K15-C", &removed) && removed.id == "K15-C", "hapus tengah: C");
    check(idsEqual(idsOf(list), {"K15-B", "K15-D"}), "hapus tengah: urutan sisa");

    check(list.deleteById("K15-B", &removed) && removed.id == "K15-B", "hapus head by ID: B");
    check(idsEqual(idsOf(list), {"K15-D"}), "hapus head by ID: D tersisa");

    check(list.deleteById("K15-D", &removed) && removed.id == "K15-D", "hapus tail by ID: D");
    check(list.isEmpty(), "hapus semua: list kosong");
    check(!list.deleteById("K15-D", &removed), "hapus semua: hapus ulang false");
}

void testLoadDataset() {
    k15::LinkedList list;
    const k15::CsvLoadReport report =
        k15::loadCandidatesCsv("data/dataset_synthetic.csv", list, true);

    check(report.loaded == 30, "csv utama: loaded 30");
    check(report.data_lines == 30, "csv utama: data_lines 30");
    check(report.skipped == 0, "csv utama: skipped 0");
    check(report.duplicates == 0, "csv utama: duplicates 0");
    check(report.errors.empty(), "csv utama: tanpa error/peringatan");
    check(list.count() == 30, "csv utama: count 30");

    bool allValid = true;
    bool unique = true;
    int index = 0;
    std::vector<std::string> seen;
    for (k15::Node* cur = list.head(); cur != nullptr; cur = cur->next, ++index) {
        if (cur->data.status != "VALID") allValid = false;
        for (const std::string& id : seen) {
            if (id == cur->data.id) unique = false;
        }
        seen.push_back(cur->data.id);
    }
    check(allValid, "csv utama: semua status VALID");
    check(unique, "csv utama: semua ID unik");
    check(list.findById("K15-001") != nullptr, "csv utama: K15-001 ditemukan");
    check(list.findById("K15-030") != nullptr, "csv utama: K15-030 ditemukan");
}

void testLoadParseFailure() {
    k15::LinkedList list;
    const k15::CsvLoadReport report =
        k15::loadCandidatesCsv("tests/fixtures/csv_parse_failure.csv", list, true);
    const std::string allErrors = errorsJoined(report);

    check(report.loaded == 3, "csv gagal parse: loaded 3");
    check(report.data_lines == 6, "csv gagal parse: data_lines 6");
    check(report.skipped == 3, "csv gagal parse: skipped 3");
    check(report.duplicates == 1, "csv gagal parse: duplicates 1");
    check(contains(allErrors, "baris 4"), "csv gagal parse: lapor baris 4 (angka)");
    check(contains(allErrors, "baris 5"), "csv gagal parse: lapor baris 5 (kolom)");
    check(contains(allErrors, "baris 6"), "csv gagal parse: lapor baris 6 (duplikat)");
    check(list.count() == 3, "csv gagal parse: hanya record valid utuh masuk");
    check(list.findById("K15-903") == nullptr, "csv gagal parse: record parsial tidak masuk");
    check(list.findById("K15-904") == nullptr, "csv gagal parse: kolom kurang tidak masuk");
    check(list.findById("K15-901") != nullptr, "csv gagal parse: K15-901 ada");
    check(list.findById("K15-902") != nullptr, "csv gagal parse: K15-902 ada");
    check(list.findById("K15-905") != nullptr, "csv gagal parse: K15-905 ada");
}

void testLoadStatusCases() {
    k15::LinkedList list;
    const k15::CsvLoadReport report =
        k15::loadCandidatesCsv("tests/fixtures/csv_status_cases.csv", list, true);

    check(report.loaded == 5, "csv status: loaded 5");
    check(report.skipped == 0, "csv status: skipped 0");
    check(list.count() == 5, "csv status: count 5");

    check(list.findById("K15-911") && list.findById("K15-911")->data.status == "VALID",
          "csv status: K15-911 VALID");
    check(list.findById("K15-912") && list.findById("K15-912")->data.status == "INVALID",
          "csv status: K15-912 INVALID (kebutuhan 0)");
    check(list.findById("K15-913") && list.findById("K15-913")->data.status == "DATA_INCOMPLETE",
          "csv status: K15-913 DATA_INCOMPLETE (stok kosong)");
    check(std::isnan(list.findById("K15-913")->data.stok_pupuk_kg),
          "csv status: stok kosong bukan 0");
    check(list.findById("K15-914") && list.findById("K15-914")->data.status == "INVALID",
          "csv status: K15-914 INVALID (urgensi 7)");
    check(list.findById("K15-915") && list.findById("K15-915")->data.status == "INVALID",
          "csv status: K15-915 INVALID (tahap bunga)");
}

void testMoveOwnership() {
    k15::LinkedList source;
    source.insertBack(makeCandidate("K15-M1"));
    source.insertBack(makeCandidate("K15-M2"));

    k15::LinkedList target(std::move(source));
    check(source.isEmpty(), "move: source kosong");
    check(target.count() == 2, "move: target memiliki 2 node");

    k15::LinkedList assigned;
    assigned.insertBack(makeCandidate("K15-LAMA"));
    assigned = std::move(target);
    check(assigned.count() == 2, "move assignment: jumlah benar");
    check(assigned.findById("K15-M1") != nullptr, "move assignment: data terbawa");
}

} // namespace

int main() {
    std::cout << "=== Tes tahap 04 - Linked List, Pointer, CRUD, CSV ===\n";
    testEmptyList();
    testSingleNode();
    testManyNodesAndDuplicate();
    testDeleteAllPositions();
    testLoadDataset();
    testLoadParseFailure();
    testLoadStatusCases();
    testMoveOwnership();

    std::cout << "\nchecks=" << checks << " failures=" << failures << "\n";
    if (failures == 0) {
        std::cout << "RESULT: PASS\n";
        return 0;
    }
    std::cout << "RESULT: FAIL\n";
    return 1;
}
