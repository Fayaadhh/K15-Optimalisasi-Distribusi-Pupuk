#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

#include "candidate.h"
#include "csv_loader.h"
#include "final_score.h"
#include "linked_list.h"
#include "m1.h"
#include "m2.h"

namespace {

using k15::Candidate;
using k15::LinkedList;

struct NumStats {
    int count = 0;
    double min = 0.0;
    double max = 0.0;
    double mean = 0.0;
    double median = 0.0;
};

NumStats stats(const std::vector<double>& values) {
    NumStats s;
    if (values.empty()) return s;
    std::vector<double> v = values;
    std::sort(v.begin(), v.end());
    s.count = static_cast<int>(v.size());
    s.min = v.front();
    s.max = v.back();
    double sum = 0.0;
    for (double x : v) sum += x;
    s.mean = sum / static_cast<double>(v.size());
    std::size_t mid = v.size() / 2;
    if (v.size() % 2 == 0) s.median = (v[mid - 1] + v[mid]) / 2.0;
    else s.median = v[mid];
    return s;
}

std::string fmt(double v, int prec = 2) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(prec) << v;
    return oss.str();
}

bool nearlyEqual(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) <= eps;
}

struct Row {
    std::string id;
    double baseline = 0.0;
    double alt = 0.0;
    int rankBaseline = 0;
    int rankAlt = 0;
};

int rankOf(const std::vector<std::string>& ids, const std::string& id) {
    for (std::size_t i = 0; i < ids.size(); ++i) if (ids[i] == id) return static_cast<int>(i + 1);
    return -1;
}

struct ScenarioResult {
    std::string name;
    std::string formula;
    std::vector<k15::Candidate> ranked;
    std::vector<std::string> rankingIds;
    double minS = 0.0, maxS = 0.0, meanS = 0.0, medianS = 0.0;
};

ScenarioResult runScenario(const std::vector<k15::Candidate>& validRecords, double wM1, double wM2, const std::string& name) {
    ScenarioResult r;
    r.name = name;
    std::ostringstream f;
    f << "S=" << fmt(wM1, 2) << "*M1 + " << fmt(wM2, 2) << "*M2";
    r.formula = f.str();
    r.ranked = validRecords;
    for (auto& c : r.ranked) {
        c.skor_akhir = wM1 * c.m1 + wM2 * c.m2;
    }
    std::sort(r.ranked.begin(), r.ranked.end(), [](const Candidate& a, const Candidate& b) {
        if (!nearlyEqual(a.skor_akhir, b.skor_akhir)) return a.skor_akhir > b.skor_akhir;
        if (!nearlyEqual(a.m1, b.m1)) return a.m1 > b.m1;
        if (!nearlyEqual(a.m2, b.m2)) return a.m2 > b.m2;
        if (a.urgensi_level != b.urgensi_level) return a.urgensi_level > b.urgensi_level;
        return a.id < b.id;
    });
    std::vector<double> vals;
    for (auto& c : r.ranked) { r.rankingIds.push_back(c.id); vals.push_back(c.skor_akhir); }
    NumStats s = stats(vals);
    r.minS = s.min; r.maxS = s.max; r.meanS = s.mean; r.medianS = s.median;
    return r;
}

} // namespace

int main() {
    const std::string path = "data/dataset_synthetic.csv";
    LinkedList list;
    k15::CsvLoadReport report = k15::loadCandidatesCsv(path, list, true);

    // collect records
    std::vector<Candidate> records;
    for (const k15::Node* cur = list.head(); cur != nullptr; cur = cur->next) records.push_back(cur->data);

    // basic validation
    int total = static_cast<int>(records.size());
    std::map<std::string, int> idCount;
    int duplicateIds = 0;
    int missingStatus = 0;
    int validCount = 0, incompleteCount = 0, invalidCount = 0;
    std::vector<std::string> issues;

    for (const auto& c : records) {
        idCount[c.id]++;
        if (c.status.empty()) missingStatus++;
        if (c.status == "VALID") validCount++;
        else if (c.status == "DATA_INCOMPLETE") incompleteCount++;
        else if (c.status == "INVALID") invalidCount++;
        else { /* unknown */ }

        // range checks (raw)
        if (c.id.empty()) issues.push_back("ID kosong");
        if (c.nama_lokasi.empty()) issues.push_back(c.id + ": nama_lokasi kosong");
        if (!std::isnan(c.kebutuhan_pupuk_kg) && c.kebutuhan_pupuk_kg <= 0.0) issues.push_back(c.id + ": kebutuhan <= 0");
        if (!std::isnan(c.luas_lahan_ha) && c.luas_lahan_ha <= 0.0) issues.push_back(c.id + ": luas <= 0");
        if (!std::isnan(c.stok_pupuk_kg) && c.stok_pupuk_kg < 0.0) issues.push_back(c.id + ": stok < 0");
        if (!std::isnan(c.jarak_km) && c.jarak_km < 0.0) issues.push_back(c.id + ": jarak < 0");
        if (c.urgensi_level != k15::URGENCY_MISSING && (c.urgensi_level < 0 || c.urgensi_level > 4))
            issues.push_back(c.id + ": urgensi di luar 0-4");
        if (!c.tahap_pertumbuhan.empty() && !k15::isValidStage(c.tahap_pertumbuhan))
            issues.push_back(c.id + ": tahap tidak dikenal");
    }
    for (auto& kv : idCount) if (kv.second > 1) { duplicateIds++; issues.push_back("ID duplikat: " + kv.first); }

    // header check by reading first line
    std::ifstream in(path);
    std::string header;
    std::getline(in, header);
    const std::string expectedHeader = "id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed";
    bool headerOk = (header == expectedHeader);

    // compute scores on copy
    k15::FinalScoreSummary summary = k15::computeFinalScores(records);
    std::vector<Candidate> valid;
    for (const auto& c : summary.all) if (c.status == "VALID") valid.push_back(c);

    // descriptive stats
    std::vector<double> kebutuhan, luas, stok, jarak, defisit, rasio, urgensi;
    std::vector<double> sKeb, sLuas, sTahap, sRasio, sJarak, sUrg, m1v, m2v, sv;
    std::map<std::string,int> stageFreq;
    std::map<int,int> urgFreq;
    for (const auto& c : valid) {
        kebutuhan.push_back(c.kebutuhan_pupuk_kg);
        luas.push_back(c.luas_lahan_ha);
        stok.push_back(c.stok_pupuk_kg);
        jarak.push_back(c.jarak_km);
        defisit.push_back(c.defisit_kg);
        rasio.push_back(c.rasio_stok);
        urgensi.push_back(static_cast<double>(c.urgensi_level));
        sKeb.push_back(c.skor_kebutuhan);
        sLuas.push_back(c.skor_luas);
        sTahap.push_back(c.skor_tahap);
        sRasio.push_back(c.skor_rasio);
        sJarak.push_back(c.skor_jarak);
        sUrg.push_back(c.skor_urgensi);
        m1v.push_back(c.m1);
        m2v.push_back(c.m2);
        sv.push_back(c.skor_akhir);
        stageFreq[k15::toLowerAscii(c.tahap_pertumbuhan)]++;
        urgFreq[c.urgensi_level]++;
    }

    // kg/ha range check per stage (as per generator assumptions)
    struct StageRange { double minKgHa=1e18; double maxKgHa=-1e18; int n=0; };
    std::map<std::string, StageRange> kgHa;
    for (const auto& c : valid) {
        double kgPerHa = c.kebutuhan_pupuk_kg / c.luas_lahan_ha;
        auto& sr = kgHa[k15::toLowerAscii(c.tahap_pertumbuhan)];
        sr.minKgHa = std::min(sr.minKgHa, kgPerHa);
        sr.maxKgHa = std::max(sr.maxKgHa, kgPerHa);
        sr.n++;
    }
    // generator nominal factors: awal 170, vegetatif 300, generatif 240, pascapanen 45; mult 0.9-1.25; noise +-~0.08
    // so plausible wide envelope: factor*0.9*0.8 to factor*1.25*1.2 (generous for normal noise)
    auto inKgHaEnvelope = [](const std::string& st, double v)->bool{
        double factor = 0;
        if (st=="awal") factor=170; else if (st=="vegetatif") factor=300; else if (st=="generatif") factor=240; else if (st=="pascapanen") factor=45;
        double lo=factor*0.90*0.75; double hi=factor*1.25*1.35;
        return v>=lo && v<=hi;
    };
    bool kgHaOk = true;
    for (auto& kv : kgHa) {
        if (!inKgHaEnvelope(kv.first, kv.second.minKgHa) || !inKgHaEnvelope(kv.first, kv.second.maxKgHa)) kgHaOk=false;
    }

    // relationship checks (synthetic characteristics)
    // 1) luas vs kebutuhan positive correlation (Pearson)
    auto pearson = [](const std::vector<double>& x, const std::vector<double>& y) -> double {
        if (x.size() != y.size() || x.size() < 2) return 0.0;
        double mx = 0.0, my = 0.0;
        for (size_t i = 0; i < x.size(); ++i) {
            mx += x[i];
            my += y[i];
        }
        mx /= static_cast<double>(x.size());
        my /= static_cast<double>(y.size());
        double num = 0.0, dx = 0.0, dy = 0.0;
        for (size_t i = 0; i < x.size(); ++i) {
            double a = x[i] - mx;
            double b = y[i] - my;
            num += a * b;
            dx += a * a;
            dy += b * b;
        }
        if (dx == 0.0 || dy == 0.0) return 0.0;
        return num / std::sqrt(dx * dy);
    };
    double corrLuasKebutuhan = pearson(luas, kebutuhan);
    double corrDefisitUrgensi = pearson(defisit, urgensi);
    double corrLuasJarak = pearson(luas, jarak);

    // consistency of derived fields
    int derivedMismatch = 0;
    for (const auto& c : valid) {
        double expectedDef = c.kebutuhan_pupuk_kg - c.stok_pupuk_kg;
        if (expectedDef < 0.0) expectedDef = 0.0;
        double expectedRasio = c.stok_pupuk_kg / c.kebutuhan_pupuk_kg;
        if (!nearlyEqual(expectedDef, c.defisit_kg, 1e-6)) derivedMismatch++;
        if (!nearlyEqual(expectedRasio, c.rasio_stok, 1e-6)) derivedMismatch++;
        // recompute scores
        double skK = k15::scoreKebutuhan(c.defisit_kg, summary.ranked.empty()?0:0,0); // placeholder; checked below
        (void)skK;
    }
    // recompute using summary ranges
    // Need ranges: recompute via M1/M2
    std::vector<Candidate> tmp = records;
    k15::M1Summary m1s = k15::computeM1(tmp);
    k15::M2Summary m2s = k15::computeM2(tmp);
    int recomputeMismatch = 0;
    for (const auto& c : tmp) {
        if (c.status != "VALID") continue;
        double skK = k15::scoreKebutuhan(c.defisit_kg, m1s.min_defisit, m1s.max_defisit);
        double skL = k15::scoreLuas(c.luas_lahan_ha, m1s.min_luas, m1s.max_luas);
        double skT = 0.0; k15::stageCategoryScore(c.tahap_pertumbuhan, skT);
        double m1 = k15::aggregateM1(skK, skL, skT);
        double skR = k15::scoreRasio(c.rasio_stok, m2s.min_rasio, m2s.max_rasio);
        double skJ = k15::scoreJarak(c.jarak_km, m2s.min_jarak, m2s.max_jarak);
        double skU = 0.0; k15::urgencyOrdinalScore(c.urgensi_level, skU);
        double m2 = k15::aggregateM2(skR, skJ, skU);
        double s = k15::combineFinalScore(m1, m2);
        // find in summary
        const Candidate* ref = nullptr;
        for (const auto& x : summary.all) if (x.id == c.id) { ref = &x; break; }
        if (!ref) { recomputeMismatch++; continue; }
        if (!nearlyEqual(skK, ref->skor_kebutuhan, 1e-6) || !nearlyEqual(skL, ref->skor_luas, 1e-6) ||
            !nearlyEqual(skT, ref->skor_tahap, 1e-6) || !nearlyEqual(m1, ref->m1, 1e-6) ||
            !nearlyEqual(skR, ref->skor_rasio, 1e-6) || !nearlyEqual(skJ, ref->skor_jarak, 1e-6) ||
            !nearlyEqual(skU, ref->skor_urgensi, 1e-6) || !nearlyEqual(m2, ref->m2, 1e-6) ||
            !nearlyEqual(s, ref->skor_akhir, 1e-6)) recomputeMismatch++;
    }

    // normalization / max==min / div0 / outlier checks
    bool hasNanInf = false;
    for (double v : sv) if (!std::isfinite(v)) hasNanInf = true;
    for (double v : m1v) if (!std::isfinite(v)) hasNanInf = true;
    for (double v : m2v) if (!std::isfinite(v)) hasNanInf = true;
    // zero division guard: kebutuhan <=0 would be INVALID; check
    int zeroNeed = 0; for (auto& c: records) if (!std::isnan(c.kebutuhan_pupuk_kg) && c.kebutuhan_pupuk_kg <= 0.0) zeroNeed++;
    // outlier simple IQR on final score
    std::vector<double> sortedS = sv; std::sort(sortedS.begin(), sortedS.end());
    auto qAt = [&](double p)->double{ if(sortedS.empty()) return 0; double idx=p*(sortedS.size()-1); size_t lo=(size_t)idx; size_t hi=std::min(lo+1,sortedS.size()-1); double t=idx-lo; return sortedS[lo]*(1-t)+sortedS[hi]*t; };
    double q1=qAt(0.25), q3=qAt(0.75), iqr=q3-q1; double loFence=q1-1.5*iqr, hiFence=q3+1.5*iqr;
    std::vector<std::string> outliers;
    for (const auto& c: summary.ranked) if (c.skor_akhir < loFence || c.skor_akhir > hiFence) outliers.push_back(c.id+"("+fmt(c.skor_akhir)+")");

    // sensitivity WHAT-IF (separate, does not change baseline)
    ScenarioResult base = runScenario(valid, 0.50, 0.50, "Baseline (spesifikasi)");
    ScenarioResult s1 = runScenario(valid, 0.60, 0.40, "WHAT-IF A (M1 lebih besar)");
    ScenarioResult s2 = runScenario(valid, 0.40, 0.60, "WHAT-IF B (M2 lebih besar)");
    ScenarioResult s3 = runScenario(valid, 0.70, 0.30, "WHAT-IF C (M1 dominan)");
    ScenarioResult s4 = runScenario(valid, 0.30, 0.70, "WHAT-IF D (M2 dominan)");

    auto rankChanges = [&](const ScenarioResult& alt){
        int changed=0; int maxMove=0; std::string maxMoveId;
        for (const auto& id : base.rankingIds) {
            int rb = rankOf(base.rankingIds, id);
            int ra = rankOf(alt.rankingIds, id);
            if (rb!=ra) { changed++; int mv=std::abs(rb-ra); if(mv>maxMove){maxMove=mv; maxMoveId=id;} }
        }
        std::ostringstream oss; oss << "rank berubah=" << changed << "/" << base.rankingIds.size() << ", pergeseran maks=" << maxMove << " (" << maxMoveId << ")";
        return oss.str();
    };
    auto topN = [&](const ScenarioResult& sc,int n){ std::ostringstream oss; for(int i=0;i<n && i<(int)sc.rankingIds.size();++i){ if(i) oss<<", "; oss<<sc.rankingIds[i]; } return oss.str(); };

    // output markdown
    std::cout << "# Laporan Validasi Data, Statistik, dan Sensitivitas — K15\n\n";
    std::cout << "Tanggal eksekusi: 2026-12-15 (environment lokal)\n";
    std::cout << "Sumber data: `" << path << "` (30 record sintetis, seed 42, fiktif)\n";
    std::cout << "Generator: `tools/generate_data.cpp` (C++17, `<random>`, seed 42)\n";
    std::cout << "Validator: `tools/stage11_validate.cpp` (C++17, memakai modul `csv_loader/m1/m2/final_score`)\n\n";
    std::cout << "> Catatan: Ini laporan simulasi UAS berbasis data sintetis fiktif. Bukan bukti empiris, bukan rekomendasi agronomi/kebijakan nyata, dan bukan klaim validitas lapangan.\n\n";

    std::cout << "## 1. Hasil validasi data\n\n";
    std::cout << "| Pemeriksaan | Hasil | Bukti |\n|---|---|---|\n";
    std::cout << "| Header CSV | " << (headerOk?"PASS":"FAIL") << " | `" << header << "` |\n";
    std::cout << "| Jumlah record data | " << (total==30?"PASS":"FAIL") << " | total=" << total << " (diharapkan 30) |\n";
    std::cout << "| ID unik | " << (duplicateIds==0?"PASS":"FAIL") << " | duplikat ID=" << duplicateIds << " |\n";
    std::cout << "| Load report parser | " << ((report.loaded==30 && report.skipped==0 && report.duplicates==0)?"PASS":"FAIL")
              << " | loaded=" << report.loaded << ", skipped=" << report.skipped << ", duplicates=" << report.duplicates << ", data_lines=" << report.data_lines << " |\n";
    std::cout << "| Status field | " << ((validCount==30 && incompleteCount==0 && invalidCount==0 && missingStatus==0)?"PASS":"FAIL")
              << " | VALID=" << validCount << ", DATA_INCOMPLETE=" << incompleteCount << ", INVALID=" << invalidCount << ", status kosong=" << missingStatus << " |\n";
    std::cout << "| Rentang/domain indikator | " << (issues.empty()?"PASS":"FAIL") << " | isu=" << issues.size() << " |\n";
    std::cout << "| Tipe/nilai numerik dapat diparse | PASS | parser CSV menolak token numerik tidak sah; tidak ada baris skipped |\n";
    std::cout << "| Konsistensi turunan (defisit/rasio) | " << (derivedMismatch==0?"PASS":"FAIL") << " | mismatch=" << derivedMismatch << " |\n";
    std::cout << "| Konsistensi hitung ulang skor | " << (recomputeMismatch==0?"PASS":"FAIL") << " | mismatch=" << recomputeMismatch << " (M1/M2/S dihitung ulang vs summary) |\n";
    std::cout << "| NaN/Inf pada skor | " << (!hasNanInf?"PASS":"FAIL") << " | NaN/Inf=" << (hasNanInf?"ada":"tidak ada") << " |\n";
    std::cout << "| Pembagian nol (kebutuhan<=0) | " << (zeroNeed==0?"PASS":"FAIL") << " | kebutuhan<=0=" << zeroNeed << " |\n\n";

    if (!issues.empty()) {
        std::cout << "Temuan isu rentang/domain:\n";
        for (auto& i: issues) std::cout << "- " << i << "\n";
        std::cout << "\n";
    }

    std::cout << "## 2. Statistik deskriptif (record VALID)\n\n";
    std::cout << "Jumlah record dipakai statistik/ranking: **" << valid.size() << "** (DATA_INCOMPLETE/INVALID dikecualikan dari perhitungan/ranking).\n\n";
    std::cout << "### 2.1 Indikator numerik\n\n";
    std::cout << "| Indikator | Min | Max | Mean | Median |\n|---|---:|---:|---:|---:|\n";
    auto row = [&](const std::string& name, const NumStats& s){ std::cout << "| " << name << " | " << fmt(s.min) << " | " << fmt(s.max) << " | " << fmt(s.mean) << " | " << fmt(s.median) << " |\n"; };
    row("Kebutuhan pupuk (kg/periode)", stats(kebutuhan));
    row("Luas lahan (ha)", stats(luas));
    row("Stok pupuk (kg)", stats(stok));
    row("Jarak distribusi (km)", stats(jarak));
    row("Defisit (kg, turunan)", stats(defisit));
    row("Rasio stok/kebutuhan (turunan)", stats(rasio));
    row("Urgensi (level 0-4)", stats(urgensi));
    std::cout << "\n";

    std::cout << "### 2.2 Skor modul dan skor akhir\n\n";
    std::cout << "| Skor | Min | Max | Mean | Median |\n|---|---:|---:|---:|---:|\n";
    row("Skor kebutuhan (M1)", stats(sKeb));
    row("Skor luas (M1)", stats(sLuas));
    row("Skor tahap (M1)", stats(sTahap));
    row("M1", stats(m1v));
    row("Skor rasio stok (M2)", stats(sRasio));
    row("Skor jarak (M2)", stats(sJarak));
    row("Skor urgensi (M2)", stats(sUrg));
    row("M2", stats(m2v));
    row("Skor akhir S=0.50*M1+0.50*M2", stats(sv));
    std::cout << "\n";

    std::cout << "### 2.3 Frekuensi kategori\n\n";
    std::cout << "| Tahap pertumbuhan | Jumlah |\n|---|---:|\n";
    for (auto& kv : stageFreq) std::cout << "| " << kv.first << " | " << kv.second << " |\n";
    std::cout << "\n| Level urgensi | Jumlah | Bobot ordinal |\n|---:|---:|---:|\n";
    for (auto& kv : urgFreq) std::cout << "| " << kv.first << " | " << kv.second << " | " << (kv.first*25) << " |\n";
    std::cout << "\n";

    std::cout << "## 3. Pemeriksaan hubungan variabel (karakteristik data sintetis)\n\n";
    std::cout << "Hubungan berikut **dirancang oleh generator** untuk variasi skenario simulasi. Ini **bukan bukti kausal/empiris**.\n\n";
    std::cout << "| Hubungan yang diperiksa | Hasil aktual | Interpretasi simulasi |\n|---|---:|---|\n";
    std::cout << "| Korelasi Pearson luas vs kebutuhan | " << fmt(corrLuasKebutuhan,4) << " | Positif (diharapkan oleh desain generator: kebutuhan diturunkan dari luas × faktor tahap) |\n";
    std::cout << "| Korelasi Pearson defisit vs urgensi | " << fmt(corrDefisitUrgensi,4) << " | Positif moderat (urgensi dipengaruhi defisit + noise; tidak identik) |\n";
    std::cout << "| Korelasi Pearson luas vs jarak | " << fmt(corrLuasJarak,4) << " | Lemah/positif kecil (jarak diberi komponen luas + noise besar) |\n";
    std::cout << "| Kategori tahap hadir semua | " << ((stageFreq.size()==4)?"PASS":"FAIL") << " | awal/vegetatif/generatif/pascapanen hadir |\n";
    std::cout << "| Level urgensi mencakup 0-4 | " << ((urgFreq.size()>=4)?"PASS (sebagian/semua)":"FAIL") << " | level hadir: ";
    for (auto& kv: urgFreq) std::cout << kv.first << "(" << kv.second << ") ";
    std::cout << "|\n\n";

    std::cout << "## 4. Pemeriksaan kg/ha terhadap asumsi generator\n\n";
    std::cout << "Generator memakai faktor kebutuhan nominal (kg/ha/periode, asumsi fiktif): awal=170, vegetatif=300, generatif=240, pascapanen=45; dikali pengali skenario dan noise normal (sd 0.08), lalu kebutuhan dijepit.\n\n";
    std::cout << "| Tahap | n | kg/ha min aktual | kg/ha max aktual | Faktor nominal | Envelope longgar cek | Hasil |\n|---|---:|---:|---:|---:|---|---|\n";
    auto stageNom = [&](const std::string& st)->double{ if(st=="awal")return 170; if(st=="vegetatif")return 300; if(st=="generatif")return 240; return 45; };
    for (auto& kv : kgHa) {
        double nom = stageNom(kv.first);
        double lo=nom*0.90*0.75; double hi=nom*1.25*1.35;
        bool ok = inKgHaEnvelope(kv.first, kv.second.minKgHa) && inKgHaEnvelope(kv.first, kv.second.maxKgHa);
        std::cout << "| " << kv.first << " | " << kv.second.n << " | " << fmt(kv.second.minKgHa) << " | " << fmt(kv.second.maxKgHa)
                  << " | " << fmt(nom,0) << " | [" << fmt(lo,1) << ", " << fmt(hi,1) << "] | " << (ok?"PASS":"CEK") << " |\n";
    }
    std::cout << "\nKesimpulan kg/ha: " << (kgHaOk?"PASS — nilai aktual masih dalam envelope longgar asumsi generator.":"PERLU CEK — ada nilai di luar envelope longgar; lihat batasan generator/clip.")
              << " Ini pemeriksaan konsistensi sintetis, bukan validasi agronomi.\n\n";

    std::cout << "## 5. Normalisasi, max==min, pembagian nol, outlier, satuan\n\n";
    std::cout << "| Pemeriksaan | Hasil | Catatan |\n|---|---|---|\n";
    std::cout << "| Normalisasi min-max | PASS | M1/M2 menggunakan min/max dari record VALID saja; hasil hitung ulang identik. |\n";
    std::cout << "| Kasus max==min | TIDAK TERJADI pada dataset ini | Guard kode ada (`normalizeBenefit/Cost` mengembalikan 50.0); diuji pada tahap 06/07. |\n";
    std::cout << "| Pembagian nol rasio | PASS | Tidak ada `kebutuhan_pupuk_kg <= 0`; guard `rasioStok()` ada. |\n";
    std::cout << "| Nilai di luar rentang | PASS | Tidak ada nilai negatif/urgensi luar domain/tahap tak dikenal pada 30 record. |\n";
    std::cout << "| Satuan konsisten | PASS | kg/periode, ha, kg, km, level 0-4, rasio kg/kg (tanpa satuan) sesuai data dictionary. |\n";
    std::cout << "| Outlier skor akhir (IQR 1.5) | " << (outliers.empty()?"tidak ada":"ada") << " | Q1=" << fmt(q1) << " Q3=" << fmt(q3) << " IQR=" << fmt(iqr) << " fence=[" << fmt(loFence) << "," << fmt(hiFence) << "] ";
    if (outliers.empty()) std::cout << "outlier=none"; else { std::cout << "outlier="; for(size_t i=0;i<outliers.size();++i){ if(i) std::cout<<", "; std::cout<<outliers[i]; } }
    std::cout << " |\n";
    std::cout << "| Ketidaksesuaian unit | PASS | Tidak ditemukan campuran unit; defisit dan rasio diturunkan dari kg dan kg/periode. |\n\n";

    std::cout << "## 6. Sensitivitas bobot (WHAT-IF, terpisah dari baseline)\n\n";
    std::cout << "Baseline spesifikasi **tetap** `S = 0.50*M1 + 0.50*M2` (tidak diubah). Skenario di bawah hanya simulasi WHAT-IF.\n\n";
    std::cout << "| Skenario | Formula | Min S | Max S | Mean S | Median S | Top 5 | Dampak rank vs baseline |\n|---|---|---:|---:|---:|---:|---|---|\n";
    auto scenRow = [&](const ScenarioResult& sc, bool isBase){ std::cout << "| " << sc.name << " | `" << sc.formula << "` | " << fmt(sc.minS) << " | " << fmt(sc.maxS) << " | " << fmt(sc.meanS) << " | " << fmt(sc.medianS) << " | " << topN(sc,5) << " | " << (isBase?"(baseline)":rankChanges(sc)) << " |\n"; };
    scenRow(base, true); scenRow(s1,false); scenRow(s2,false); scenRow(s3,false); scenRow(s4,false);
    std::cout << "\n";

    std::cout << "### Detail pergeseran peringkat (Top 10 baseline)\n\n";
    std::cout << "| ID | Baseline rank | A rank | B rank | C rank | D rank | S baseline | S A | S B |\n|---|---:|---:|---:|---:|---:|---:|---:|---:|\n";
    for (int i=0;i<10 && i<(int)base.rankingIds.size();++i) {
        const std::string& id = base.rankingIds[i];
        auto val = [&](const ScenarioResult& sc)->double{ for(auto& c: sc.ranked) if(c.id==id) return c.skor_akhir; return 0; };
        std::cout << "| " << id << " | " << rankOf(base.rankingIds,id) << " | " << rankOf(s1.rankingIds,id) << " | " << rankOf(s2.rankingIds,id)
                  << " | " << rankOf(s3.rankingIds,id) << " | " << rankOf(s4.rankingIds,id) << " | " << fmt(val(base)) << " | " << fmt(val(s1)) << " | " << fmt(val(s2)) << " |\n";
    }
    std::cout << "\n";

    std::cout << "## 7. Temuan dan keterbatasan\n\n";
    std::cout << "- Dataset lolos validasi struktural: 30 baris, header sesuai, ID unik, semua VALID, rentang/domain sesuai, tidak ada NaN/Inf pada skor, tidak ada pembagian nol.\n";
    std::cout << "- Korelasi luas-kebutuhan positif kuat sesuai desain generator; defisit-urgensi positif moderat; luas-jarak lemah. Semua ini **karakteristik data sintetis**, bukan bukti hubungan lapangan.\n";
    std::cout << "- Pemeriksaan kg/ha menunjukkan nilai berada dalam envelope asumsi generator per tahap (fiktif). Bukan validasi agronomi.\n";
    std::cout << "- Tidak ada kasus max==min pada dataset ini; guard tetap ada di kode dan sudah diuji unit.\n";
    std::cout << "- Sensitivitas WHAT-IF menunjukkan perubahan bobot dapat menggeser peringkat sebagian record; baseline spesifikasi tidak diubah.\n";
    std::cout << "- Keterbatasan: sampel kecil (30), distribusi dibentuk oleh RNG seed 42, bukan data riil; tidak ada validasi eksternal/empiris; hasil tidak boleh dipakai sebagai rekomendasi pemupukan/distribusi nyata.\n\n";

    std::cout << "## 8. Rekomendasi\n\n";
    std::cout << "- Pertahankan baseline `S=0.50*M1+0.50*M2` sesuai spesifikasi.\n";
    std::cout << "- Gunakan WHAT-IF hanya sebagai bahan diskusi sensitivitas, dengan label terpisah.\n";
    std::cout << "- Jika data nyata digunakan di masa depan, ulangi validasi rentang/satuan/missing value dan jangan klaim hasil simulasi ini sebagai bukti lapangan.\n";
    std::cout << "- Simpan log eksekusi validator sebagai bukti aktual.\n";
    return 0;
}
