// K15 - Implementasi simpan/muat CSV manual (tanpa library CSV eksternal).
// Format konsisten dengan dataset: 11 kolom, header 'id,...'.

#include "file_store.h"

#include <cmath>
#include <cstdio>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <utility>

#include "candidate.h"

namespace k15 {
namespace {

const char* const HEADER =
    "id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,"
    "stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed";
constexpr std::size_t MIN_COLUMNS = 8;

std::string trim(const std::string& s) {
    std::size_t begin = 0;
    while (begin < s.size() &&
           (s[begin] == ' ' || s[begin] == '\t' || s[begin] == '\r')) {
        ++begin;
    }
    std::size_t end = s.size();
    while (end > begin &&
           (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r')) {
        --end;
    }
    return s.substr(begin, end - begin);
}

bool isBlank(const std::string& s) {
    for (char ch : s) {
        if (ch != ' ' && ch != '\t') return false;
    }
    return true;
}

// Parser CSV manual: dukung field ber-kutip ganda ("..." dan "" = kutip).
bool splitCsvLine(const std::string& line, std::vector<std::string>& fields,
                  std::string& error) {
    fields.clear();
    std::string field;
    bool inQuotes = false;
    bool afterClosingQuote = false;
    bool currentQuoted = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];

        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field.push_back('"');
                    ++i;
                } else {
                    inQuotes = false;
                    afterClosingQuote = true;
                }
            } else {
                field.push_back(ch);
            }
            continue;
        }

        if (afterClosingQuote) {
            if (ch == ',') {
                fields.push_back(field);
                field.clear();
                currentQuoted = false;
                afterClosingQuote = false;
            } else if (ch != ' ' && ch != '\t') {
                error = "karakter setelah kutip penutup";
                return false;
            }
            continue;
        }

        if (ch == '"' && isBlank(field)) {
            field.clear();
            inQuotes = true;
            currentQuoted = true;
        } else if (ch == ',') {
            fields.push_back(currentQuoted ? field : trim(field));
            field.clear();
            currentQuoted = false;
        } else {
            field.push_back(ch);
        }
    }

    if (inQuotes) {
        error = "kutip ganda tidak tertutup";
        return false;
    }
    fields.push_back(currentQuoted ? field : trim(field));
    return true;
}

std::string csvEscape(const std::string& value) {
    const bool needsQuote = value.find(',') != std::string::npos ||
                            value.find('"') != std::string::npos ||
                            value.find('\n') != std::string::npos ||
                            value.find('\r') != std::string::npos;
    if (!needsQuote) return value;

    std::string escaped = "\"";
    for (char ch : value) {
        if (ch == '"') escaped += "\"\"";
        else escaped.push_back(ch);
    }
    escaped += "\"";
    return escaped;
}

std::string numberToString(double value) {
    if (std::isnan(value)) return "";
    std::ostringstream oss;
    oss << std::setprecision(17) << value; // cukup untuk round-trip double
    return oss.str();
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

bool parseDoubleField(const std::string& raw, double& out) {
    const std::string token = trim(raw);
    if (isMissingToken(token)) {
        out = std::numeric_limits<double>::quiet_NaN();
        return true;
    }
    return parseDoubleStrict(token, out);
}

bool parseIntField(const std::string& raw, int& out) {
    const std::string token = trim(raw);
    if (isMissingToken(token)) {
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
        out = static_cast<int>(value);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

std::string linePrefix(int lineNumber) {
    return "baris " + std::to_string(lineNumber) + ": ";
}

} // namespace

FileIoResult saveCandidatesCsv(const std::string& path, const LinkedList& list) {
    FileIoResult result;
    result.path = path;

    const std::string tempPath = path + ".tmp";
    std::ofstream out(tempPath, std::ios::binary | std::ios::trunc);
    if (!out) {
        result.errors.push_back("tidak dapat membuka file untuk ditulis: " + tempPath);
        return result;
    }

    out << HEADER << '\n';
    int saved = 0;
    for (Node* cur = list.head(); cur != nullptr; cur = cur->next) {
        Candidate c = cur->data;
        evaluateStatus(c);

        out << csvEscape(c.id) << ','
            << csvEscape(c.nama_lokasi) << ','
            << numberToString(c.kebutuhan_pupuk_kg) << ','
            << numberToString(c.luas_lahan_ha) << ','
            << csvEscape(c.tahap_pertumbuhan) << ','
            << numberToString(c.stok_pupuk_kg) << ','
            << numberToString(c.jarak_km) << ','
            << (c.urgensi_level == URGENCY_MISSING ? std::string()
                                                   : std::to_string(c.urgensi_level)) << ','
            << csvEscape(c.status) << ','
            << "SYNTHETIC,42\n";
        ++saved;
    }

    out.flush();
    if (!out.good()) {
        out.close();
        std::remove(tempPath.c_str());
        result.errors.push_back("gagal menulis file: " + tempPath);
        return result;
    }
    out.close();
    if (out.fail()) {
        std::remove(tempPath.c_str());
        result.errors.push_back("gagal menutup file: " + tempPath);
        return result;
    }

    if (std::rename(tempPath.c_str(), path.c_str()) != 0) {
        std::remove(tempPath.c_str());
        result.errors.push_back("gagal memindahkan file sementara ke: " + path);
        return result;
    }

    result.ok = true;
    result.records = saved;
    return result;
}

FileIoResult loadCandidatesCsvTransactional(const std::string& path, LinkedList& target) {
    FileIoResult result;
    result.path = path;

    std::ifstream input(path, std::ios::binary);
    if (!input) {
        result.errors.push_back("tidak dapat membuka file: " + path);
        return result;
    }

    LinkedList temp; // struktur sementara; target tidak disentuh sampai valid
    std::string line;
    int lineNumber = 0;
    int dataLines = 0;
    bool headerSeen = false;

    while (std::getline(input, line)) {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (trim(line).empty()) continue;

        std::vector<std::string> fields;
        std::string parseError;
        if (!splitCsvLine(line, fields, parseError)) {
            ++dataLines;
            result.errors.push_back(linePrefix(lineNumber) + "CSV rusak: " + parseError);
            continue;
        }

        if (!headerSeen) {
            if (fields.empty() || fields[0] != "id") {
                result.errors.push_back(linePrefix(lineNumber) +
                                        "header 'id,...' tidak ditemukan");
                return result; // bukan format K15
            }
            headerSeen = true;
            continue;
        }

        ++dataLines;

        if (fields.size() < MIN_COLUMNS) {
            result.errors.push_back(linePrefix(lineNumber) + "jumlah kolom " +
                                    std::to_string(fields.size()) + ", minimal " +
                                    std::to_string(MIN_COLUMNS));
            continue;
        }

        Candidate c;
        c.id = fields[0];
        c.nama_lokasi = fields[1];
        c.tahap_pertumbuhan = fields[4];

        bool rowOk = true;
        if (!parseDoubleField(fields[2], c.kebutuhan_pupuk_kg)) {
            result.errors.push_back(linePrefix(lineNumber) +
                                    "kebutuhan_pupuk_kg bukan angka: '" + fields[2] + "'");
            rowOk = false;
        }
        if (!parseDoubleField(fields[3], c.luas_lahan_ha)) {
            result.errors.push_back(linePrefix(lineNumber) +
                                    "luas_lahan_ha bukan angka: '" + fields[3] + "'");
            rowOk = false;
        }
        if (!parseDoubleField(fields[5], c.stok_pupuk_kg)) {
            result.errors.push_back(linePrefix(lineNumber) +
                                    "stok_pupuk_kg bukan angka: '" + fields[5] + "'");
            rowOk = false;
        }
        if (!parseDoubleField(fields[6], c.jarak_km)) {
            result.errors.push_back(linePrefix(lineNumber) +
                                    "jarak_km bukan angka: '" + fields[6] + "'");
            rowOk = false;
        }
        if (!parseIntField(fields[7], c.urgensi_level)) {
            result.errors.push_back(linePrefix(lineNumber) +
                                    "urgensi_level bukan bilangan bulat: '" + fields[7] + "'");
            rowOk = false;
        }

        if (!rowOk) continue;

        evaluateStatus(c);
        if (c.status != "VALID") {
            result.errors.push_back(linePrefix(lineNumber) + "record " + c.id +
                                    " berstatus " + c.status + ": " + c.alasan_status);
            continue;
        }

        if (temp.insertBack(c) == nullptr) {
            result.errors.push_back(linePrefix(lineNumber) + "ID duplikat: '" + c.id + "'");
        }
    }

    if (input.bad()) {
        result.errors.push_back("gagal membaca file: " + path);
    }
    if (!headerSeen) {
        result.errors.push_back("file kosong atau header 'id,...' tidak ditemukan");
    } else if (dataLines == 0) {
        result.errors.push_back("file tidak berisi record data");
    }

    if (!result.errors.empty()) {
        result.ok = false; // target tetap utuh (transactional)
        return result;
    }

    target = std::move(temp);
    result.ok = true;
    result.records = target.count();
    return result;
}

} // namespace k15
