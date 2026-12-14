// K15 - Implementasi Candidate dan aturan validasi status.

#include "candidate.h"

#include <cmath>
#include <iomanip>
#include <ostream>
#include <sstream>
#include <vector>

namespace k15 {
namespace {
const char* const STATUS_INCOMPLETE = "DATA_INCOMPLETE";
const char* const STATUS_INVALID = "INVALID";
const char* const STATUS_VALID = "VALID";

std::string joinFields(const std::vector<std::string>& fields) {
    std::ostringstream oss;
    for (std::size_t i = 0; i < fields.size(); ++i) {
        if (i != 0) oss << ", ";
        oss << fields[i];
    }
    return oss.str();
}

std::string displayNumber(double value) {
    if (std::isnan(value)) return "?";
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << value;
    return oss.str();
}
} // namespace

std::string toLowerAscii(std::string s) {
    for (char& ch : s) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return s;
}

bool isMissingToken(const std::string& s) {
    const std::string t = toLowerAscii(s);
    return t.empty() || t == "tidak diketahui" || t == "tidak_diketahui" ||
           t == "unknown" || t == "null" || t == "-" || t == "n/a" || t == "na";
}

bool isValidStage(const std::string& s) {
    const std::string t = toLowerAscii(s);
    return t == "awal" || t == "vegetatif" || t == "generatif" || t == "pascapanen";
}

void evaluateStatus(Candidate& c) {
    std::vector<std::string> missing;
    std::vector<std::string> invalid;

    if (c.id.empty()) missing.push_back("id");
    if (c.nama_lokasi.empty()) missing.push_back("nama_lokasi");
    if (std::isnan(c.kebutuhan_pupuk_kg)) missing.push_back("kebutuhan_pupuk_kg");
    if (std::isnan(c.luas_lahan_ha)) missing.push_back("luas_lahan_ha");
    if (c.tahap_pertumbuhan.empty()) missing.push_back("tahap_pertumbuhan");
    if (std::isnan(c.stok_pupuk_kg)) missing.push_back("stok_pupuk_kg");
    if (std::isnan(c.jarak_km)) missing.push_back("jarak_km");
    if (c.urgensi_level == URGENCY_MISSING) missing.push_back("urgensi_level");

    if (!missing.empty()) {
        c.status = STATUS_INCOMPLETE;
        c.alasan_status = "kosong/tidak diketahui: " + joinFields(missing);
        return;
    }

    if (c.kebutuhan_pupuk_kg <= 0.0) invalid.push_back("kebutuhan_pupuk_kg<=0");
    if (c.luas_lahan_ha <= 0.0) invalid.push_back("luas_lahan_ha<=0");
    if (c.stok_pupuk_kg < 0.0) invalid.push_back("stok_pupuk_kg<0");
    if (c.jarak_km < 0.0) invalid.push_back("jarak_km<0");
    if (!isValidStage(c.tahap_pertumbuhan)) invalid.push_back("tahap_pertumbuhan tidak dikenal");
    if (c.urgensi_level < 0 || c.urgensi_level > 4) invalid.push_back("urgensi_level di luar 0-4");

    if (!invalid.empty()) {
        c.status = STATUS_INVALID;
        c.alasan_status = "di luar rentang/domain: " + joinFields(invalid);
        return;
    }

    c.status = STATUS_VALID;
    c.alasan_status = "-";
}

void printCandidateTableHeader(std::ostream& os) {
    os << std::left << std::setw(8) << "ID"
       << std::setw(24) << "Nama Lokasi"
       << std::right << std::setw(12) << "Kebutuhan"
       << std::setw(9) << "Luas"
       << std::left << "  " << std::setw(12) << "Tahap"
       << std::right << std::setw(10) << "Stok"
       << std::setw(8) << "Jarak"
       << std::setw(4) << "U"
       << "  " << std::left << std::setw(16) << "Status"
       << "Alasan" << '\n';
}

void printCandidateRow(std::ostream& os, const Candidate& c) {
    os << std::left << std::setw(8) << c.id
       << std::setw(24) << c.nama_lokasi
       << std::right << std::setw(12) << displayNumber(c.kebutuhan_pupuk_kg)
       << std::setw(9) << displayNumber(c.luas_lahan_ha)
       << std::left << "  " << std::setw(12) << c.tahap_pertumbuhan
       << std::right << std::setw(10) << displayNumber(c.stok_pupuk_kg)
       << std::setw(8) << displayNumber(c.jarak_km)
       << std::setw(4) << (c.urgensi_level == URGENCY_MISSING ? std::string("?")
                                                              : std::to_string(c.urgensi_level))
       << "  " << std::left << std::setw(16) << c.status
       << c.alasan_status << '\n';
}

} // namespace k15
