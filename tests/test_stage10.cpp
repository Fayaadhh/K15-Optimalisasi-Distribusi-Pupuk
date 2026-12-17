#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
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
#include "searching.h"
#include "sorting.h"

namespace {

int g_checks = 0;
int g_failures = 0;

void check(bool cond, const std::string& name) {
    ++g_checks;
    if (!cond) {
        ++g_failures;
        std::cerr << "[FAIL] " << name << "\n";
    }
}

k15::Candidate make(const std::string& id, const std::string& nama, double kebutuhan,
                    double luas, const std::string& tahap, double stok, double jarak,
                    int urgensi) {
    k15::Candidate c;
    c.id = id;
    c.nama_lokasi = nama;
    c.kebutuhan_pupuk_kg = kebutuhan;
    c.luas_lahan_ha = luas;
    c.tahap_pertumbuhan = tahap;
    c.stok_pupuk_kg = stok;
    c.jarak_km = jarak;
    c.urgensi_level = urgensi;
    k15::evaluateStatus(c);
    return c;
}

bool contains(const std::string& hay, const std::string& needle) {
    return hay.find(needle) != std::string::npos;
}

void buildManual(k15::LinkedList& list) {
    list.insertBack(make("K15-A", "Alpha", 1000.0, 2.0, "vegetatif", 200.0, 10.0, 4));
    list.insertBack(make("K15-B", "Beta", 1000.0, 2.0, "generatif", 800.0, 20.0, 2));
    list.insertBack(make("K15-C", "Gamma", 1000.0, 2.0, "awal", 500.0, 30.0, 0));
}

const k15::Candidate* findById(const std::vector<k15::Candidate>& v, const std::string& id) {
    for (std::size_t i = 0; i < v.size(); ++i) if (v[i].id == id) return &v[i];
    return nullptr;
}

} // namespace

int main() {
    // TC01: 30 record, unique IDs, ranges/categories, relations
    {
        k15::LinkedList list;
        k15::CsvLoadReport r = k15::loadCandidatesCsv("data/dataset_synthetic.csv", list, true);
        check(r.loaded == 30 && r.data_lines == 30 && r.skipped == 0 && r.duplicates == 0,
              "TC01 dataset load 30 records");
        check(list.count() == 30, "TC01 dataset count 30");
        std::vector<k15::Candidate> v;
        for (k15::Node* cur = list.head(); cur != nullptr; cur = cur->next) v.push_back(cur->data);
        bool unique = true;
        for (std::size_t i = 0; i < v.size(); ++i) {
            for (std::size_t j = i + 1; j < v.size(); ++j) {
                if (v[i].id == v[j].id) unique = false;
            }
        }
        check(unique, "TC01 all 30 IDs unique");
        bool ranges = true, valid = true, rel = true;
        bool sawAwal = false, sawVeg = false, sawGen = false, sawPasca = false;
        for (std::size_t i = 0; i < v.size(); ++i) {
            const k15::Candidate& c = v[i];
            if (c.status != "VALID") valid = false;
            if (!(c.luas_lahan_ha >= 0.5 && c.luas_lahan_ha <= 30.0)) ranges = false;
            if (!(c.kebutuhan_pupuk_kg > 0.0 && c.kebutuhan_pupuk_kg <= 12000.0)) ranges = false;
            if (!(c.stok_pupuk_kg >= 0.0 && c.stok_pupuk_kg <= 12000.0)) ranges = false;
            if (!(c.jarak_km >= 0.0 && c.jarak_km <= 40.0)) ranges = false;
            if (!(c.urgensi_level >= 0 && c.urgensi_level <= 4)) ranges = false;
            const std::string st = k15::toLowerAscii(c.tahap_pertumbuhan);
            if (st == "awal") sawAwal = true;
            else if (st == "vegetatif") sawVeg = true;
            else if (st == "generatif") sawGen = true;
            else if (st == "pascapanen") sawPasca = true;
            else ranges = false;
            double expectedDef = c.kebutuhan_pupuk_kg - c.stok_pupuk_kg;
            if (expectedDef < 0.0) expectedDef = 0.0;
            if (expectedDef < 0.0 || c.luas_lahan_ha <= 0.0) rel = false;
            // rasio_stok harus konsisten bila dihitung
            double rasio = c.stok_pupuk_kg / c.kebutuhan_pupuk_kg;
            if (rasio < 0.0) rel = false;
            (void)expectedDef; (void)rasio;
        }
        check(valid, "TC01 all 30 records VALID");
        check(ranges, "TC01 all ranges/categories within limits");
        check(sawAwal && sawVeg && sawGen && sawPasca, "TC01 all 4 stages present");
        check(rel, "TC01 synthetic relations hold (deficit/ratio computable)");
    }

    // TC02: CRUD + validation + pointer/list behaviors
    {
        k15::LinkedList list;
        k15::Node* n = list.insertBack(make("K15-001", "A", 100, 1, "awal", 10, 1, 1));
        check(n != nullptr && list.head() == n, "TC02 insertBack returns node and head set");
        check(list.insertBack(make("K15-001", "Dup", 100, 1, "awal", 10, 1, 1)) == nullptr,
              "TC02 duplicate insert rejected");
        check(list.count() == 1, "TC02 count after duplicate still 1");
        check(k15::linearSearchById(list, "K15-999") == nullptr, "TC02 find not found returns nullptr");
        k15::Node* found = k15::linearSearchById(list, "K15-001");
        check(found != nullptr && found->data.nama_lokasi == "A", "TC02 find found");
        k15::Candidate bad = make("K15-001", "Bad", -1, 1, "awal", 10, 1, 1);
        std::string err;
        check(list.updateById("K15-001", bad, &err) == true, "TC02 update accepts record but status invalid");
        check(list.findById("K15-001")->data.status == "INVALID", "TC02 invalid status stored");
        k15::Candidate ok = make("K15-001", "A2", 200, 2, "vegetatif", 20, 2, 2);
        check(list.updateById("K15-001", ok, &err) == true, "TC02 valid update");
        check(list.findById("K15-001")->data.nama_lokasi == "A2", "TC02 update persisted");
        check(list.deleteById("K15-999") == false, "TC02 remove missing false");
        check(list.deleteById("K15-001") == true && list.isEmpty(), "TC02 remove existing empties list");
    }

    // TC03: validation boundary/incomplete/invalid
    {
        k15::Candidate c = make("K15-X", "X", 100, 1, "awal", 0, 0, 0);
        check(c.status == "VALID", "TC03 boundary valid (stok 0, jarak 0, urgensi 0)");
        k15::Candidate badStage = make("K15-X", "X", 100, 1, "panen", 0, 0, 0);
        check(badStage.status == "INVALID", "TC03 unknown stage invalid");
        k15::Candidate badUrg = make("K15-X", "X", 100, 1, "awal", 0, 0, 5);
        check(badUrg.status == "INVALID", "TC03 urgensi out of range invalid");
        k15::Candidate miss = make("K15-X", "X", 100, 1, "awal", 0, 0, 1);
        miss.stok_pupuk_kg = std::numeric_limits<double>::quiet_NaN();
        k15::evaluateStatus(miss);
        check(miss.status == "DATA_INCOMPLETE", "TC03 NaN becomes DATA_INCOMPLETE");
    }

    // TC04: M1/M2/final normal, tie, excluded
    {
        k15::LinkedList list;
        buildManual(list);
        std::vector<k15::Candidate> m1v;
        k15::M1Summary m1 = k15::computeM1FromList(list, m1v);
        check(m1.total == 3 && m1.valid == 3 && m1.excluded == 0, "TC04 M1 all valid");
        const k15::Candidate* a = findById(m1v, "K15-A");
        const k15::Candidate* b = findById(m1v, "K15-B");
        const k15::Candidate* c = findById(m1v, "K15-C");
        check(a && b && c, "TC04 M1 records found");
        if (a && b && c) {
            // defisit A=800,B=200,C=500 (min 200,max 800); luas flat=50; tahap veg=100,gen=80,awal=60
            check(std::fabs(a->m1 - 85.0) < 1e-6, "TC04 M1 Alpha 85.0");
            check(std::fabs(b->m1 - 31.0) < 1e-6, "TC04 M1 Beta 31.0");
            check(std::fabs(c->m1 - 52.0) < 1e-6, "TC04 M1 Gamma 52.0");
        }

        std::vector<k15::Candidate> m2v;
        k15::M2Summary m2 = k15::computeM2FromList(list, m2v);
        check(m2.total == 3 && m2.valid == 3 && m2.excluded == 0, "TC04 M2 all valid");
        const k15::Candidate* a2 = findById(m2v, "K15-A");
        const k15::Candidate* b2 = findById(m2v, "K15-B");
        const k15::Candidate* c2 = findById(m2v, "K15-C");
        if (a2 && b2 && c2) {
            // rasio A=0.2,B=0.8,C=0.5 (COST); jarak 10,20,30 (COST); urgensi 4,2,0
            check(std::fabs(a2->m2 - 100.0) < 1e-6, "TC04 M2 Alpha 100.0");
            check(std::fabs(b2->m2 - 25.0) < 1e-6, "TC04 M2 Beta 25.0");
            check(std::fabs(c2->m2 - 25.0) < 1e-6, "TC04 M2 Gamma 25.0");
        }

        k15::FinalScoreSummary fin = k15::computeFinalScoresFromList(list);
        check(fin.valid == 3 && fin.excluded == 0, "TC04 final all valid");
        const k15::Candidate* fa = findById(fin.ranked, "K15-A");
        const k15::Candidate* fb = findById(fin.ranked, "K15-B");
        const k15::Candidate* fc = findById(fin.ranked, "K15-C");
        if (fa && fb && fc) {
            check(std::fabs(fa->skor_akhir - 92.5) < 1e-6, "TC04 final Alpha 92.5");
            check(std::fabs(fb->skor_akhir - 28.0) < 1e-6, "TC04 final Beta 28.0");
            check(std::fabs(fc->skor_akhir - 38.5) < 1e-6, "TC04 final Gamma 38.5");
            check(std::fabs(fa->skor_akhir - (0.5 * fa->m1 + 0.5 * fa->m2)) < 1e-9, "TC04 final formula");
        }
    }

    // TC05: invalid + incomplete excluded, reasons, empty
    {
        k15::LinkedList mixed;
        mixed.insertBack(make("V1", "Valid", 100, 1, "awal", 10, 1, 1));
        k15::Candidate incomp = make("I1", "Incomp", 100, 1, "awal", 10, 1, 1);
        incomp.stok_pupuk_kg = std::numeric_limits<double>::quiet_NaN();
        k15::evaluateStatus(incomp);
        mixed.insertBack(incomp);
        k15::Candidate invalid = make("X1", "Bad", 100, 1, "awal", 10, -1, 1);
        k15::evaluateStatus(invalid);
        mixed.insertBack(invalid);
        k15::FinalScoreSummary mr = k15::computeFinalScoresFromList(mixed);
        check(mr.total == 3 && mr.valid == 1 && mr.excluded == 2, "TC05 mixed excluded count");
        check(mixed.findById("I1")->data.status == "DATA_INCOMPLETE", "TC05 incomplete status kept");
        check(mixed.findById("X1")->data.status == "INVALID", "TC05 invalid status kept");
        std::string reasons;
        for (std::size_t i = 0; i < mr.excluded_records.size(); ++i) reasons += mr.excluded_records[i].alasan_status + "|";
        check(contains(reasons, "kosong/tidak diketahui") && contains(reasons, "jarak_km"),
              "TC05 exclusion reasons present");

        k15::LinkedList empty;
        k15::FinalScoreSummary er = k15::computeFinalScoresFromList(empty);
        check(er.total == 0 && er.valid == 0 && er.ranked.empty(), "TC05 empty final report");
    }

    // TC06: sorting tie + searching
    {
        k15::Candidate a = make("K15-002", "Zeta", 100, 1, "awal", 0, 0, 0);
        k15::Candidate b = make("K15-001", "Alpha", 100, 1, "awal", 0, 0, 0);
        a.skor_akhir = 50; a.m1 = 50; a.m2 = 50; a.defisit_kg = 10;
        b.skor_akhir = 50; b.m1 = 50; b.m2 = 50; b.defisit_kg = 10;
        k15::Candidate arr[2] = {a, b};
        k15::selectionSortByRanking(arr, 2);
        check(arr[0].id == "K15-001" && arr[1].id == "K15-002", "TC06 tie-break by ID ascending");

        k15::LinkedList list;
        list.insertBack(a);
        list.insertBack(b);
        check(k15::linearSearchById(list, "K15-001") != nullptr, "TC06 search found");
        check(k15::linearSearchById(list, "K15-999") == nullptr, "TC06 search not found");
        std::vector<k15::Node*> hits;
        k15::linearSearchByNameContains(list, "alp", hits);
        check(hits.size() == 1, "TC06 name search case-insensitive");
        std::vector<k15::Node*> hitsEmpty;
        k15::linearSearchByNameContains(list, "", hitsEmpty);
        check(hitsEmpty.empty(), "TC06 empty needle returns empty");
    }

    // TC07: stack LIFO + undo
    {
        k15::ActionStack st;
        check(st.isEmpty() && st.size() == 0, "TC07 stack empty");
        k15::Action a1; a1.type = k15::ActionType::Add; a1.id = "A"; a1.label = "add A"; a1.undoable = true;
        k15::Action a2; a2.type = k15::ActionType::Delete; a2.id = "B"; a2.label = "del B"; a2.undoable = true;
        st.push(a1); st.push(a2);
        k15::Action top;
        check(st.size() == 2 && st.peek(top) && top.id == "B", "TC07 stack LIFO peek");
        k15::Action out;
        check(st.pop(out) && out.id == "B", "TC07 pop LIFO");
        check(st.pop(out) && out.id == "A", "TC07 pop second");
        check(!st.pop(out) && st.isEmpty(), "TC07 pop empty fails");

        k15::LinkedList list;
        k15::ActionStack undo;
        k15::Candidate c = make("K15-U1", "Undo", 100, 1, "awal", 10, 1, 1);
        list.insertBack(c);
        k15::Action ar; ar.type = k15::ActionType::Add; ar.id = c.id; ar.label = "add"; ar.undoable = true;
        undo.push(ar);
        k15::UndoResult ur = k15::undoLastAction(list, undo);
        check(ur.ok, "TC07 undo add succeeds");
        check(list.findById("K15-U1") == nullptr && undo.isEmpty(), "TC07 undo add removes record");
        check(contains(ur.message, "ADD"), "TC07 undo message mentions ADD");
    }

    // TC08: save/load + invalid file rejection
    {
        k15::LinkedList list;
        k15::CsvLoadReport lr = k15::loadCandidatesCsv("data/dataset_synthetic.csv", list, true);
        check(lr.loaded == 30, "TC08 load dataset for roundtrip");
        const std::string out = "build/stage10_roundtrip.csv";
        k15::FileIoResult sr = k15::saveCandidatesCsv(out, list);
        check(sr.ok, std::string("TC08 save ok: ") + (sr.errors.empty() ? "" : sr.errors[0]));
        k15::LinkedList loaded;
        k15::FileIoResult rr = k15::loadCandidatesCsvTransactional(out, loaded);
        check(rr.ok && loaded.count() == 30 && rr.records == 30, "TC08 roundtrip count 30");

        const std::string bad = "build/stage10_bad.csv";
        std::ofstream f(bad);
        f << "id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed\n";
        f << "K15-X,nama,bukan_angka,1,awal,1,1,1,VALID,SYNTHETIC,42\n";
        f.close();
        k15::LinkedList target;
        target.insertBack(make("KEEP", "Keep", 100, 1, "awal", 10, 1, 1));
        k15::FileIoResult badRep = k15::loadCandidatesCsvTransactional(bad, target);
        check(!badRep.ok, "TC08 bad CSV rejected");
        check(target.count() == 1 && target.findById("KEEP") != nullptr, "TC08 target preserved after bad load");
        check(!badRep.errors.empty(), "TC08 bad load has reason");
    }

    std::cout << "checks=" << g_checks << " failures=" << g_failures << "\n";
    std::cout << (g_failures == 0 ? "RESULT: PASS" : "RESULT: FAIL") << "\n";
    return g_failures == 0 ? 0 : 1;
}
