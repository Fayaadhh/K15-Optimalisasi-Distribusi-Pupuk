// K15 - Pengujian tahap 09: Stack LIFO manual, riwayat/undo, simpan/muat CSV
// transactional, escaping, dan penanganan file rusak. Tanpa framework eksternal.

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "action_stack.h"
#include "candidate.h"
#include "file_store.h"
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

bool approx(double a, double b, double eps = 1e-12) {
    return std::fabs(a - b) <= eps;
}

bool contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

std::string errorsJoined(const k15::FileIoResult& result) {
    std::string all;
    for (const std::string& error : result.errors) {
        all += error;
        all += '\n';
    }
    return all;
}

k15::Candidate makeCandidate(const std::string& id, double kebutuhan = 100.0,
                             double luas = 1.0, double stok = 50.0,
                             double jarak = 5.0, int urgensi = 2,
                             const std::string& tahap = "vegetatif",
                             const std::string& nama = "") {
    k15::Candidate c;
    c.id = id;
    c.nama_lokasi = nama.empty() ? ("Desa Fiktif " + id) : nama;
    c.kebutuhan_pupuk_kg = kebutuhan;
    c.luas_lahan_ha = luas;
    c.tahap_pertumbuhan = tahap;
    c.stok_pupuk_kg = stok;
    c.jarak_km = jarak;
    c.urgensi_level = urgensi;
    k15::evaluateStatus(c);
    return c;
}

bool sameValue(double a, double b) {
    if (std::isnan(a) && std::isnan(b)) return true;
    if (std::isnan(a) || std::isnan(b)) return false;
    return approx(a, b);
}

bool sameCandidate(const k15::Candidate& a, const k15::Candidate& b) {
    return a.id == b.id && a.nama_lokasi == b.nama_lokasi &&
           sameValue(a.kebutuhan_pupuk_kg, b.kebutuhan_pupuk_kg) &&
           sameValue(a.luas_lahan_ha, b.luas_lahan_ha) &&
           a.tahap_pertumbuhan == b.tahap_pertumbuhan &&
           sameValue(a.stok_pupuk_kg, b.stok_pupuk_kg) &&
           sameValue(a.jarak_km, b.jarak_km) &&
           a.urgensi_level == b.urgensi_level && a.status == b.status;
}

bool listsEqual(const k15::LinkedList& a, const k15::LinkedList& b) {
    k15::Node* x = a.head();
    k15::Node* y = b.head();
    while (x != nullptr && y != nullptr) {
        if (!sameCandidate(x->data, y->data)) return false;
        x = x->next;
        y = y->next;
    }
    return x == nullptr && y == nullptr;
}

void writeFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out << content;
}

k15::Action makeAction(k15::ActionType type, const std::string& id,
                       bool undoable, const std::string& label = "") {
    k15::Action action;
    action.type = type;
    action.id = id;
    action.label = label.empty() ? (std::string(k15::actionTypeName(type)) + " " + id)
                                 : label;
    action.undoable = undoable;
    return action;
}

void testStack() {
    k15::ActionStack stack;
    check(stack.isEmpty() && stack.size() == 0, "stack: awal kosong");
    k15::Action out;
    check(!stack.pop(out) && !stack.peek(out), "stack: pop/peek kosong gagal");

    check(stack.push(makeAction(k15::ActionType::Add, "A", true)), "stack: push A");
    check(stack.push(makeAction(k15::ActionType::Add, "B", true)), "stack: push B");
    check(stack.push(makeAction(k15::ActionType::Add, "C", true)), "stack: push C");
    check(stack.size() == 3, "stack: size=3 setelah 3 push");
    check(stack.peek(out) && out.id == "C", "stack: peek puncak=C (LIFO)");
    check(stack.atFromTop(0) != nullptr && stack.atFromTop(0)->id == "C",
          "stack: atFromTop(0)=C");
    check(stack.atFromTop(1) != nullptr && stack.atFromTop(1)->id == "B",
          "stack: atFromTop(1)=B");
    check(stack.atFromTop(2) != nullptr && stack.atFromTop(2)->id == "A",
          "stack: atFromTop(2)=A");
    check(stack.atFromTop(3) == nullptr, "stack: atFromTop di luar batas=null");

    check(stack.pop(out) && out.id == "C", "stack: pop pertama=C");
    check(stack.pop(out) && out.id == "B", "stack: pop kedua=B");
    check(stack.pop(out) && out.id == "A", "stack: pop ketiga=A");
    check(stack.isEmpty(), "stack: kosong setelah semua pop");

    stack.clear();
    bool allPushed = true;
    for (std::size_t i = 0; i < k15::ActionStack::CAPACITY; ++i) {
        if (!stack.push(makeAction(k15::ActionType::Add, "X" + std::to_string(i), true))) {
            allPushed = false;
        }
    }
    check(allPushed && stack.size() == k15::ActionStack::CAPACITY,
          "stack: push sampai kapasitas penuh");
    check(!stack.push(makeAction(k15::ActionType::Add, "OVERFLOW", true)),
          "stack: push melebihi kapasitas ditolak (overflow)");
    check(stack.size() == k15::ActionStack::CAPACITY,
          "stack: size tetap saat overflow");
    check(stack.peek(out) && out.id == "X" + std::to_string(k15::ActionStack::CAPACITY - 1),
          "stack: puncak tidak berubah saat overflow");
    stack.clear();
    check(stack.isEmpty() && stack.size() == 0, "stack: clear mengosongkan");
}

void testUndo() {
    {
        k15::LinkedList list;
        k15::ActionStack stack;
        const k15::UndoResult result = k15::undoLastAction(list, stack);
        check(!result.ok && contains(result.message, "kosong"),
              "undo: riwayat kosong ditolak");
    }

    {
        k15::LinkedList list;
        k15::ActionStack stack;
        list.insertBack(makeCandidate("K15-U1"));
        stack.push(makeAction(k15::ActionType::Add, "K15-U1", true));
        const k15::UndoResult result = k15::undoLastAction(list, stack);
        check(result.ok && list.count() == 0 && list.findById("K15-U1") == nullptr,
              "undo ADD: record baru dihapus kembali");
    }

    {
        k15::LinkedList list;
        k15::ActionStack stack;
        list.insertBack(makeCandidate("K15-U2", 100.0, 1.0));
        const k15::Candidate before = list.findById("K15-U2")->data;
        list.updateById("K15-U2", makeCandidate("K15-U2", 100.0, 4.0));
        k15::Action action = makeAction(k15::ActionType::Update, "K15-U2", true);
        action.before = before;
        action.has_snapshot = true;
        stack.push(action);
        const k15::UndoResult result = k15::undoLastAction(list, stack);
        check(result.ok && approx(list.findById("K15-U2")->data.luas_lahan_ha, 1.0),
              "undo UPDATE: nilai lama dipulihkan");
    }

    {
        k15::LinkedList list;
        k15::ActionStack stack;
        list.insertBack(makeCandidate("K15-OLD"));
        const k15::Candidate before = list.findById("K15-OLD")->data;
        list.updateById("K15-OLD", makeCandidate("K15-NEW"));
        k15::Action action = makeAction(k15::ActionType::Update, "K15-NEW", true);
        action.before = before;
        action.has_snapshot = true;
        stack.push(action);
        const k15::UndoResult result = k15::undoLastAction(list, stack);
        check(result.ok && list.findById("K15-NEW") == nullptr &&
                  list.findById("K15-OLD") != nullptr,
              "undo UPDATE: perubahan ID dipulihkan");
    }

    {
        k15::LinkedList list;
        k15::ActionStack stack;
        const k15::Candidate original = makeCandidate("K15-U3");
        list.insertBack(original);
        k15::Candidate removed;
        list.deleteById("K15-U3", &removed);
        k15::Action action = makeAction(k15::ActionType::Delete, "K15-U3", true);
        action.before = removed;
        action.has_snapshot = true;
        stack.push(action);
        const k15::UndoResult result = k15::undoLastAction(list, stack);
        check(result.ok && list.count() == 1 &&
                  sameCandidate(list.findById("K15-U3")->data, original),
              "undo DELETE: record dipulihkan utuh");
    }

    {
        k15::LinkedList list;
        k15::ActionStack stack;
        stack.push(makeAction(k15::ActionType::Save, "file.csv", false));
        const k15::UndoResult result = k15::undoLastAction(list, stack);
        check(!result.ok && contains(result.message, "tidak dapat di-undo"),
              "undo SAVE: aksi non-undo dilaporkan jujur");
    }

    {
        k15::LinkedList list;
        k15::ActionStack stack;
        list.insertBack(makeCandidate("K15-L1"));
        list.insertBack(makeCandidate("K15-L2"));
        stack.push(makeAction(k15::ActionType::Add, "K15-L1", true));
        stack.push(makeAction(k15::ActionType::Add, "K15-L2", true));
        const k15::UndoResult first = k15::undoLastAction(list, stack);
        const bool afterFirst = list.findById("K15-L2") == nullptr &&
                                list.findById("K15-L1") != nullptr;
        const k15::UndoResult second = k15::undoLastAction(list, stack);
        check(first.ok && afterFirst && second.ok && list.count() == 0,
              "undo berurutan: LIFO (L2 lalu L1)");
    }
}

void testRoundTrip() {
    const std::string path = "build/stage09_test_roundtrip.csv";
    k15::LinkedList list;
    list.insertBack(makeCandidate("K15-T01", 100.0, 2.0, 40.0, 5.0, 2, "vegetatif"));
    list.insertBack(makeCandidate("K15-T02", 80.5, 1.5, 20.25, 3.5, 3, "generatif",
                                  "Desa \"Fiktif\", Koma"));
    list.insertBack(makeCandidate("K15-T03", 9403.53, 27.74, 0.0, 0.0, 4, "awal"));

    const k15::FileIoResult saved = k15::saveCandidatesCsv(path, list);
    check(saved.ok && saved.records == 3, "file: save 3 record OK");

    std::ifstream headerIn(path);
    std::string header;
    std::getline(headerIn, header);
    check(header.rfind("id,nama_lokasi,", 0) == 0, "file: header 11 kolom konsisten");

    k15::LinkedList reloaded;
    const k15::FileIoResult loaded = k15::loadCandidatesCsvTransactional(path, reloaded);
    check(loaded.ok && loaded.records == 3, "file: load round-trip OK");
    check(reloaded.count() == 3 && listsEqual(list, reloaded),
          "file: seluruh field sama setelah round-trip (termasuk escaping koma/kutip)");

    k15::LinkedList target;
    target.insertBack(makeCandidate("K15-LAMA"));
    const k15::FileIoResult replaced =
        k15::loadCandidatesCsvTransactional(path, target);
    check(replaced.ok && target.count() == 3 && target.findById("K15-LAMA") == nullptr,
          "file: load sukses mengganti data aktif");

    std::remove(path.c_str());
}

void testTransactionalFailures() {
    const std::string header =
        "id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,"
        "stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed\n";
    const std::string row1 =
        "K15-T01,Desa Fiktif Uji 01,100,2,vegetatif,40,5,2,VALID,SYNTHETIC,42\n";
    const std::string row2 =
        "K15-T02,Desa Fiktif Uji 02,90,1.5,generatif,10,3,3,VALID,SYNTHETIC,42\n";

    k15::LinkedList target;
    target.insertBack(makeCandidate("K15-AKTIF"));

    const k15::FileIoResult missing =
        k15::loadCandidatesCsvTransactional("build/stage09_no_such_file.csv", target);
    check(!missing.ok && !missing.errors.empty() && target.count() == 1 &&
              target.findById("K15-AKTIF") != nullptr,
          "load gagal: file tidak ditemukan, data aktif utuh");

    const std::string emptyPath = "build/stage09_empty.csv";
    writeFile(emptyPath, "");
    const k15::FileIoResult empty = k15::loadCandidatesCsvTransactional(emptyPath, target);
    check(!empty.ok && contains(errorsJoined(empty), "kosong") && target.count() == 1,
          "load gagal: file kosong, data aktif utuh");

    const std::string headerOnlyPath = "build/stage09_header_only.csv";
    writeFile(headerOnlyPath, header);
    const k15::FileIoResult headerOnly =
        k15::loadCandidatesCsvTransactional(headerOnlyPath, target);
    check(!headerOnly.ok && contains(errorsJoined(headerOnly), "tidak berisi record"),
          "load gagal: hanya header, tanpa record");

    const std::string shortPath = "build/stage09_short.csv";
    writeFile(shortPath, header + "K15-T01,Desa Fiktif Uji 01,100,2,vegetatif\n");
    const k15::FileIoResult shortRows =
        k15::loadCandidatesCsvTransactional(shortPath, target);
    check(!shortRows.ok && contains(errorsJoined(shortRows), "minimal 8") &&
              target.count() == 1,
          "load gagal: field kurang, data aktif utuh");

    const std::string dupPath = "build/stage09_duplicate.csv";
    writeFile(dupPath, header + row1 + row1);
    const k15::FileIoResult dup = k15::loadCandidatesCsvTransactional(dupPath, target);
    check(!dup.ok && contains(errorsJoined(dup), "duplikat") && target.count() == 1,
          "load gagal: ID duplikat, data aktif utuh");

    const std::string invalidPath = "build/stage09_invalid.csv";
    writeFile(invalidPath, header +
              "K15-T01,Desa Fiktif Uji 01,0,2,vegetatif,40,5,2,VALID,SYNTHETIC,42\n");
    const k15::FileIoResult invalid =
        k15::loadCandidatesCsvTransactional(invalidPath, target);
    check(!invalid.ok && contains(errorsJoined(invalid), "INVALID") && target.count() == 1,
          "load gagal: record INVALID, data aktif utuh");

    const std::string badNumberPath = "build/stage09_bad_number.csv";
    writeFile(badNumberPath, header +
              "K15-T01,Desa Fiktif Uji 01,abc,2,vegetatif,40,5,2,VALID,SYNTHETIC,42\n");
    const k15::FileIoResult badNumber =
        k15::loadCandidatesCsvTransactional(badNumberPath, target);
    check(!badNumber.ok && contains(errorsJoined(badNumber), "bukan angka") &&
              target.count() == 1,
          "load gagal: angka rusak, data aktif utuh");

    const std::string noHeaderPath = "build/stage09_no_header.csv";
    writeFile(noHeaderPath, row1 + row2);
    const k15::FileIoResult noHeader =
        k15::loadCandidatesCsvTransactional(noHeaderPath, target);
    check(!noHeader.ok && contains(errorsJoined(noHeader), "header") &&
              target.count() == 1,
          "load gagal: header tidak ada, data aktif utuh");

    const std::string validPath = "build/stage09_valid.csv";
    writeFile(validPath, header + row1 + row2);
    const k15::FileIoResult valid =
        k15::loadCandidatesCsvTransactional(validPath, target);
    check(valid.ok && target.count() == 2 && target.findById("K15-AKTIF") == nullptr,
          "load sukses setelah beberapa kegagalan: data aktif diganti");

    const k15::FileIoResult saveError =
        k15::saveCandidatesCsv("build/no_such_dir/output.csv", target);
    check(!saveError.ok && !saveError.errors.empty(),
          "save gagal: direktori tujuan tidak ada, error dilaporkan");

    std::remove(emptyPath.c_str());
    std::remove(headerOnlyPath.c_str());
    std::remove(shortPath.c_str());
    std::remove(dupPath.c_str());
    std::remove(invalidPath.c_str());
    std::remove(badNumberPath.c_str());
    std::remove(noHeaderPath.c_str());
    std::remove(validPath.c_str());
}

} // namespace

int main() {
    testStack();
    testUndo();
    testRoundTrip();
    testTransactionalFailures();

    std::cout << "checks=" << checks << " failures=" << failures << "\n";
    std::cout << "RESULT: " << (failures == 0 ? "PASS" : "FAIL") << "\n";
    return failures == 0 ? 0 : 1;
}
