// K15 - Implementasi parser CSV manual (tanpa library eksternal).

#include "csv_loader.h"

#include <cmath>
#include <cstddef>
#include <fstream>
#include <limits>
#include <sstream>

namespace k15 {
namespace {

constexpr std::size_t COLUMN_COUNT = 11;

std::string trim(const std::string& s) {
    std::size_t begin = 0;
    while (begin < s.size() && (s[begin] == ' ' || s[begin] == '\t' || s[begin] == '\r')) {
        ++begin;
    }
    std::size_t end = s.size();
    while (end > begin && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r')) {
        --end;
    }
    return s.substr(begin, end - begin);
}

std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    for (char ch : line) {
        if (ch == ',') {
            fields.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    fields.push_back(current);
    return fields;
}

bool parseDoubleStrict(const std::string& token, double& out) {
    try {
        std::size_t consumed = 0;
        const double value = std::stod(token, &consumed);
        if (consumed != token.size()) return false;
        if (!std::isfinite(value)) return false;
        out = value;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseIntStrict(const std::string& token, int& out) {
    try {
        std::size_t consumed = 0;
        const long long value = std::stoll(token, &consumed);
        if (consumed != token.size()) return false;
        if (value < static_cast<long long>(std::numeric_limits<int>::min()) ||
            value > static_cast<long long>(std::numeric_limits<int>::max())) {
            return false;
        }
        out = static_cast<int>(value);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

// Mengisi field double. Token kosong/"tidak diketahui" -> NaN (missing).
// Token ada tetapi bukan angka -> parse gagal.
bool readDoubleField(const std::string& raw, double& out) {
    const std::string token = trim(raw);
    if (isMissingToken(token)) {
        out = std::numeric_limits<double>::quiet_NaN();
        return true;
    }
    double value = 0.0;
    if (!parseDoubleStrict(token, value)) return false;
    out = value;
    return true;
}

bool readIntField(const std::string& raw, int& out) {
    const std::string token = trim(raw);
    if (isMissingToken(token)) {
        out = URGENCY_MISSING;
        return true;
    }
    int value = 0;
    if (!parseIntStrict(token, value)) return false;
    out = value;
    return true;
}

std::string readTextField(const std::string& raw) {
    const std::string token = trim(raw);
    if (isMissingToken(token)) return "";
    return token;
}

std::string linePrefix(int lineNumber) {
    return "baris " + std::to_string(lineNumber) + ": ";
}

} // namespace

CsvLoadReport loadCandidatesCsv(const std::string& path, LinkedList& list,
                                bool clearBeforeLoad) {
    CsvLoadReport report;
    report.path = path;

    if (clearBeforeLoad) {
        list.clear();
    }

    std::ifstream input(path);
    if (!input) {
        report.errors.push_back("tidak dapat membuka file: " + path);
        return report;
    }

    std::string line;
    int lineNumber = 0;
    bool headerSeen = false;

    while (std::getline(input, line)) {
        ++lineNumber;

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (trim(line).empty()) {
            continue;
        }

        std::vector<std::string> fields = splitCsvLine(line);
        for (std::string& field : fields) {
            field = trim(field);
        }

        if (!headerSeen && !fields.empty() && fields[0] == "id") {
            headerSeen = true;
            continue;
        }
        headerSeen = true;

        ++report.data_lines;

        if (fields.size() != COLUMN_COUNT) {
            ++report.skipped;
            report.errors.push_back(linePrefix(lineNumber) + "jumlah kolom " +
                                    std::to_string(fields.size()) + ", seharusnya " +
                                    std::to_string(COLUMN_COUNT));
            continue;
        }

        Candidate c;
        c.id = readTextField(fields[0]);
        c.nama_lokasi = readTextField(fields[1]);
        c.tahap_pertumbuhan = readTextField(fields[4]);

        bool rowOk = true;

        if (!readDoubleField(fields[2], c.kebutuhan_pupuk_kg)) {
            report.errors.push_back(linePrefix(lineNumber) +
                                    "kebutuhan_pupuk_kg bukan angka: '" + fields[2] + "'");
            rowOk = false;
        }
        if (!readDoubleField(fields[3], c.luas_lahan_ha)) {
            report.errors.push_back(linePrefix(lineNumber) +
                                    "luas_lahan_ha bukan angka: '" + fields[3] + "'");
            rowOk = false;
        }
        if (!readDoubleField(fields[5], c.stok_pupuk_kg)) {
            report.errors.push_back(linePrefix(lineNumber) +
                                    "stok_pupuk_kg bukan angka: '" + fields[5] + "'");
            rowOk = false;
        }
        if (!readDoubleField(fields[6], c.jarak_km)) {
            report.errors.push_back(linePrefix(lineNumber) +
                                    "jarak_km bukan angka: '" + fields[6] + "'");
            rowOk = false;
        }
        if (!readIntField(fields[7], c.urgensi_level)) {
            report.errors.push_back(linePrefix(lineNumber) +
                                    "urgensi_level bukan bilangan bulat: '" + fields[7] + "'");
            rowOk = false;
        }

        if (!rowOk) {
            ++report.skipped;
            continue; // jangan masukkan record parsial
        }

        evaluateStatus(c);

        if (list.insertBack(c) == nullptr) {
            ++report.skipped;
            ++report.duplicates;
            report.errors.push_back(linePrefix(lineNumber) + "ID duplikat: '" + c.id + "'");
        } else {
            ++report.loaded;
        }
    }

    if (!headerSeen) {
        report.errors.push_back("peringatan: header 'id,...' tidak ditemukan");
    }

    return report;
}

} // namespace k15
