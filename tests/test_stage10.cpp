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
    c.data_origin = "SYNTHETIC";
    c.seed = "42";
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

} // namespace

int main() {
    // 30 record, unique IDs, ranges/categories, relations
    {
        k15::CsvLoadReport r;
        k15::LinkedList list = k15::loadCandidatesCsv("data/dataset_synthetic.csv", &r);
        check(r.loaded == 30 && r.data_lines == 30 && r.skipped == 0 && r.duplicates == 0,
              "dataset load 30 records");
        check(list.count() == 30, "dataset count 30");
        std::vector<k15::Candidate> v;
        for (k15::Node* cur = list.head(); cur != nullptr; cur = cur->next) v.push_back(cur->data);
        bool unique = true;
        for (std::size_t i = 0; i < v.size(); ++i) {
            for (std::size_t j = i + 1; j < v.size(); ++j) {
                if (v[i].id == v[j].id) unique = false;
            }
        }
        check(unique, "all 30 IDs unique");
        bool ranges = true, valid = true, rel = true;
        bool sawAwal = false, sawVeg = false, sawGen = false, sawPasca = false;
        for (const auto& c : v) {
            if (c.status != "VALID") valid = false;
            if (!(c.luas_lahan_ha >= 0.5 && c.luas_lahan_ha <= 30.0)) ranges = false;
            if (!(c.kebutuhan_pupuk_kg > 0.0 && c.kebutuhan_pupuk_kg <= 12000.0)) ranges = false;
            if (!(c.stok_pupuk_kg >= 0.0 && c.stok_pupuk_kg <= 12000.0)) ranges = false;
            if (!(c.jarak_km >= 0.0 && c.jarak_km <= 40.0)) ranges = false;
            if (!(c.urgensi_level >= 0 && c.urgensi_level <= 4)) ranges = false;
            if (!(c.defisit_kg() >= 0.0)) ranges = false;
            if (c.tahap_pertumbuhan == "awal") sawAwal = true;
            else if (c.tahap_pertumbuhan == "vegetatif") sawVeg = true;
            else if (c.tahap_pertumbuhan == "generatif") sawGen = true;
            else if (c.tahap_pertumbuhan == "pascapanen") sawPasca = true;
            else ranges = false;
            double expectedDef = c.kebutuhan_pupuk_kg - c.stok_pupuk_kg;
            if (expectedDef < 0.0) expectedDef = 0.0;
            if (std::fabs(c.defisit_kg() - expectedDef) > 1e-6) rel = false;
            double perHa = c.kebutuhan_pupuk_kg / c.luas_lahan_ha;
            if (c.tahap_pertumbuhan == "awal" && !(perHa > 120.0 && perHa < 200.0)) rel = false;
            if (c.tahap_pertumbuhan == "vegetatif" && !(perHa > 220.0 && perHa < 360.0)) rel = false;
            if (c.tahap_pertumbuhan == "generatif" && !(perHa > 170.0 && perHa < 280.0)) rel = false;
            if (c.tahap_pertumbuhan == "pascapanen" && !(perHa > 50.0 && perHa < 140.0)) rel = false;
        }
        check(valid, "all 30 records VALID");
        check(ranges, "all ranges/categories covered and within limits");
        check(sawAwal && sawVeg && sawGen && sawPasca, "all 4 stages present");
        check(rel, "synthetic relations hold (deficit and kg/ha by stage)");
    }

    // CRUD + validation + pointer/list behaviors
    {
        k15::LinkedList list;
        k15::Node* n = list.insertBack(make("K15-001", "A", 100, 1, "awal", 10, 1, 1));
        check(n != nullptr && list.head() == n, "insertBack returns node and head set");
        check(list.insertBack(make("K15-001", "Dup", 100, 1, "awal", 10, 1, 1)) == nullptr,
              "duplicate insert rejected");
        check(list.count() == 1, "count after duplicate still 1");
        check(k15::linearSearchById(list, "K15-999") == nullptr, "find not found returns nullptr");
        k15::Node* found = k15::linearSearchById(list, "K15-001");
        check(found != nullptr && found->data.nama_lokasi == "A", "find found");
        k15::Candidate bad = make("K15-001", "Bad", -1, 1, "awal", 10, 1, 1);
        check(list.updateById("K15-001", bad) == k15::UpdateResult::InvalidCandidate,
              "invalid update rejected");
        k15::Candidate ok = make("K15-001", "A2", 200, 2, "vegetatif", 20, 2, 2);
        check(list.updateById("K15-001", ok) == k15::UpdateResult::Updated, "valid update");
        check(list.findById("K15-001")->data.nama_lokasi == "A2", "update persisted");
        check(list.deleteById("K15-999") == false, "remove missing false");
        check(list.deleteById("K15-001") == true && list.isEmpty(), "remove existing empties list");
    }

    // M1/M2/final normal, invalid/incomplete, tie, empty
    {
        k15::LinkedList list;
        buildManual(list);
        k15::M1Summary m1 = k15::computeM1FromList(list);
        check(m1.total == 3 && m1.valid == 3 && m1.excluded == 0, "M1 all valid");
        check(std::fabs(m1.valid_records[0].m1 - 72.5) < 1e-6, "M1 Alpha 72.5");
        check(std::fabs(m1.valid_records[1].m1 - 50.0) < 1e-6, "M1 Beta 50.0");
        check(std::fabs(m1.valid_records[2].m1 - 27.5) < 1e-6, "M1 Gamma 27.5");

        k15::M2Summary m2 = k15::computeM2FromList(list);
        check(m2.total == 3 && m2.valid == 3 && m2.excluded == 0, "M2 all valid");
        check(std::fabs(m2.valid_records[0].m2 - 77.5) < 1e-6, "M2 Alpha 77.5");
        check(std::fabs(m2.valid_records[1].m2 - 35.0) < 1e-6, "M2 Beta 35.0");
        check(std::fabs(m2.valid_records[2].m2 - 37.5) < 1e-6, "M2 Gamma 37.5");

        k15::FinalScoreSummary fin = k15::computeFinalScoresFromList(list);
        check(fin.valid == 3 && fin.excluded == 0, "final all valid");
        check(std::fabs(fin.ranked[0].skor_akhir - 75.0) < 1e-6, "final Alpha 75.0");
        check(std::fabs(fin.ranked[1].skor_akhir - 42.5) < 1e-6, "final Beta 42.5");
        check(std::fabs(fin.ranked[2].skor_akhir - 32.5) < 1e-6, "final Gamma 32.5");

        // invalid + incomplete excluded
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
        check(mr.total == 3 && mr.valid == 1 && mr.excluded == 2, "mixed excluded count");
        check(mixed.findById("I1")->data.status == "DATA_INCOMPLETE", "incomplete status kept");
        check(mixed.findById("X1")->data.status == "INVALID", "invalid status kept");
        std::string reasons;
        for (auto& e : mr.excluded_records) reasons += e.status_reason + "|";
        check(contains(reasons, "kosong/tidak diketahui") && contains(reasons, "jarak_km"),
              "exclusion reasons present");

        // empty
        k15::LinkedList empty;
        k15::FinalScoreSummary er = k15::computeFinalScoresFromList(empty);
        check(er.total == 0 && er.valid == 0 && er.ranked.empty(), "empty final report");
    }

    // tie sorting + searching
    {
        k15::Candidate a = make("K15-002", "Zeta", 100, 1, "awal", 0, 0, 0);
        k15::Candidate b = make("K15-001", "Alpha", 100, 1, "awal", 0, 0, 0);
        a.skor_akhir = 50; a.m1 = 50; a.m2 = 50; a.defisit_kg_cache = 10;
        b.skor_akhir = 50; b.m1 = 50; b.m2 = 50; b.defisit_kg_cache = 10;
        k15::Candidate arr[2] = {a, b};
        k15::selectionSortByRanking(arr, 2);
        check(arr[0].id == "K15-001" && arr[1].id == "K15-002", "tie-break by ID ascending");

        k15::LinkedList list;
        list.insertBack(a);
        list.insertBack(b);
        check(k15::linearSearchById(list, "K15-001") != nullptr, "search found");
        check(k15::linearSearchById(list, "K15-999") == nullptr, "search not found");
        std::vector<k15::Node*> hits;
        k15::linearSearchByNameContains(list, "alp", hits);
        check(hits.size() == 1, "name search case-insensitive");
        std::vector<k15::Node*> hitsEmpty;
        k15::linearSearchByNameContains(list, "", hitsEmpty);
        check(hitsEmpty.empty(), "empty needle returns empty");
    }

    // stack LIFO + undo
    {
        k15::ActionStack st;
        check(st.isEmpty() && st.size() == 0, "stack empty");
        k15::Action a1; a1.type = k15::ActionType::Add; a1.id = "A"; a1.label = "add A"; a1.undoable = true;
        k15::Action a2; a2.type = k15::ActionType::Delete; a2.id = "B"; a2.label = "del B"; a2.undoable = true;
        st.push(a1); st.push(a2);
        k15::Action top;
        check(st.size() == 2 && st.peek(top) && top.id == "B", "stack LIFO peek");
        k15::Action out;
        check(st.pop(out) && out.id == "B", "pop LIFO");
        check(st.pop(out) && out.id == "A", "pop second");
        check(!st.pop(out) && st.isEmpty(), "pop empty fails");

        k15::LinkedList list;
        k15::ActionStack undo;
        k15::Candidate c = make("K15-U1", "Undo", 100, 1, "awal", 10, 1, 1);
        list.insertBack(c);
        k15::Action ar; ar.type = k15::ActionType::Add; ar.id = c.id; ar.label = "add"; ar.undoable = true;
        undo.push(ar);
        k15::UndoResult ur = k15::undoLastAction(list, undo);
        check(ur.ok, "undo add succeeds");
        check(list.findById("K15-U1") == nullptr && undo.isEmpty(), "undo add removes record");
        check(contains(ur.message, "Tambah"), "undo message");
    }

    // save/load + invalid file rejection
    {
        k15::CsvLoadReport lr;
        k15::LinkedList list = k15::loadCandidatesCsv("data/dataset_synthetic.csv", &lr);
        const std::string out = "build/stage10_roundtrip.csv";
        k15::FileIoResult sr = k15::saveCandidatesCsv(out, list);
        check(sr.ok, std::string("save ok: ") + (sr.errors.empty() ? "" : sr.errors[0]));
        k15::LinkedList loaded;
        k15::FileIoResult rr = k15::loadCandidatesCsvTransactional(out, loaded);
        check(rr.ok && loaded.count() == 30 && rr.records == 30, "roundtrip count 30");

        const std::string bad = "build/stage10_bad.csv";
        std::ofstream f(bad);
        f << "id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed\n";
        f << "K15-X,nama,bukan_angka,1,awal,1,1,1,VALID,SYNTHETIC,42\n";
        f.close();
        k15::LinkedList target;
        target.insertBack(make("KEEP", "Keep", 100, 1, "awal", 10, 1, 1));
        k15::FileIoResult badRep = k15::loadCandidatesCsvTransactional(bad, target);
        check(!badRep.ok, "bad CSV rejected");
        check(target.count() == 1 && target.findById("KEEP") != nullptr, "target preserved after bad load");
        check(!badRep.errors.empty(), "bad load has reason");
    }

    std::cout << "checks=" << g_checks << " failures=" << g_failures << "\n";
    std::cout << (g_failures == 0 ? "RESULT: PASS" : "RESULT: FAIL") << "\n";
    return g_failures == 0 ? 0 : 1;
}
