#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;

/**
 * SMART TOKEN MONITOR
 * Aplikasi untuk mencatat alat elektronik kamar, memperkirakan sisa masa pakai
 * token listrik, dan mencari alat yang paling boros daya.
 */

// Pengaturan dasar aplikasi: nama, tarif listrik per kWh, dan batas maksimal alat
const string NAMA_APLIKASI = "SMART TOKEN MONITOR";
const double TARIF_PER_KWH = 1444.70;
const int MAKS_ALAT = 20;
char golonganTarif = 'R';
bool programAktif = true;

// Template data dasar semua alat elektronik beserta rumus hitung kWh harian
class AlatElektronik {
protected:
    string nama;
    double dayaWatt;
    double jamPakai;

public:
    AlatElektronik(string nama, double dayaWatt, double jamPakai) {
        this->nama = nama;
        this->dayaWatt = dayaWatt;
        this->jamPakai = jamPakai;
    }

    virtual ~AlatElektronik() {}

    string getNama() { return nama; }
    double getDayaWatt() { return dayaWatt; }
    double getJamPakai() { return jamPakai; }

    // Rumus standar konsumsi listrik per hari (kWh)
    virtual double hitungKwhHarian() {
        return (dayaWatt * jamPakai) / 1000.0;
    }

    virtual string getKategori() {
        return "Umum";
    }

    virtual string getKeterangan() {
        return "-";
    }
};

// Khusus alat yang nyala 24 jam (kulkas, router) dengan hitungan sesuai beban aktifnya
class AlatKontinu : public AlatElektronik {
private:
    int persentaseBeban;

public:
    AlatKontinu(string nama, double dayaWatt, int persentaseBeban)
        : AlatElektronik(nama, dayaWatt, 24.0) {
        this->persentaseBeban = persentaseBeban;
    }

    double hitungKwhHarian() override {
        return (dayaWatt * 24.0 * (persentaseBeban / 100.0)) / 1000.0;
    }

    string getKategori() override {
        return "Kontinu";
    }

    string getKeterangan() override {
        stringstream ss;
        ss << "24 jam (beban " << persentaseBeban << "%)";
        return ss.str();
    }
};

// Khusus alat yang dipakai di jam tertentu saja (kipas, rice cooker, laptop)
class AlatHarian : public AlatElektronik {
private:
    string waktuPakai;

public:
    AlatHarian(string nama, double dayaWatt, double jamPakai, string waktuPakai)
        : AlatElektronik(nama, dayaWatt, jamPakai) {
        this->waktuPakai = waktuPakai;
    }

    string getKategori() override {
        return "Harian";
    }

    string getKeterangan() override {
        return waktuPakai;
    }
};

// Penyimpanan daftar alat elektronik yang sedang tercatat di aplikasi
AlatElektronik* daftarAlat[MAKS_ALAT];
int jumlahAlat = 0;

// Minta input angka bulat dari user sampai formatnya benar
int bacaInt(string pesan) {
    int nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai) {
            cin.ignore(10000, '\n');
            return nilai;
        }
        cout << "Input harus berupa angka bulat, coba lagi.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Minta input angka desimal dari user sampai formatnya benar
double bacaDouble(string pesan) {
    double nilai;
    while (true) {
        cout << pesan;
        if (cin >> nilai) {
            cin.ignore(10000, '\n');
            return nilai;
        }
        cout << "Input harus berupa angka, coba lagi.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Minta input teks (bisa mengandung spasi)
string bacaString(string pesan) {
    string teks;
    cout << pesan;
    getline(cin, teks);
    return teks;
}

// Simpan satu alat baru ke daftar selama kapasitas belum penuh
void tambahAlat(AlatElektronik* alatBaru) {
    if (jumlahAlat < MAKS_ALAT) {
        daftarAlat[jumlahAlat] = alatBaru;
        jumlahAlat++;
    }
}

// Isi contoh data alat bawaan saat aplikasi pertama kali dibuka
void isiDataAwal() {
    tambahAlat(new AlatKontinu("Kulkas Mini", 90, 60));
    tambahAlat(new AlatKontinu("Router Wi-Fi", 15, 100));
    tambahAlat(new AlatHarian("Kipas Angin", 45, 8.0, "Siang & Malam"));
    tambahAlat(new AlatHarian("Rice Cooker", 350, 2.0, "Pagi & Sore"));
    tambahAlat(new AlatHarian("Laptop & Charger", 65, 6.0, "Malam"));
}

// Tampilkan pilihan menu utama
void tampilkanMenu() {
    cout << "\n==================================================\n";
    cout << "       " << NAMA_APLIKASI << " (Golongan " << golonganTarif << ")\n";
    cout << "==================================================\n";
    cout << "1. Lihat daftar alat elektronik\n";
    cout << "2. Tambah alat elektronik baru\n";
    cout << "3. Cek prediksi & pengingat sisa token (kWh)\n";
    cout << "4. Analisis alat paling boros & estimasi bulanan\n";
    cout << "0. Keluar\n";
    cout << "==================================================\n";
}

// Fitur menu 1: tampilkan tabel semua alat beserta konsumsi kWh hariannya
void lihatDaftarAlat() {
    cout << "--- DAFTAR PERANGKAT ELEKTRONIK ---\n";
    if (jumlahAlat == 0) {
        cout << "Belum ada perangkat yang terdaftar.\n";
        return;
    }

    cout << left << setw(4) << "No"
         << setw(18) << "Nama Alat"
         << setw(10) << "Jenis"
         << right << setw(8) << "Watt"
         << setw(9) << "Jam/Hr"
         << setw(11) << "kWh/Hr"
         << "  " << left << "Keterangan\n";
    cout << "----------------------------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    for (int i = 0; i < jumlahAlat; i++) {
        AlatElektronik* a = daftarAlat[i];
        cout << left << setw(4) << (i + 1)
             << setw(18) << a->getNama()
             << setw(10) << a->getKategori()
             << right << setw(8) << setprecision(0) << a->getDayaWatt()
             << setw(9) << setprecision(1) << a->getJamPakai()
             << setw(11) << setprecision(2) << a->hitungKwhHarian()
             << "  " << left << a->getKeterangan() << "\n";
    }
}

// Fitur menu 2: tambah data alat baru dari input user (kontinu atau harian)
void tambahAlatBaru() {
    cout << "--- TAMBAH PERANGKAT BARU ---\n";
    if (jumlahAlat >= MAKS_ALAT) {
        cout << "Kapasitas daftar alat sudah penuh!\n";
        return;
    }

    string nama = bacaString("Nama perangkat       : ");
    double watt = bacaDouble("Daya listrik (Watt)  : ");

    if (nama.empty() || watt <= 0) {
        cout << "Nama tidak boleh kosong dan daya harus lebih dari 0 Watt!\n";
        return;
    }

    int jenis = bacaInt("Jenis (1=Kontinu 24 Jam, 2=Pemakaian Harian): ");
    if (jenis == 1) {
        int beban = bacaInt("Persentase beban aktif (1-100%, contoh 60 untuk kulkas): ");
        if (beban <= 0 || beban > 100) {
            cout << "Persentase beban harus antara 1 sampai 100!\n";
            return;
        }
        tambahAlat(new AlatKontinu(nama, watt, beban));
    } else if (jenis == 2) {
        double jam = bacaDouble("Lama pemakaian per hari (jam): ");
        if (jam <= 0 || jam > 24) {
            cout << "Lama pemakaian harus antara 0.1 sampai 24 jam!\n";
            return;
        }
        string waktu = bacaString("Keterangan waktu pakai (misal Pagi/Malam): ");
        tambahAlat(new AlatHarian(nama, watt, jam, waktu));
    } else {
        cout << "Pilihan jenis tidak valid, penambahan dibatalkan.\n";
        return;
    }

    cout << "Perangkat berhasil ditambahkan ke daftar!\n";
}

// Hitung total konsumsi kWh per hari dari seluruh alat yang ada di daftar
double hitungTotalKwhHarian() {
    double total = 0.0;
    for (int i = 0; i < jumlahAlat; i++) {
        total += daftarAlat[i]->hitungKwhHarian();
    }
    return total;
}

// Fitur menu 3: prediksi sisa hari token listrik dan tampilkan status peringatan
void cekPrediksiToken() {
    cout << "--- PREDIKSI & PENGINGAT TOKEN LISTRIK ---\n";
    if (jumlahAlat == 0) {
        cout << "Tambahkan minimal 1 perangkat terlebih dahulu.\n";
        return;
    }

    double sisaKwh = bacaDouble("Masukkan sisa kWh di layar meteran saat ini: ");
    while (sisaKwh < 0) {
        cout << "Sisa kWh tidak boleh negatif!\n";
        sisaKwh = bacaDouble("Masukkan sisa kWh di layar meteran saat ini: ");
    }

    double kwhHarian = hitungTotalKwhHarian();
    double biayaHarian = kwhHarian * TARIF_PER_KWH;
    double estimasiHari = sisaKwh / kwhHarian;

    cout << fixed << setprecision(2);
    cout << "\n--------------------------------------------------\n";
    cout << "Total konsumsi daya kamar : " << kwhHarian << " kWh / hari\n";
    cout << "Estimasi biaya harian     : Rp " << biayaHarian << " / hari\n";
    cout << "Sisa saldo meteran        : " << sisaKwh << " kWh\n";
    cout << "Perkiraan token bertahan  : " << setprecision(1) << estimasiHari << " hari lagi\n";
    cout << "--------------------------------------------------\n";

    if (estimasiHari < 2.0) {
        cout << "[STATUS: KRITIS!] Token akan habis dalam kurang dari 2 hari.\n";
        cout << "Saran: Segera isi ulang token hari ini sebelum alarm berbunyi!\n";
    } else if (estimasiHari < 5.0) {
        cout << "[STATUS: WASPADA] Token tersisa untuk beberapa hari ke depan.\n";
        cout << "Saran: Siapkan anggaran pembelian token dalam 1-2 hari ini.\n";
    } else {
        cout << "[STATUS: AMAN] Saldo kWh masih mencukupi untuk pemakaian normal.\n";
    }
}

// Fitur menu 4: hitung estimasi tagihan 30 hari dan cari alat paling boros
void analisisBoros() {
    cout << "--- ANALISIS KONSUMSI & ESTIMASI BULANAN ---\n";
    if (jumlahAlat == 0) {
        cout << "Belum ada perangkat untuk dianalisis.\n";
        return;
    }

    AlatElektronik* palingBoros = daftarAlat[0];
    for (int i = 1; i < jumlahAlat; i++) {
        if (daftarAlat[i]->hitungKwhHarian() > palingBoros->hitungKwhHarian()) {
            palingBoros = daftarAlat[i];
        }
    }

    double kwhHarian = hitungTotalKwhHarian();
    double kwhBulanan = kwhHarian * 30.0;
    double biayaBulanan = kwhBulanan * TARIF_PER_KWH;
    string kategoriPemakaian = (kwhBulanan > 150.0) ? "Tinggi (Boros)" : "Normal (Hemat)";

    cout << fixed << setprecision(2);
    cout << "Jumlah perangkat aktif    : " << jumlahAlat << " unit\n";
    cout << "Total pemakaian 30 hari   : " << kwhBulanan << " kWh (" << kategoriPemakaian << ")\n";
    cout << "Estimasi tagihan 30 hari  : Rp " << biayaBulanan << "\n";
    cout << "Perangkat paling boros    : " << palingBoros->getNama()
         << " (" << palingBoros->hitungKwhHarian() << " kWh/hari)\n";
}

// Alur utama aplikasi: isi data awal, jalankan menu, lalu bersihkan data saat keluar
int main() {
    isiDataAwal();
    int pilihan;

    do {
        tampilkanMenu();
        pilihan = bacaInt("Pilih menu: ");
        cout << "\n";

        switch (pilihan) {
            case 1: lihatDaftarAlat(); break;
            case 2: tambahAlatBaru(); break;
            case 3: cekPrediksiToken(); break;
            case 4: analisisBoros(); break;
            case 0:
                programAktif = false;
                cout << "Terima kasih telah menggunakan " << NAMA_APLIKASI << "!\n";
                break;
            default:
                cout << "Menu tidak valid!\n";
        }

        if (pilihan != 0) {
            cout << "\nTekan ENTER untuk lanjut...";
            cin.get();
        }
    } while (pilihan != 0 && programAktif);

    // Bersihkan data alat dari memori sebelum aplikasi ditutup
    for (int i = 0; i < jumlahAlat; i++) {
        delete daftarAlat[i];
    }

    return 0;
}
