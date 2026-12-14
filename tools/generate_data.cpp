// K15 - Generator 30 data sintetis (Optimalisasi Distribusi Pupuk)
// C++17, standard library. Seed default 42 -> dataset reproducible.
// Seluruh nama lokasi dan nilai bersifat fiktif untuk simulasi UAS.

#include <random>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
#include <iostream>
#include <sstream>
#include <filesystem>
#include <cmath>
#include <limits>

struct Record {
    std::string id;
    std::string nama_lokasi;
    double kebutuhan_pupuk_kg;
    double luas_lahan_ha;
    std::string tahap_pertumbuhan;
    double stok_pupuk_kg;
    double jarak_km;
    int urgensi_level;
    std::string status;
    std::string data_origin;
    int seed;
};

static double clampd(double lo, double hi, double v) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static double round2(double v) {
    return std::round(v * 100.0) / 100.0;
}

static std::string padId(int i) {
    std::ostringstream oss;
    oss << "K15-" << std::setw(3) << std::setfill('0') << i;
    return oss.str();
}

static std::string padNumber(int i) {
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << i;
    return oss.str();
}

static double stageFactor(const std::string& tahap) {
    if (tahap == "awal") return 170.0;
    if (tahap == "vegetatif") return 300.0;
    if (tahap == "generatif") return 240.0;
    return 45.0; // pascapanen
}

int main() {
    const int N = 30;
    const int SEED = 42;

    std::mt19937 rng(SEED);

    // --- Tahap pertumbuhan: komposisi tetap agar semua kategori terwakili ---
    std::vector<std::string> stages;
    stages.reserve(N);
    for (int i = 0; i < 7; ++i) stages.push_back("awal");
    for (int i = 0; i < 10; ++i) stages.push_back("vegetatif");
    for (int i = 0; i < 8; ++i) stages.push_back("generatif");
    for (int i = 0; i < 5; ++i) stages.push_back("pascapanen");

    // Fisher-Yates manual (tanpa std::shuffle) agar urutan tahap bervariasi.
    for (int i = N - 1; i > 0; --i) {
        std::uniform_int_distribution<int> dist(0, i);
        int j = dist(rng);
        std::swap(stages[i], stages[j]);
    }

    const std::vector<std::string> prefixes = {
        "Lembah", "Bukit", "Sawah", "Ladang", "Rawa",
        "Dataran", "Pesisir", "Umbul", "Teras", "Embung"
    };

    // Skenario luas lahan: kecil / sedang / besar.
    std::discrete_distribution<int> skenarioDist({0.40, 0.40, 0.20});
    std::uniform_real_distribution<double> kecilDist(0.5, 3.0);
    std::uniform_real_distribution<double> sedangDist(3.0, 10.0);
    std::uniform_real_distribution<double> besarDist(10.0, 30.0);

    std::normal_distribution<double> kebutuhanNoise(0.0, 0.08);
    std::normal_distribution<double> ratioDist(0.75, 0.35);
    std::normal_distribution<double> jarakNoise(0.0, 8.0);
    std::normal_distribution<double> urgensiNoise(0.0, 0.7);
    std::uniform_real_distribution<double> mulSmall(0.90, 1.10);
    std::uniform_real_distribution<double> mulMedium(0.95, 1.15);
    std::uniform_real_distribution<double> mulLarge(1.00, 1.25);

    std::vector<Record> records;
    records.reserve(N);

    for (int i = 1; i <= N; ++i) {
        Record r;
        r.id = padId(i);
        r.nama_lokasi = "Desa Fiktif " + prefixes[(i - 1) % static_cast<int>(prefixes.size())]
                        + " " + padNumber(i);
        r.tahap_pertumbuhan = stages[i - 1];

        int skenario = skenarioDist(rng);
        double luas = 0.0;
        double mult = 1.0;
        if (skenario == 0) {
            luas = kecilDist(rng);
            mult = mulSmall(rng);
        } else if (skenario == 1) {
            luas = sedangDist(rng);
            mult = mulMedium(rng);
        } else {
            luas = besarDist(rng);
            mult = mulLarge(rng);
        }
        luas = round2(clampd(0.5, 30.0, luas));

        // Kebutuhan = luas * faktor tahap * pengali skenario * noise fiktif.
        double kebutuhan = luas * stageFactor(r.tahap_pertumbuhan) * mult
                           * (1.0 + kebutuhanNoise(rng));
        kebutuhan = round2(clampd(50.0, 12000.0, kebutuhan));

        // Rasio stok/kebutuhan: sebagian besar < 1 (defisit), ada ekstrem.
        double rasio = clampd(0.0, 1.4, ratioDist(rng));
        double stok = round2(kebutuhan * rasio);

        // Jarak: cenderung bertambah untuk lahan lebih luas, plus noise.
        double jarak = 8.0 + 0.6 * luas + jarakNoise(rng);
        jarak = round2(clampd(0.0, 80.0, jarak));

        // Urgensi: dipengaruhi besarnya defisit, dengan noise dan penalti pascapanen.
        double defisitRasio = clampd(0.0, 1.0, (kebutuhan - stok) / kebutuhan);
        double penalti = (r.tahap_pertumbuhan == "pascapanen") ? 0.8 : 0.0;
        double urgensiMentah = defisitRasio * 4.0 - penalti + urgensiNoise(rng);
        long urgensi = std::lround(clampd(0.0, 4.0, urgensiMentah));

        r.luas_lahan_ha = luas;
        r.kebutuhan_pupuk_kg = kebutuhan;
        r.stok_pupuk_kg = stok;
        r.jarak_km = jarak;
        r.urgensi_level = static_cast<int>(urgensi);
        r.status = "VALID";
        r.data_origin = "SYNTHETIC";
        r.seed = SEED;

        records.push_back(r);
    }

    // --- Edge case eksplisit (tetap VALID) ---
    // Defisit maksimum: stok 0 dan urgensi tertinggi.
    records[27].stok_pupuk_kg = 0.0;
    records[27].urgensi_level = 4;
    // Surplus: stok di atas kebutuhan dan urgensi terendah.
    records[28].stok_pupuk_kg = round2(records[28].kebutuhan_pupuk_kg * 1.30);
    records[28].urgensi_level = 0;
    // Jarak minimum (batas bawah): 0 km.
    records[29].jarak_km = 0.0;

    // --- Validasi internal dataset ---
    bool ok = true;
    if (static_cast<int>(records.size()) != N) {
        std::cerr << "ERROR: jumlah record bukan 30\n";
        ok = false;
    }
    for (int i = 0; i < N && ok; ++i) {
        const Record& a = records[i];
        if (a.kebutuhan_pupuk_kg <= 0.0 || a.luas_lahan_ha <= 0.0 ||
            a.stok_pupuk_kg < 0.0 || a.jarak_km < 0.0 ||
            a.urgensi_level < 0 || a.urgensi_level > 4) {
            std::cerr << "ERROR: nilai di luar rentang pada " << a.id << "\n";
            ok = false;
            break;
        }
        for (int j = i + 1; j < N; ++j) {
            if (records[j].id == a.id) {
                std::cerr << "ERROR: ID duplikat " << a.id << "\n";
                ok = false;
                break;
            }
        }
    }
    if (!ok) return 1;

    // --- Tulis CSV ---
    std::filesystem::create_directories("data");
    const std::string path = "data/dataset_synthetic.csv";
    std::ofstream out(path);
    if (!out) {
        std::cerr << "ERROR: gagal membuka " << path << " untuk ditulis\n";
        return 1;
    }

    out << "id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,"
           "stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed\n";
    out << std::fixed << std::setprecision(2);
    for (const Record& r : records) {
        out << r.id << ','
            << r.nama_lokasi << ','
            << r.kebutuhan_pupuk_kg << ','
            << r.luas_lahan_ha << ','
            << r.tahap_pertumbuhan << ','
            << r.stok_pupuk_kg << ','
            << r.jarak_km << ','
            << r.urgensi_level << ','
            << r.status << ','
            << r.data_origin << ','
            << r.seed << '\n';
    }
    out.close();

    // --- Ringkasan (tanpa mencetak seluruh data) ---
    int stageCount[4] = {0, 0, 0, 0};
    int urgensiCount[5] = {0, 0, 0, 0, 0};
    double minKebutuhan = std::numeric_limits<double>::max();
    double maxKebutuhan = std::numeric_limits<double>::lowest();
    double minLuas = std::numeric_limits<double>::max();
    double maxLuas = std::numeric_limits<double>::lowest();
    double minStok = std::numeric_limits<double>::max();
    double maxStok = std::numeric_limits<double>::lowest();
    double minJarak = std::numeric_limits<double>::max();
    double maxJarak = std::numeric_limits<double>::lowest();
    double minRasio = std::numeric_limits<double>::max();
    double maxRasio = std::numeric_limits<double>::lowest();
    double minDefisit = std::numeric_limits<double>::max();
    double maxDefisit = std::numeric_limits<double>::lowest();

    for (const Record& r : records) {
        if (r.tahap_pertumbuhan == "awal") ++stageCount[0];
        else if (r.tahap_pertumbuhan == "vegetatif") ++stageCount[1];
        else if (r.tahap_pertumbuhan == "generatif") ++stageCount[2];
        else ++stageCount[3];
        ++urgensiCount[r.urgensi_level];

        minKebutuhan = std::min(minKebutuhan, r.kebutuhan_pupuk_kg);
        maxKebutuhan = std::max(maxKebutuhan, r.kebutuhan_pupuk_kg);
        minLuas = std::min(minLuas, r.luas_lahan_ha);
        maxLuas = std::max(maxLuas, r.luas_lahan_ha);
        minStok = std::min(minStok, r.stok_pupuk_kg);
        maxStok = std::max(maxStok, r.stok_pupuk_kg);
        minJarak = std::min(minJarak, r.jarak_km);
        maxJarak = std::max(maxJarak, r.jarak_km);
        double rasio = r.stok_pupuk_kg / r.kebutuhan_pupuk_kg;
        minRasio = std::min(minRasio, rasio);
        maxRasio = std::max(maxRasio, rasio);
        double defisit = std::max(0.0, r.kebutuhan_pupuk_kg - r.stok_pupuk_kg);
        minDefisit = std::min(minDefisit, defisit);
        maxDefisit = std::max(maxDefisit, defisit);
    }

    std::cout << "records=" << records.size() << " seed=" << SEED
              << " output=" << path << "\n";
    std::cout << "tahap: awal=" << stageCount[0]
              << " vegetatif=" << stageCount[1]
              << " generatif=" << stageCount[2]
              << " pascapanen=" << stageCount[3] << "\n";
    std::cout << "urgensi: 0=" << urgensiCount[0]
              << " 1=" << urgensiCount[1]
              << " 2=" << urgensiCount[2]
              << " 3=" << urgensiCount[3]
              << " 4=" << urgensiCount[4] << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "kebutuhan_kg min=" << minKebutuhan << " max=" << maxKebutuhan << "\n";
    std::cout << "luas_ha min=" << minLuas << " max=" << maxLuas << "\n";
    std::cout << "stok_kg min=" << minStok << " max=" << maxStok << "\n";
    std::cout << "jarak_km min=" << minJarak << " max=" << maxJarak << "\n";
    std::cout << "rasio_stok min=" << minRasio << " max=" << maxRasio << "\n";
    std::cout << "defisit_kg min=" << minDefisit << " max=" << maxDefisit << "\n";

    return 0;
}
