// K15 - Aplikasi console tahap 09: CRUD, Linear Search manual, Selection Sort
// manual, modul M1/M2, integrasi skor akhir S = 0.50*M1 + 0.50*M2, ranking
// final VALID, Call Stack runtime, Stack LIFO untuk riwayat/undo, serta
// simpan/muat CSV transactional. Dataset bersifat sintetis/fiktif untuk UAS.

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "action_stack.h"
#include "candidate.h"
#include "csv_loader.h"
#include "file_store.h"
#include "final_score.h"
#include "linked_list.h"
#include "m1.h"
#include "m2.h"
#include "ranking.h"
#include "searching.h"
#include "sorting.h"

namespace {

using k15::Candidate;
using k15::CsvLoadReport;
using k15::LinkedList;
using k15::URGENCY_MISSING;

const char* const DEFAULT_DATASET = "data/dataset_synthetic.csv";

std::string trim(const std::string& s) {
    std::size_t begin = 0;
    while (begin < s.size() && (s[begin] == ' ' || s[begin] == '\t')) ++begin;
    std::size_t end = s.size();
    while (end > begin && (s[end - 1] == ' ' || s[end - 1] == '\t')) --end;
    return s.substr(begin, end - begin);
}

bool readLine(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) {
        std::cout << "\n(EOF: keluar)\n";
        return false;
    }
    out = trim(out);
    return true;
}

bool parseDoubleInput(const std::string& token, double& out) {
    if (k15::isMissingToken(token)) {
        out = std::numeric_limits<double>::quiet_NaN();
        return true;
    }
    try {
        std::size_t consumed = 0;
        const double value = std::stod(token, &consumed);
        if (consumed != token.size() || !std::isfinite(value)) return false;
        out = value;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseIntInput(const std::string& token, int& out) {
    if (k15::isMissingToken(token)) {
        out = URGENCY_MISSING;
        return true;
    }
    try {
        std::size_t consumed = 0;
        const long long value = std::stoll(token, &consumed);
        if (consumed != token.size()) return false;
        if (value < static_cast<long long>(std::numeric_limits<int>::min()) ||
            value > static_cast<long long>(std::numeric_limits<int>::max())) {
            return false;
        }
        // Nilai di luar 0-4 tetap disimpan agar divalidasi menjadi INVALID.
        out = static_cast<int>(value);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

void printReport(const CsvLoadReport& report) {
    std::cout << "Muat CSV: " << report.path << "\n"
              << "  baris data=" << report.data_lines
              << " loaded=" << report.loaded
              << " skipped=" << report.skipped
              << " duplicates=" << report.duplicates << "\n";
    for (const std::string& error : report.errors) {
        std::cout << "  ! " << error << "\n";
    }
}

void printMenu() {
    std::cout << "\n=== K15 - Optimalisasi Distribusi Pupuk (M1+M2, skor akhir, ranking) ===\n"
              << "1. Muat 30 record dari CSV\n"
              << "2. Tampilkan semua record\n"
              << "3. Tambah record\n"
              << "4. Ubah record (berdasarkan ID)\n"
              << "5. Hapus record (berdasarkan ID)\n"
              << "6. Cari record berdasarkan ID (Linear Search)\n"
              << "7. Cari record berdasarkan nama (Linear Search)\n"
              << "8. Hitung jumlah record\n"
              << "9. Kosongkan list\n"
              << "10. Ranking final VALID (S = 0.50*M1 + 0.50*M2 + Call Stack)\n"
              << "11. Hitung skor M1 Kebutuhan (bobot 50/30/20)\n"
              << "12. Hitung skor M2 Distribusi (bobot 50/30/20)\n"
              << "13. Hitung/tampilkan skor komponen + skor akhir semua record\n"
              << "14. Tampilkan riwayat aksi (Stack LIFO)\n"
              << "15. Simpan data ke file CSV\n"
              << "16. Muat data dari file CSV (transactional)\n"
              << "17. Undo aksi terakhir (Stack LIFO)\n"
              << "0. Keluar\n"
              << "Pilih menu: ";
}

bool inputNewCandidate(Candidate& c) {
    std::string input;

    if (!readLine("ID (mis. K15-031): ", input)) return false;
    c.id = input;
    if (!readLine("Nama lokasi: ", input)) return false;
    c.nama_lokasi = input;

    if (!readLine("Kebutuhan pupuk (kg/periode): ", input)) return false;
    if (!parseDoubleInput(input, c.kebutuhan_pupuk_kg)) {
        std::cout << "Kebutuhan bukan angka yang sah.\n";
        return false;
    }

    if (!readLine("Luas lahan (ha): ", input)) return false;
    if (!parseDoubleInput(input, c.luas_lahan_ha)) {
        std::cout << "Luas lahan bukan angka yang sah.\n";
        return false;
    }

    if (!readLine("Tahap (awal/vegetatif/generatif/pascapanen): ", input)) return false;
    c.tahap_pertumbuhan = input;

    if (!readLine("Stok pupuk (kg): ", input)) return false;
    if (!parseDoubleInput(input, c.stok_pupuk_kg)) {
        std::cout << "Stok bukan angka yang sah.\n";
        return false;
    }

    if (!readLine("Jarak distribusi (km): ", input)) return false;
    if (!parseDoubleInput(input, c.jarak_km)) {
        std::cout << "Jarak bukan angka yang sah.\n";
        return false;
    }

    if (!readLine("Urgensi level (0-4): ", input)) return false;
    if (!parseIntInput(input, c.urgensi_level)) {
        std::cout << "Urgensi bukan bilangan bulat yang sah.\n";
        return false;
    }

    return true;
}

void handleUpdate(LinkedList& list, k15::ActionStack& history) {
    std::string targetId;
    if (!readLine("ID yang diubah: ", targetId)) return;

    k15::Node* target = list.findById(targetId);
    if (target == nullptr) {
        std::cout << "Data tidak ditemukan: " << targetId << "\n";
        return;
    }

    const Candidate before = target->data;
    Candidate updated = target->data;
    std::string input;

    std::cout << "Kosongkan input untuk mempertahankan nilai lama.\n";
    if (!readLine("ID baru [" + updated.id + "]: ", input)) return;
    if (!input.empty()) updated.id = input;

    if (!readLine("Nama baru [" + updated.nama_lokasi + "]: ", input)) return;
    if (!input.empty()) updated.nama_lokasi = input;

    if (!readLine("Kebutuhan baru: ", input)) return;
    if (!input.empty() && !parseDoubleInput(input, updated.kebutuhan_pupuk_kg)) {
        std::cout << "Kebutuhan bukan angka yang sah. Perubahan dibatalkan.\n";
        return;
    }

    if (!readLine("Luas baru: ", input)) return;
    if (!input.empty() && !parseDoubleInput(input, updated.luas_lahan_ha)) {
        std::cout << "Luas bukan angka yang sah. Perubahan dibatalkan.\n";
        return;
    }

    if (!readLine("Tahap baru: ", input)) return;
    if (!input.empty()) updated.tahap_pertumbuhan = input;

    if (!readLine("Stok baru: ", input)) return;
    if (!input.empty() && !parseDoubleInput(input, updated.stok_pupuk_kg)) {
        std::cout << "Stok bukan angka yang sah. Perubahan dibatalkan.\n";
        return;
    }

    if (!readLine("Jarak baru: ", input)) return;
    if (!input.empty() && !parseDoubleInput(input, updated.jarak_km)) {
        std::cout << "Jarak bukan angka yang sah. Perubahan dibatalkan.\n";
        return;
    }

    if (!readLine("Urgensi baru (0-4): ", input)) return;
    if (!input.empty() && !parseIntInput(input, updated.urgensi_level)) {
        std::cout << "Urgensi bukan bilangan bulat yang sah. Perubahan dibatalkan.\n";
        return;
    }

    std::string error;
    if (list.updateById(targetId, updated, &error)) {
        k15::Node* refreshed = list.findById(updated.id);
        const std::string status = refreshed != nullptr ? refreshed->data.status : updated.status;
        k15::Action action;
        action.type = k15::ActionType::Update;
        action.label = "Ubah " + targetId + " -> " + updated.id;
        action.id = updated.id;
        action.before = before;
        action.has_snapshot = true;
        action.undoable = true;
        history.push(action);
        std::cout << "Record diperbarui. Status: " << status << "\n";
    } else {
        std::cout << "Gagal memperbarui: " << error << "\n";
    }
}

void handleDelete(LinkedList& list, k15::ActionStack& history) {
    std::string id;
    if (!readLine("ID yang dihapus: ", id)) return;

    std::string confirm;
    if (!readLine("Yakin hapus " + id + "? (y/n): ", confirm)) return;
    if (confirm != "y" && confirm != "Y") {
        std::cout << "Dibatalkan.\n";
        return;
    }

    Candidate removed;
    if (list.deleteById(id, &removed)) {
        k15::Action action;
        action.type = k15::ActionType::Delete;
        action.label = "Hapus " + removed.id + " - " + removed.nama_lokasi;
        action.id = removed.id;
        action.before = removed;
        action.has_snapshot = true;
        action.undoable = true;
        history.push(action);
        std::cout << "Dihapus: " << removed.id << " - " << removed.nama_lokasi << "\n";
    } else {
        std::cout << "Data tidak ditemukan: " << id << "\n";
    }
}

void handleFind(LinkedList& list) {
    std::string id;
    if (!readLine("ID yang dicari: ", id)) return;

    k15::Node* node = k15::linearSearchById(list, id);
    if (node == nullptr) {
        std::cout << "Data tidak ditemukan: " << id << "\n";
        return;
    }
    k15::printCandidateTableHeader(std::cout);
    k15::printCandidateRow(std::cout, node->data);
}

void handleFindByName(LinkedList& list) {
    std::string needle;
    if (!readLine("Nama lokasi (substring): ", needle)) return;

    std::vector<k15::Node*> found;
    k15::linearSearchByNameContains(list, needle, found);
    if (found.empty()) {
        std::cout << "Tidak ada nama yang cocok: " << needle << "\n";
        return;
    }
    std::cout << "Ditemukan " << found.size() << " record:\n";
    k15::printCandidateTableHeader(std::cout);
    for (k15::Node* node : found) {
        k15::printCandidateRow(std::cout, node->data);
    }
}

void handleShowRanking(const LinkedList& list) {
    std::cout << "\n[Call Stack runtime: showFinalRanking -> buildFinalRanking"
                 " -> calculateFinalScores -> combineFinalScore]\n";
    k15::showFinalRanking(list, std::cout, &std::cout);
    std::cout << "Catatan: skor akhir adalah simulasi UAS, bukan rekomendasi agronomi.\n";
}

void handleShowFinalScores(const LinkedList& list) {
    const k15::FinalScoreSummary summary = k15::computeFinalScoresFromList(list);
    k15::printFinalScoreTable(std::cout, summary);
    std::cout << "Ringkasan final: total=" << summary.total
              << " valid=" << summary.valid
              << " excluded=" << summary.excluded << '\n';
    k15::printExcludedReasons(std::cout, summary);
    std::cout << "Catatan: S = 0.50*M1 + 0.50*M2; simulasi UAS, bukan rekomendasi agronomi.\n";
}

void printFileReport(const k15::FileIoResult& result) {
    std::cout << (result.ok ? "OK" : "GAGAL") << ": " << result.path;
    if (result.ok) std::cout << " records=" << result.records;
    std::cout << "\n";
    for (const std::string& error : result.errors) {
        std::cout << "  ! " << error << "\n";
    }
}

void handleHistory(const k15::ActionStack& history) {
    std::cout << "Riwayat aksi (Stack LIFO, kapasitas=" << history.capacity()
              << ", isi=" << history.size() << "):\n";
    if (history.isEmpty()) {
        std::cout << "  (kosong)\n";
        return;
    }
    for (std::size_t i = 0; i < history.size(); ++i) {
        const k15::Action* action = history.atFromTop(i);
        if (action == nullptr) continue;
        std::cout << "  " << (i + 1) << ". "
                  << (i == 0 ? "[top] " : "      ")
                  << k15::actionTypeName(action->type) << ": " << action->label
                  << (action->undoable ? " (undo-able)" : " (tidak undo-able)") << "\n";
    }
}

void handleSaveFile(const LinkedList& list, k15::ActionStack& history) {
    std::string path;
    if (!readLine("Path file CSV [data/output_k15.csv]: ", path)) return;
    if (path.empty()) path = "data/output_k15.csv";

    const k15::FileIoResult result = k15::saveCandidatesCsv(path, list);
    printFileReport(result);
    if (result.ok) {
        k15::Action action;
        action.type = k15::ActionType::Save;
        action.label = "Simpan " + std::to_string(result.records) + " record ke " + path;
        action.undoable = false;
        history.push(action);
    }
}

void handleLoadFile(LinkedList& list, k15::ActionStack& history) {
    std::string path;
    if (!readLine("Path file CSV [data/output_k15.csv]: ", path)) return;
    if (path.empty()) path = "data/output_k15.csv";

    const k15::FileIoResult result = k15::loadCandidatesCsvTransactional(path, list);
    printFileReport(result);
    if (result.ok) {
        k15::Action action;
        action.type = k15::ActionType::Load;
        action.label = "Muat " + std::to_string(result.records) + " record dari " + path;
        action.undoable = false;
        history.push(action);
        std::cout << "Data aktif diganti. Jumlah record: " << list.count() << "\n";
    } else {
        std::cout << "Data aktif tidak diubah (load transactional ditolak).\n";
    }
}

void handleUndo(LinkedList& list, k15::ActionStack& history) {
    const k15::UndoResult result = k15::undoLastAction(list, history);
    std::cout << (result.ok ? "OK: " : "INFO: ") << result.message << "\n";
    std::cout << "Jumlah record sekarang: " << list.count()
              << " ; riwayat tersisa: " << history.size() << "\n";
}

void handleShowM1(const LinkedList& list) {
    std::vector<Candidate> records;
    const k15::M1Summary summary = k15::computeM1FromList(list, records);
    k15::printM1Summary(std::cout, summary);
    k15::printM1Table(std::cout, records);
    std::cout << "Catatan: skor M1 adalah simulasi UAS, bukan rekomendasi agronomi.\n";
}

void handleShowM2(const LinkedList& list) {
    std::vector<Candidate> records;
    const k15::M2Summary summary = k15::computeM2FromList(list, records);
    k15::printM2Summary(std::cout, summary);
    k15::printM2Table(std::cout, records);
    std::cout << "Catatan: skor M2 adalah simulasi UAS, bukan rekomendasi agronomi.\n";
}

int readMenuChoice() {
    std::string input;
    if (!readLine("", input)) return -1;
    try {
        std::size_t consumed = 0;
        const int value = std::stoi(input, &consumed);
        if (consumed != input.size()) return -99;
        return value;
    } catch (const std::exception&) {
        return -99;
    }
}

int runInteractive() {
    LinkedList list;
    k15::ActionStack history;
    bool running = true;

    while (running) {
        printMenu();
        const int choice = readMenuChoice();
        if (choice == -1) break;

        switch (choice) {
            case 1: {
                const CsvLoadReport report = k15::loadCandidatesCsv(DEFAULT_DATASET, list, true);
                printReport(report);
                std::cout << "Jumlah record di list: " << list.count() << "\n";
                if (report.loaded > 0) {
                    k15::Action action;
                    action.type = k15::ActionType::Load;
                    action.label = "Muat dataset bawaan (" +
                                   std::to_string(report.loaded) + " record)";
                    action.undoable = false;
                    history.push(action);
                }
                break;
            }
            case 2:
                list.traverse(std::cout);
                break;
            case 3: {
                Candidate c;
                if (inputNewCandidate(c)) {
                    k15::Node* node = list.insertBack(c);
                    if (node == nullptr) {
                        std::cout << "Gagal menambah: ID duplikat (" << c.id << ").\n";
                    } else {
                        k15::Action action;
                        action.type = k15::ActionType::Add;
                        action.label = "Tambah " + node->data.id + " - " + node->data.nama_lokasi;
                        action.id = node->data.id;
                        action.has_snapshot = false;
                        action.undoable = true;
                        history.push(action);
                        std::cout << "Ditambahkan: " << node->data.id
                                  << " status=" << node->data.status << "\n";
                    }
                }
                break;
            }
            case 4:
                handleUpdate(list, history);
                break;
            case 5:
                handleDelete(list, history);
                break;
            case 6:
                handleFind(list);
                break;
            case 7:
                handleFindByName(list);
                break;
            case 8:
                std::cout << "Jumlah record: " << list.count() << "\n";
                break;
            case 9:
                list.clear();
                std::cout << "List dikosongkan.\n";
                break;
            case 10:
                handleShowRanking(list);
                break;
            case 11:
                handleShowM1(list);
                break;
            case 12:
                handleShowM2(list);
                break;
            case 13:
                handleShowFinalScores(list);
                break;
            case 14:
                handleHistory(history);
                break;
            case 15:
                handleSaveFile(list, history);
                break;
            case 16:
                handleLoadFile(list, history);
                break;
            case 17:
                handleUndo(list, history);
                break;
            case 0:
                std::cout << "Keluar. Membebaskan memori linked list...\n";
                running = false;
                break;
            default:
                std::cout << "Pilihan tidak valid.\n";
                break;
        }
    }

    return 0;
}

Candidate makeDemoCandidate() {
    Candidate c;
    c.id = "K15-DEMO";
    c.nama_lokasi = "Desa Fiktif Demo";
    c.kebutuhan_pupuk_kg = 500.0;
    c.luas_lahan_ha = 2.0;
    c.tahap_pertumbuhan = "vegetatif";
    c.stok_pupuk_kg = 150.0;
    c.jarak_km = 4.0;
    c.urgensi_level = 3;
    return c;
}

int runDemo() {
    LinkedList list;
    const CsvLoadReport report = k15::loadCandidatesCsv(DEFAULT_DATASET, list, true);
    printReport(report);

    std::cout << "count=" << list.count()
              << " head=" << (list.head() != nullptr ? list.head()->data.id : "(null)")
              << "\n";

    std::cout << "Cuplikan (3 baris pertama):\n";
    k15::printCandidateTableHeader(std::cout);
    int shown = 0;
    for (k15::Node* cur = list.head(); cur != nullptr && shown < 3; cur = cur->next, ++shown) {
        k15::printCandidateRow(std::cout, cur->data);
    }

    std::cout << "find K15-001=" << (list.findById("K15-001") ? "ada" : "tidak")
              << " find K15-030=" << (list.findById("K15-030") ? "ada" : "tidak")
              << " find K15-999=" << (list.findById("K15-999") ? "ada" : "tidak") << "\n";

    Candidate demo = makeDemoCandidate();
    k15::Node* inserted = list.insertBack(demo);
    std::cout << "insert K15-DEMO=" << (inserted ? "ok" : "gagal")
              << " count=" << list.count() << "\n";
    std::cout << "insert duplikat K15-DEMO="
              << (list.insertBack(demo) ? "ok" : "ditolak") << "\n";

    Candidate updated = demo;
    updated.luas_lahan_ha = 2.5;
    std::string error;
    const bool updatedOk = list.updateById("K15-DEMO", updated, &error);
    std::cout << "update K15-DEMO=" << (updatedOk ? "ok" : "gagal") << " " << error << "\n";

    Candidate removed;
    std::cout << "deleteById K15-DEMO="
              << (list.deleteById("K15-DEMO", &removed) ? "ok" : "gagal")
              << " count=" << list.count() << "\n";
    std::cout << "deleteFront=" << (list.deleteFront(&removed) ? removed.id : "gagal")
              << " deleteBack=" << (list.deleteBack(&removed) ? removed.id : "gagal")
              << " count=" << list.count() << "\n";

    list.clear();
    std::cout << "setelah clear: count=" << list.count()
              << " empty=" << (list.isEmpty() ? "ya" : "tidak") << "\n";
    return 0;
}

int runDemo05() {
    LinkedList list;
    const CsvLoadReport report = k15::loadCandidatesCsv(DEFAULT_DATASET, list, true);
    printReport(report);

    k15::Node* found = k15::linearSearchById(list, "K15-001");
    k15::Node* missing = k15::linearSearchById(list, "K15-999");
    std::cout << "linearSearchById K15-001=" << (found != nullptr ? "ditemukan" : "tidak")
              << " K15-999=" << (missing != nullptr ? "ditemukan" : "tidak") << "\n";

    std::vector<k15::Node*> byName;
    k15::linearSearchByNameContains(list, "lembah", byName);
    std::cout << "linearSearchByName 'lembah'=" << byName.size() << " record\n";

    const k15::RankingResult ranking = k15::buildRanking(list);
    std::cout << "ranking total=" << ranking.total << " valid=" << ranking.valid
              << " excluded=" << ranking.excluded << "\n";
    std::cout << "top5 ranking (ID:defisit):\n";
    for (std::size_t i = 0; i < ranking.ranked.size() && i < 5; ++i) {
        std::cout << "  " << (i + 1) << ". " << ranking.ranked[i].id << ":"
                  << std::fixed << std::setprecision(2) << ranking.ranked[i].defisit_kg
                  << "\n";
    }

    std::cout << "\n[Call Stack runtime]\n";
    k15::showRanking(list, std::cout, &std::cout);
    return 0;
}

int runDemo06() {
    LinkedList list;
    const CsvLoadReport report = k15::loadCandidatesCsv(DEFAULT_DATASET, list, true);
    printReport(report);

    std::vector<Candidate> records;
    const k15::M1Summary summary = k15::computeM1FromList(list, records);
    k15::printM1Summary(std::cout, summary);
    k15::printM1Table(std::cout, records);

    std::cout << "Contoh manual K15-026: 0.5*100 + 0.3*81.1487 + 0.2*80 = 90.3446\n";
    std::cout << "Catatan: skor M1 adalah simulasi UAS, bukan rekomendasi agronomi.\n";
    return 0;
}

int runDemo07() {
    LinkedList list;
    const CsvLoadReport report = k15::loadCandidatesCsv(DEFAULT_DATASET, list, true);
    printReport(report);

    std::vector<Candidate> records;
    const k15::M2Summary summary = k15::computeM2FromList(list, records);
    k15::printM2Summary(std::cout, summary);
    k15::printM2Table(std::cout, records);

    std::cout << "Contoh manual K15-028: 0.5*100 + 0.3*24.3113 + 0.2*100 = 77.2934\n";
    std::cout << "Catatan: skor M2 adalah simulasi UAS, bukan rekomendasi agronomi.\n";
    return 0;
}

int runDemo08() {
    LinkedList list;
    const CsvLoadReport report = k15::loadCandidatesCsv(DEFAULT_DATASET, list, true);
    printReport(report);

    const k15::FinalScoreSummary summary = k15::computeFinalScoresFromList(list);
    std::cout << "Final total=" << summary.total << " valid=" << summary.valid
              << " excluded=" << summary.excluded << "\n";

    std::cout << "Top 5 ranking final (ID:M1:M2:Skor):\n";
    for (std::size_t i = 0; i < summary.ranked.size() && i < 5; ++i) {
        const Candidate& c = summary.ranked[i];
        std::cout << "  " << (i + 1) << ". " << c.id << ":"
                  << std::fixed << std::setprecision(2)
                  << c.m1 << ":" << c.m2 << ":" << c.skor_akhir << "\n";
    }

    bool consistent = true;
    for (const Candidate& c : summary.ranked) {
        if (std::fabs(c.skor_akhir - k15::combineFinalScore(c.m1, c.m2)) > 1e-9) {
            consistent = false;
            break;
        }
    }
    std::cout << "cek S=0.5*M1+0.5*M2 untuk semua VALID: "
              << (consistent ? "ok" : "salah") << "\n";

    std::cout << "\n[Call Stack runtime]\n";
    k15::showFinalRanking(list, std::cout, &std::cout);
    std::cout << "Catatan: skor akhir adalah simulasi UAS, bukan rekomendasi agronomi.\n";
    return 0;
}

bool sameValue(double a, double b) {
    if (std::isnan(a) && std::isnan(b)) return true;
    if (std::isnan(a) || std::isnan(b)) return false;
    return std::fabs(a - b) <= 1e-12;
}

bool sameCandidate(const Candidate& a, const Candidate& b) {
    return a.id == b.id &&
           a.nama_lokasi == b.nama_lokasi &&
           sameValue(a.kebutuhan_pupuk_kg, b.kebutuhan_pupuk_kg) &&
           sameValue(a.luas_lahan_ha, b.luas_lahan_ha) &&
           a.tahap_pertumbuhan == b.tahap_pertumbuhan &&
           sameValue(a.stok_pupuk_kg, b.stok_pupuk_kg) &&
           sameValue(a.jarak_km, b.jarak_km) &&
           a.urgensi_level == b.urgensi_level &&
           a.status == b.status;
}

int runDemo09() {
    LinkedList list;
    const CsvLoadReport loadReport = k15::loadCandidatesCsv(DEFAULT_DATASET, list, true);
    printReport(loadReport);

    k15::ActionStack history;
    Candidate demo = makeDemoCandidate();
    demo.id = "K15-DEMO09";
    demo.nama_lokasi = "Desa Fiktif, \"Demo\" 09";

    if (list.insertBack(demo) != nullptr) {
        k15::Action add;
        add.type = k15::ActionType::Add;
        add.label = "Tambah " + demo.id;
        add.id = demo.id;
        add.undoable = true;
        history.push(add);
    }

    k15::Node* node = list.findById("K15-DEMO09");
    Candidate before = node != nullptr ? node->data : demo;
    Candidate updated = demo;
    updated.luas_lahan_ha = 3.5;
    std::string updateError;
    if (list.updateById("K15-DEMO09", updated, &updateError)) {
        k15::Action edit;
        edit.type = k15::ActionType::Update;
        edit.label = "Ubah " + demo.id;
        edit.id = demo.id;
        edit.before = before;
        edit.has_snapshot = true;
        edit.undoable = true;
        history.push(edit);
    }

    Candidate removed;
    if (list.deleteById("K15-DEMO09", &removed)) {
        k15::Action del;
        del.type = k15::ActionType::Delete;
        del.label = "Hapus " + removed.id;
        del.id = removed.id;
        del.before = removed;
        del.has_snapshot = true;
        del.undoable = true;
        history.push(del);
    }

    std::cout << "\n[Stack riwayat LIFO sebelum undo] size=" << history.size() << "\n";
    handleHistory(history);
    std::cout << "count setelah add/update/delete=" << list.count() << "\n";

    std::cout << "\n[Undo LIFO]\n";
    handleUndo(list, history); // undo delete
    handleUndo(list, history); // undo update
    handleUndo(list, history); // undo add
    std::cout << "count setelah 3 undo=" << list.count() << "\n";

    std::cout << "\n[Simpan/muat round-trip]\n";
    const std::string roundTripPath = "build/stage09_roundtrip.csv";
    const k15::FileIoResult saved = k15::saveCandidatesCsv(roundTripPath, list);
    printFileReport(saved);

    LinkedList reloaded;
    const k15::FileIoResult loaded =
        k15::loadCandidatesCsvTransactional(roundTripPath, reloaded);
    printFileReport(loaded);

    bool same = saved.ok && loaded.ok && list.count() == reloaded.count();
    if (same) {
        k15::Node* a = list.head();
        k15::Node* b = reloaded.head();
        while (a != nullptr && b != nullptr) {
            if (!sameCandidate(a->data, b->data)) {
                same = false;
                break;
            }
            a = a->next;
            b = b->next;
        }
        if (a != nullptr || b != nullptr) same = false;
    }
    std::cout << "round-trip count " << list.count() << " -> " << reloaded.count()
              << " sama=" << (same ? "ya" : "tidak") << "\n";

    std::cout << "\n[Load transactional menolak file tidak ada]\n";
    const int beforeCount = list.count();
    const k15::FileIoResult missing =
        k15::loadCandidatesCsvTransactional("build/stage09_tidak_ada.csv", list);
    printFileReport(missing);
    std::cout << "count tetap " << beforeCount << " -> " << list.count() << "\n";

    std::cout << "Catatan: Stack ini data aplikasi (riwayat/undo), berbeda dari"
                 " Call Stack runtime pada demo ranking.\n";
    return same && !missing.ok && beforeCount == list.count() ? 0 : 1;
}

} // namespace

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--demo") {
        return runDemo();
    }
    if (argc > 1 && std::string(argv[1]) == "--demo05") {
        return runDemo05();
    }
    if (argc > 1 && std::string(argv[1]) == "--demo06") {
        return runDemo06();
    }
    if (argc > 1 && std::string(argv[1]) == "--demo07") {
        return runDemo07();
    }
    if (argc > 1 && std::string(argv[1]) == "--demo08") {
        return runDemo08();
    }
    if (argc > 1 && std::string(argv[1]) == "--demo09") {
        return runDemo09();
    }
    return runInteractive();
}
