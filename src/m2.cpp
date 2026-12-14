// K15 - Implementasi modul skor M2 (Distribusi).
#include "m2.h"

#include <iomanip>
#include <ostream>
#include <string>

namespace k15 {
namespace {

const char* const STATUS_VALID = "VALID";
const char* const STATUS_INVALID = "INVALID";

} // namespace

bool rasioStok(double stok_kg, double kebutuhan_kg, double& out) {
    if (kebutuhan_kg <= 0.0) return false;
    out = stok_kg / kebutuhan_kg;
    return true;
}

double scoreRasio(double rasio, double min_rasio, double max_rasio) {
    return normalizeCost(rasio, min_rasio, max_rasio);
}

double scoreJarak(double jarak_km, double min_jarak, double max_jarak) {
    return normalizeCost(jarak_km, min_jarak, max_jarak);
}

double aggregateM2(double skor_rasio, double skor_jarak, double skor_urgensi) {
    return 0.50 * skor_rasio + 0.30 * skor_jarak + 0.20 * skor_urgensi;
}

M2Summary computeM2(std::vector<Candidate>& records) {
    M2Summary summary;
    summary.total = static_cast<int>(records.size());

    std::vector<std::size_t> valid_indices;
    valid_indices.reserve(records.size());

    for (std::size_t i = 0; i < records.size(); ++i) {
        Candidate& c = records[i];
        evaluateStatus(c);
        if (c.status != STATUS_VALID) continue;

        double rasio = 0.0;
        if (!rasioStok(c.stok_pupuk_kg, c.kebutuhan_pupuk_kg, rasio)) {
            c.status = STATUS_INVALID;
            c.alasan_status = "kebutuhan_pupuk_kg<=0 (pembagian nol rasio stok)";
            continue;
        }
        c.rasio_stok = rasio;

        double urgensi = 0.0;
        if (!urgencyOrdinalScore(c.urgensi_level, urgensi)) {
            c.status = STATUS_INVALID;
            c.alasan_status = "urgensi_level di luar 0-4";
            continue;
        }
        valid_indices.push_back(i);
    }

    summary.valid = static_cast<int>(valid_indices.size());
    summary.excluded = summary.total - summary.valid;
    if (valid_indices.empty()) return summary;

    const Candidate& first = records[valid_indices[0]];
    summary.min_rasio = first.rasio_stok;
    summary.max_rasio = first.rasio_stok;
    summary.min_jarak = first.jarak_km;
    summary.max_jarak = first.jarak_km;

    for (std::size_t k = 1; k < valid_indices.size(); ++k) {
        const Candidate& c = records[valid_indices[k]];
        if (c.rasio_stok < summary.min_rasio) summary.min_rasio = c.rasio_stok;
        if (c.rasio_stok > summary.max_rasio) summary.max_rasio = c.rasio_stok;
        if (c.jarak_km < summary.min_jarak) summary.min_jarak = c.jarak_km;
        if (c.jarak_km > summary.max_jarak) summary.max_jarak = c.jarak_km;
    }

    summary.rasio_flat = (summary.max_rasio == summary.min_rasio);
    summary.jarak_flat = (summary.max_jarak == summary.min_jarak);

    for (std::size_t idx : valid_indices) {
        Candidate& c = records[idx];
        c.skor_rasio = scoreRasio(c.rasio_stok, summary.min_rasio, summary.max_rasio);
        c.skor_jarak = scoreJarak(c.jarak_km, summary.min_jarak, summary.max_jarak);
        urgencyOrdinalScore(c.urgensi_level, c.skor_urgensi);
        c.m2 = aggregateM2(c.skor_rasio, c.skor_jarak, c.skor_urgensi);
    }

    return summary;
}

M2Summary computeM2FromList(const LinkedList& list, std::vector<Candidate>& out) {
    out.clear();
    for (const Node* cur = list.head(); cur != nullptr; cur = cur->next) {
        out.push_back(cur->data);
    }
    return computeM2(out);
}

void printM2Summary(std::ostream& os, const M2Summary& summary) {
    os << "M2 ringkasan: total=" << summary.total
       << " valid=" << summary.valid
       << " excluded=" << summary.excluded << '\n'
       << std::fixed << std::setprecision(2)
       << "  rasio   min=" << summary.min_rasio << " max=" << summary.max_rasio
       << (summary.rasio_flat ? " (max==min -> skor 50)" : "") << '\n'
       << "  jarak   min=" << summary.min_jarak << " max=" << summary.max_jarak
       << (summary.jarak_flat ? " (max==min -> skor 50)" : "") << '\n';
}

void printM2Table(std::ostream& os, const std::vector<Candidate>& records) {
    os << std::left << std::setw(8) << "ID"
       << std::setw(16) << "Status"
       << std::right << std::setw(10) << "Rasio"
       << std::setw(10) << "Sk.Rasio"
       << std::setw(9) << "Jarak"
       << std::setw(10) << "Sk.Jarak"
       << std::setw(4) << "U"
       << std::setw(9) << "Sk.Urg"
       << std::setw(9) << "M2" << '\n';

    os << std::fixed << std::setprecision(2);
    for (const Candidate& c : records) {
        const bool valid = (c.status == STATUS_VALID);
        os << std::left << std::setw(8) << c.id
           << std::setw(16) << c.status
           << std::right << std::setw(10) << c.rasio_stok
           << std::setw(10) << c.skor_rasio
           << std::setw(9) << c.jarak_km
           << std::setw(10) << c.skor_jarak
           << std::setw(4) << (c.urgensi_level == URGENCY_MISSING ? std::string("?")
                                                                  : std::to_string(c.urgensi_level));
        if (valid) {
            os << std::setw(9) << c.skor_urgensi << std::setw(9) << c.m2;
        } else {
            os << std::setw(9) << "-" << std::setw(9) << "-";
        }
        os << '\n';
    }
}

} // namespace k15
