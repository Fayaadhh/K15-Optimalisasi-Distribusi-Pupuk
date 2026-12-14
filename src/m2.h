// K15 - Modul skor M2 (Distribusi) untuk Optimalisasi Distribusi Pupuk.
// Indikator: rasio stok/kebutuhan (COST, 50%), jarak distribusi (COST, 30%),
// urgensi kebutuhan (URGENCY ordinal 0-4, 20%). Total bobot 100%.
// Presisi internal penuh; pembulatan 2 desimal hanya untuk tampilan.
#ifndef K15_M2_H
#define K15_M2_H

#include <iosfwd>
#include <vector>

#include "candidate.h"
#include "linked_list.h"
#include "m1.h"

namespace k15 {

// Turunan indikator: rasio_stok = stok_pupuk_kg / kebutuhan_pupuk_kg.
// false bila kebutuhan <= 0 (pembagian nol / data tidak sah).
bool rasioStok(double stok_kg, double kebutuhan_kg, double& out);

// Indikator M2 "Rasio stok terhadap kebutuhan": COST (rasio rendah -> skor tinggi).
double scoreRasio(double rasio, double min_rasio, double max_rasio);

// Indikator M2 "Jarak distribusi": COST (jarak pendek -> skor tinggi).
double scoreJarak(double jarak_km, double min_jarak, double max_jarak);

// Agregasi M2 = 0.50*rasio + 0.30*jarak + 0.20*urgensi.
double aggregateM2(double skor_rasio, double skor_jarak, double skor_urgensi);

struct M2Summary {
    int total = 0;
    int valid = 0;
    int excluded = 0;
    double min_rasio = 0.0;
    double max_rasio = 0.0;
    double min_jarak = 0.0;
    double max_jarak = 0.0;
    bool rasio_flat = false; // max==min -> seluruh skor 50
    bool jarak_flat = false;
};

// Hitung M2 untuk seluruh record. Status dievaluasi ulang; hanya VALID yang
// diberi skor. Record DATA_INCOMPLETE/INVALID (termasuk pembagian nol)
// dikecualikan dan tidak masuk ranking.
M2Summary computeM2(std::vector<Candidate>& records);

// Salin seluruh node list lalu hitung M2.
M2Summary computeM2FromList(const LinkedList& list, std::vector<Candidate>& out);

void printM2Summary(std::ostream& os, const M2Summary& summary);
void printM2Table(std::ostream& os, const std::vector<Candidate>& records);

} // namespace k15

#endif // K15_M2_H
