// K15 - Implementasi modul skor M1 (Kebutuhan).
#include "m1.h"

#include <iomanip>
#include <ostream>
#include <string>

namespace k15 {
namespace {

const char* const STATUS_VALID = "VALID";
const char* const STATUS_INVALID = "INVALID";

double clamp01(double v) {
    if (v < 0.0) return 0.0;
    if (v > 1.0) return 1.0;
    return v;
}

} // namespace

double normalizeBenefit(double value, double min, double max) {
    if (max == min) return 50.0;
    return 100.0 * clamp01((value - min) / (max - min));
}

double normalizeCost(double value, double min, double max) {
    if (max == min) return 50.0;
    return 100.0 * clamp01((max - value) / (max - min));
}

double scoreKebutuhan(double defisit_kg, double min_defisit, double max_defisit) {
    return normalizeBenefit(defisit_kg, min_defisit, max_defisit);
}

double scoreLuas(double luas_ha, double min_luas, double max_luas) {
    return normalizeBenefit(luas_ha, min_luas, max_luas);
}

bool stageCategoryScore(const std::string& stage, double& out) {
    const std::string t = toLowerAscii(stage);
    if (t == "awal") {
        out = 60.0;
    } else if (t == "vegetatif") {
        out = 100.0;
    } else if (t == "generatif") {
        out = 80.0;
    } else if (t == "pascapanen") {
        out = 0.0;
    } else {
        return false;
    }
    return true;
}

bool urgencyOrdinalScore(int level, double& out) {
    if (level < 0 || level > 4) return false;
    out = static_cast<double>(level) * 25.0;
    return true;
}

double aggregateM1(double skor_kebutuhan, double skor_luas, double skor_tahap) {
    return 0.50 * skor_kebutuhan + 0.30 * skor_luas + 0.20 * skor_tahap;
}

M1Summary computeM1(std::vector<Candidate>& records) {
    M1Summary summary;
    summary.total = static_cast<int>(records.size());

    std::vector<std::size_t> valid_indices;
    valid_indices.reserve(records.size());

    for (std::size_t i = 0; i < records.size(); ++i) {
        Candidate& c = records[i];
        evaluateStatus(c);
        if (c.status != STATUS_VALID) continue;

        double stage_score = 0.0;
        if (!stageCategoryScore(c.tahap_pertumbuhan, stage_score)) {
            c.status = STATUS_INVALID;
            c.alasan_status = "tahap_pertumbuhan tidak dikenal: " + c.tahap_pertumbuhan;
            continue;
        }

        double deficit = c.kebutuhan_pupuk_kg - c.stok_pupuk_kg;
        if (deficit < 0.0) deficit = 0.0;
        c.defisit_kg = deficit;
        valid_indices.push_back(i);
    }

    summary.valid = static_cast<int>(valid_indices.size());
    summary.excluded = summary.total - summary.valid;
    if (valid_indices.empty()) return summary;

    const Candidate& first = records[valid_indices[0]];
    summary.min_defisit = first.defisit_kg;
    summary.max_defisit = first.defisit_kg;
    summary.min_luas = first.luas_lahan_ha;
    summary.max_luas = first.luas_lahan_ha;

    for (std::size_t k = 1; k < valid_indices.size(); ++k) {
        const Candidate& c = records[valid_indices[k]];
        if (c.defisit_kg < summary.min_defisit) summary.min_defisit = c.defisit_kg;
        if (c.defisit_kg > summary.max_defisit) summary.max_defisit = c.defisit_kg;
        if (c.luas_lahan_ha < summary.min_luas) summary.min_luas = c.luas_lahan_ha;
        if (c.luas_lahan_ha > summary.max_luas) summary.max_luas = c.luas_lahan_ha;
    }

    summary.defisit_flat = (summary.max_defisit == summary.min_defisit);
    summary.luas_flat = (summary.max_luas == summary.min_luas);

    for (std::size_t idx : valid_indices) {
        Candidate& c = records[idx];
        c.skor_kebutuhan = scoreKebutuhan(c.defisit_kg, summary.min_defisit, summary.max_defisit);
        c.skor_luas = scoreLuas(c.luas_lahan_ha, summary.min_luas, summary.max_luas);
        stageCategoryScore(c.tahap_pertumbuhan, c.skor_tahap);
        c.m1 = aggregateM1(c.skor_kebutuhan, c.skor_luas, c.skor_tahap);
    }

    return summary;
}

M1Summary computeM1FromList(const LinkedList& list, std::vector<Candidate>& out) {
    out.clear();
    for (const Node* cur = list.head(); cur != nullptr; cur = cur->next) {
        out.push_back(cur->data);
    }
    return computeM1(out);
}

void printM1Summary(std::ostream& os, const M1Summary& summary) {
    os << "M1 ringkasan: total=" << summary.total
       << " valid=" << summary.valid
       << " excluded=" << summary.excluded << '\n'
       << std::fixed << std::setprecision(2)
       << "  defisit min=" << summary.min_defisit << " max=" << summary.max_defisit
       << (summary.defisit_flat ? " (max==min -> skor 50)" : "") << '\n'
       << "  luas    min=" << summary.min_luas << " max=" << summary.max_luas
       << (summary.luas_flat ? " (max==min -> skor 50)" : "") << '\n';
}

void printM1Table(std::ostream& os, const std::vector<Candidate>& records) {
    os << std::left << std::setw(8) << "ID"
       << std::setw(16) << "Status"
       << std::right << std::setw(12) << "Defisit"
       << std::setw(10) << "Sk.Keb"
       << std::setw(9) << "Luas"
       << std::setw(10) << "Sk.Luas"
       << std::left << "  " << std::setw(12) << "Tahap"
       << std::right << std::setw(9) << "Sk.Tahap"
       << std::setw(9) << "M1" << '\n';

    os << std::fixed << std::setprecision(2);
    for (const Candidate& c : records) {
        const bool valid = (c.status == STATUS_VALID);
        os << std::left << std::setw(8) << c.id
           << std::setw(16) << c.status
           << std::right << std::setw(12) << c.defisit_kg
           << std::setw(10) << c.skor_kebutuhan
           << std::setw(9) << c.luas_lahan_ha
           << std::setw(10) << c.skor_luas
           << std::left << "  " << std::setw(12) << c.tahap_pertumbuhan
           << std::right;
        if (valid) {
            os << std::setw(9) << c.skor_tahap << std::setw(9) << c.m1;
        } else {
            os << std::setw(9) << "-" << std::setw(9) << "-";
        }
        os << '\n';
    }
}

} // namespace k15
