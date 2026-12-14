// K15 - Modul skor M1 (Kebutuhan) untuk Optimalisasi Distribusi Pupuk.
// Indikator: kebutuhan (defisit, URGENCY), luas lahan (BENEFIT),
// tahap pertumbuhan (CATEGORY). Bobot 50/30/20, total 100%.
// Presisi internal penuh; pembulatan 2 desimal hanya untuk tampilan.
#ifndef K15_M1_H
#define K15_M1_H

#include <iosfwd>
#include <string>
#include <vector>

#include "candidate.h"
#include "linked_list.h"

namespace k15 {

// Konversi BENEFIT: 100*(x-min)/(max-min). Jika max==min -> 50.
double normalizeBenefit(double value, double min, double max);

// Konversi COST: 100*(max-x)/(max-min). Jika max==min -> 50.
// (Dipakai modul M2; disediakan di sini agar aturan konversi konsisten.)
double normalizeCost(double value, double min, double max);

// Indikator M1 "Kebutuhan pupuk": defisit berarah URGENCY, dinormalisasi
// sebagai BENEFIT antar record VALID.
double scoreKebutuhan(double defisit_kg, double min_defisit, double max_defisit);

// Indikator M1 "Luas lahan": BENEFIT.
double scoreLuas(double luas_ha, double min_luas, double max_luas);

// Rubrik kategori tahap pertumbuhan. false bila kategori tidak dikenal.
bool stageCategoryScore(const std::string& stage, double& out);

// Ordinal urgensi level 0-4 -> 0,25,50,75,100. false bila di luar 0-4.
bool urgencyOrdinalScore(int level, double& out);

// Agregasi M1 = 0.50*kebutuhan + 0.30*luas + 0.20*tahap.
double aggregateM1(double skor_kebutuhan, double skor_luas, double skor_tahap);

struct M1Summary {
    int total = 0;
    int valid = 0;
    int excluded = 0;
    double min_defisit = 0.0;
    double max_defisit = 0.0;
    double min_luas = 0.0;
    double max_luas = 0.0;
    bool defisit_flat = false; // max==min -> seluruh skor 50
    bool luas_flat = false;
};

// Hitung M1 untuk seluruh record. Status dievaluasi ulang; hanya VALID yang
// diberi skor. Record DATA_INCOMPLETE/INVALID dikecualikan (skor 0, bukan masuk).
M1Summary computeM1(std::vector<Candidate>& records);

// Salin seluruh node list lalu hitung M1.
M1Summary computeM1FromList(const LinkedList& list, std::vector<Candidate>& out);

void printM1Summary(std::ostream& os, const M1Summary& summary);
void printM1Table(std::ostream& os, const std::vector<Candidate>& records);

} // namespace k15

#endif // K15_M1_H
