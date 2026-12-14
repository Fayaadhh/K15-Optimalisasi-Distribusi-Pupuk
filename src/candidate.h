// K15 - Optimalisasi Distribusi Pupuk
// Record utama (Candidate) dan aturan validasi status.
// C++17, standard library. Data bersifat sintetis/fiktif untuk simulasi UAS.

#ifndef K15_CANDIDATE_H
#define K15_CANDIDATE_H

#include <iosfwd>
#include <limits>
#include <string>

namespace k15 {

// Sentinel untuk kebutuhan integer yang kosong/tidak diketahui.
// Dibedakan dari nilai -1 (di luar rentang) agar DATA_INCOMPLETE != INVALID.
constexpr int URGENCY_MISSING = std::numeric_limits<int>::min();

struct Candidate {
    std::string id;
    std::string nama_lokasi;
    double kebutuhan_pupuk_kg = std::numeric_limits<double>::quiet_NaN();
    double luas_lahan_ha = std::numeric_limits<double>::quiet_NaN();
    std::string tahap_pertumbuhan;
    double stok_pupuk_kg = std::numeric_limits<double>::quiet_NaN();
    double jarak_km = std::numeric_limits<double>::quiet_NaN();
    int urgensi_level = URGENCY_MISSING;
    std::string status;
    std::string alasan_status;

    // Nilai turunan/hasil (dipakai pada tahap skor berikutnya).
    double defisit_kg = 0.0;
    double rasio_stok = 0.0;
    double skor_kebutuhan = 0.0;
    double skor_luas = 0.0;
    double skor_tahap = 0.0;
    double skor_rasio = 0.0;
    double skor_jarak = 0.0;
    double skor_urgensi = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
    double skor_akhir = 0.0;
};

std::string toLowerAscii(std::string s);

// Kosong atau penanda "tidak diketahui" dianggap data tidak tersedia.
bool isMissingToken(const std::string& s);

bool isValidStage(const std::string& s);

// Menentukan status VALID / DATA_INCOMPLETE / INVALID berdasarkan field.
// DATA_INCOMPLETE dievaluasi lebih dulu, lalu INVALID, selain itu VALID.
void evaluateStatus(Candidate& c);

void printCandidateTableHeader(std::ostream& os);
void printCandidateRow(std::ostream& os, const Candidate& c);

} // namespace k15

#endif // K15_CANDIDATE_H
