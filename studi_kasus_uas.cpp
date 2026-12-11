
#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

const int KAPASITAS = 50;

// ==========================================
// FUNGSI INPUT
// ==========================================

string inputTeks(string pesan) {
    string teks;

    do {
        cout << pesan;
        getline(cin, teks);

        if (teks.empty()) {
            cout << "Input tidak boleh kosong!\n";
        }
    } while (teks.empty());

    return teks;
}

double inputAngka(string pesan, double minimum, double maksimum) {
    double angka;

    while (true) {
        cout << pesan;
        cin >> angka;

        if (cin.fail()) {
            cout << "Input harus berupa angka!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else if (angka < minimum || angka > maksimum) {
            cout << "Nilai harus antara " << minimum
                 << " sampai " << maksimum << "!\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return angka;
        }
    }
}

// ==========================================
// KELAS INDUK: PESERTA KULIAH
// ==========================================

class PesertaKuliah {
protected:
    string nim;
    string nama;

    double tugas;
    double kuis;
    double uts;
    double uas;
    double kehadiran;

    double nilaiAkhir;
    string nilaiHuruf;
    bool lulus;

public:
    PesertaKuliah() {
        nim = "";
        nama = "";

        tugas = 0;
        kuis = 0;
        uts = 0;
        uas = 0;
        kehadiran = 0;

        nilaiAkhir = 0;
        nilaiHuruf = "-";
        lulus = false;
    }

    void setData(
        string n,
        string nm,
        double t,
        double k,
        double u,
        double ua,
        double h
    ) {
        nim = n;
        nama = nm;
        tugas = t;
        kuis = k;
        uts = u;
        uas = ua;
        kehadiran = h;
    }

    string getNIM() const {
        return nim;
    }

    string getNama() const {
        return nama;
    }

    double getNilaiAkhir() const {
        return nilaiAkhir;
    }

    string getNilaiHuruf() const {
        return nilaiHuruf;
    }

    double getUAS() const {
        return uas;
    }

    double getKehadiran() const {
        return kehadiran;
    }

    virtual double getBatasKehadiran() const {
        return 75;
    }

    virtual string getJenisMahasiswa() const {
        return "Reguler";
    }

    void ubahNilai(int pilihan, double nilai) {
        switch (pilihan) {
            case 1:
                tugas = nilai;
                break;
            case 2:
                kuis = nilai;
                break;
            case 3:
                uts = nilai;
                break;
            case 4:
                uas = nilai;
                break;
            case 5:
                kehadiran = nilai;
                break;
        }
    }

    void hitungNilaiAkhir() {
        nilaiAkhir =
            (tugas * 0.20) +
            (kuis * 0.15) +
            (uts * 0.30) +
            (uas * 0.35);

        if (nilaiAkhir >= 85) {
            nilaiHuruf = "A";
        } else if (nilaiAkhir >= 80) {
            nilaiHuruf = "B+";
        } else if (nilaiAkhir >= 75) {
            nilaiHuruf = "B";
        } else if (nilaiAkhir >= 70) {
            nilaiHuruf = "C+";
        } else if (nilaiAkhir >= 60) {
            nilaiHuruf = "C";
        } else if (nilaiAkhir >= 50) {
            nilaiHuruf = "D";
        } else {
            nilaiHuruf = "E";
        }

        hitungKelulusan();
    }

    virtual void hitungKelulusan() {
        lulus = (
            nilaiAkhir >= 60 &&
            uas >= 50 &&
            kehadiran >= getBatasKehadiran()
        );
    }

    string getStatusKelulusan() const {
        return lulus ? "Lulus" : "Tidak Lulus";
    }

    void tampilkanData() const {
        cout << left
             << setw(13) << nim
             << setw(20) << nama
             << setw(12) << getJenisMahasiswa()
             << setw(10) << fixed << setprecision(2) << nilaiAkhir
             << setw(10) << nilaiHuruf
             << setw(15) << getStatusKelulusan()
             << endl;
    }
};

// ==========================================
// KELAS TURUNAN: MAHASISWA REGULER
// ==========================================

class MahasiswaReguler : public PesertaKuliah {
public:
    double getBatasKehadiran() const override {
        return 75;
    }

    string getJenisMahasiswa() const override {
        return "Reguler";
    }
};

// ==========================================
// KELAS TURUNAN: MAHASISWA DISPENSASI
// ==========================================

class MahasiswaDispensasi : public PesertaKuliah {
private:
    double batasKehadiran;

public:
    MahasiswaDispensasi() {
        batasKehadiran = 0;
    }

    void setBatasKehadiran(double batas) {
        batasKehadiran = batas;
    }

    double getBatasKehadiran() const override {
        return batasKehadiran;
    }

    string getJenisMahasiswa() const override {
        return "Dispensasi";
    }
};

// ==========================================
// KELAS PENGELOLA: NILAI MANAGER
// ==========================================

class NilaiManager {
private:
    MahasiswaReguler dataReguler[KAPASITAS];
    MahasiswaDispensasi dataDispensasi[KAPASITAS];

    // Menyimpan urutan dan jenis data mahasiswa
    int jenis[KAPASITAS];
    int posisi[KAPASITAS];

    int jumlahMahasiswa;
    int jumlahReguler;
    int jumlahDispensasi;

public:
    NilaiManager() {
        jumlahMahasiswa = 0;
        jumlahReguler = 0;
        jumlahDispensasi = 0;
    }

    // Memeriksa apakah NIM sudah terdaftar
    bool cekNIM(string cari) const {
        for (int i = 0; i < jumlahMahasiswa; i++) {
            if (jenis[i] == 1) {
                if (dataReguler[posisi[i]].getNIM() == cari) {
                    return true;
                }
            } else {
                if (dataDispensasi[posisi[i]].getNIM() == cari) {
                    return true;
                }
            }
        }

        return false;
    }

    // Mengambil data berdasarkan urutan
    PesertaKuliah* cariObjek(int index) {
        if (jenis[index] == 1) {
            return &dataReguler[posisi[index]];
        }

        return &dataDispensasi[posisi[index]];
    }

    // ======================================
    // 1. MENAMBAHKAN MAHASISWA
    // ======================================

    void tambahMahasiswa() {
        if (jumlahMahasiswa >= KAPASITAS) {
            cout << "\nKapasitas mahasiswa sudah penuh!\n";
            return;
        }

        cout << "\n========== TAMBAH MAHASISWA ==========\n";

        string n = inputTeks("Masukkan NIM       : ");

        if (cekNIM(n)) {
            cout << "NIM sudah terdaftar!\n";
            return;
        }

        string nm = inputTeks("Masukkan Nama      : ");

        cout << "\nJenis Mahasiswa:\n";
        cout << "1. Mahasiswa Reguler\n";
        cout << "2. Mahasiswa Dispensasi\n";

        int pilihan = (int)inputAngka("Pilih jenis (1/2) : ", 1, 2);

        double t = inputAngka("Nilai Tugas (0-100) : ", 0, 100);
        double k = inputAngka("Nilai Kuis (0-100)  : ", 0, 100);
        double u = inputAngka("Nilai UTS (0-100)   : ", 0, 100);
        double ua = inputAngka("Nilai UAS (0-100)   : ", 0, 100);
        double h = inputAngka("Kehadiran (0-100)   : ", 0, 100);

        if (pilihan == 1) {
            dataReguler[jumlahReguler].setData(
                n, nm, t, k, u, ua, h
            );

            jenis[jumlahMahasiswa] = 1;
            posisi[jumlahMahasiswa] = jumlahReguler;

            jumlahReguler++;
        } else {
            double batas = inputAngka(
                "Batas kehadiran dispensasi (0-100) : ",
                0, 100
            );

            dataDispensasi[jumlahDispensasi].setData(
                n, nm, t, k, u, ua, h
            );

            dataDispensasi[jumlahDispensasi].setBatasKehadiran(batas);

            jenis[jumlahMahasiswa] = 2;
            posisi[jumlahMahasiswa] = jumlahDispensasi;

            jumlahDispensasi++;
        }

        jumlahMahasiswa++;

        cout << "\nData mahasiswa berhasil ditambahkan!\n";
        cout << "Gunakan menu 2 untuk menghitung nilainya.\n";
    }

    // ======================================
    // 2. MENGHITUNG NILAI DAN KELULUSAN
    // ======================================

    void prosesNilai() {
        if (jumlahMahasiswa == 0) {
            cout << "\nBelum ada data mahasiswa!\n";
            return;
        }

        for (int i = 0; i < jumlahMahasiswa; i++) {
            cariObjek(i)->hitungNilaiAkhir();
        }

        cout << "\nSeluruh nilai mahasiswa berhasil dihitung!\n";
    }

    // ======================================
    // 3. MENCARI NIM DAN MENGUBAH NILAI
    // ======================================

    void cariDanUbah() {
        if (jumlahMahasiswa == 0) {
            cout << "\nBelum ada data mahasiswa!\n";
            return;
        }

        string cari = inputTeks("\nMasukkan NIM yang dicari: ");

        int ditemukan = -1;

        for (int i = 0; i < jumlahMahasiswa; i++) {
            if (cariObjek(i)->getNIM() == cari) {
                ditemukan = i;
                break;
            }
        }

        if (ditemukan == -1) {
            cout << "\nMahasiswa dengan NIM " << cari
                 << " tidak ditemukan!\n";
            return;
        }

        PesertaKuliah* mahasiswa = cariObjek(ditemukan);

        cout << "\nData mahasiswa ditemukan!\n";
        cout << "NIM  : " << mahasiswa->getNIM() << endl;
        cout << "Nama : " << mahasiswa->getNama() << endl;

        cout << "\nPilih nilai yang ingin diubah:\n";
        cout << "1. Nilai Tugas\n";
        cout << "2. Nilai Kuis\n";
        cout << "3. Nilai UTS\n";
        cout << "4. Nilai UAS\n";
        cout << "5. Kehadiran\n";

        int pilihan = (int)inputAngka("Pilihan: ", 1, 5);

        double nilaiBaru = inputAngka(
            "Masukkan nilai baru (0-100): ",
            0, 100
        );

        mahasiswa->ubahNilai(pilihan, nilaiBaru);

        cout << "\nNilai berhasil diubah!\n";
        cout << "Silakan gunakan menu 4 untuk menghitung ulang.\n";
    }

    // ======================================
    // 4. MENGHITUNG ULANG NILAI
    // ======================================

    void hitungUlang() {
        if (jumlahMahasiswa == 0) {
            cout << "\nBelum ada data mahasiswa!\n";
            return;
        }

        cout << "\nMenghitung ulang seluruh data...\n";

        for (int i = 0; i < jumlahMahasiswa; i++) {
            cariObjek(i)->hitungNilaiAkhir();
        }

        cout << "Perhitungan ulang berhasil!\n";
    }

    // ======================================
    // 5. MENAMPILKAN SELURUH MAHASISWA
    // ======================================

    void tampilkanSemua() {
        if (jumlahMahasiswa == 0) {
            cout << "\nBelum ada data mahasiswa!\n";
            return;
        }

        cout << "\n================ DAFTAR MAHASISWA ================\n";

        cout << left
             << setw(13) << "NIM"
             << setw(20) << "Nama"
             << setw(12) << "Jenis"
             << setw(10) << "Nilai"
             << setw(10) << "Huruf"
             << setw(15) << "Kelulusan"
             << endl;

        cout << string(80, '-') << endl;

        for (int i = 0; i < jumlahMahasiswa; i++) {
            cariObjek(i)->tampilkanData();
        }

        cout << string(80, '-') << endl;
        cout << "Jumlah mahasiswa: " << jumlahMahasiswa << endl;
    }

    // ======================================
    // 6. RATA-RATA, TERTINGGI, TERENDAH
    // ======================================

    void statistikNilai() {
        if (jumlahMahasiswa == 0) {
            cout << "\nBelum ada data mahasiswa!\n";
            return;
        }

        double total = 0;
        double tertinggi = cariObjek(0)->getNilaiAkhir();
        double terendah = cariObjek(0)->getNilaiAkhir();

        for (int i = 0; i < jumlahMahasiswa; i++) {
            double nilai = cariObjek(i)->getNilaiAkhir();

            total += nilai;

            if (nilai > tertinggi) {
                tertinggi = nilai;
            }

            if (nilai < terendah) {
                terendah = nilai;
            }
        }

        double rataRata = total / jumlahMahasiswa;

        cout << "\n========== STATISTIK NILAI KELAS ==========\n";
        cout << fixed << setprecision(2);

        cout << "Jumlah Mahasiswa : " << jumlahMahasiswa << endl;
        cout << "Rata-rata Nilai  : " << rataRata << endl;
        cout << "Nilai Tertinggi  : " << tertinggi << endl;
        cout << "Nilai Terendah   : " << terendah << endl;
    }

    // ======================================
    // 7. JUMLAH SETIAP KATEGORI NILAI
    // ======================================

    void hitungKategori() {
        if (jumlahMahasiswa == 0) {
            cout << "\nBelum ada data mahasiswa!\n";
            return;
        }

        int jumlahA = 0;
        int jumlahBplus = 0;
        int jumlahB = 0;
        int jumlahCplus = 0;
        int jumlahC = 0;
        int jumlahD = 0;
        int jumlahE = 0;

        for (int i = 0; i < jumlahMahasiswa; i++) {
            string huruf = cariObjek(i)->getNilaiHuruf();

            if (huruf == "A") {
                jumlahA++;
            } else if (huruf == "B+") {
                jumlahBplus++;
            } else if (huruf == "B") {
                jumlahB++;
            } else if (huruf == "C+") {
                jumlahCplus++;
            } else if (huruf == "C") {
                jumlahC++;
            } else if (huruf == "D") {
                jumlahD++;
            } else if (huruf == "E") {
                jumlahE++;
            }
        }

        cout << "\n======= JUMLAH KATEGORI NILAI =======\n";

        cout << "A  : " << jumlahA << " mahasiswa\n";
        cout << "B+ : " << jumlahBplus << " mahasiswa\n";
        cout << "B  : " << jumlahB << " mahasiswa\n";
        cout << "C+ : " << jumlahCplus << " mahasiswa\n";
        cout << "C  : " << jumlahC << " mahasiswa\n";
        cout << "D  : " << jumlahD << " mahasiswa\n";
        cout << "E  : " << jumlahE << " mahasiswa\n";

        cout << "Total: " << jumlahMahasiswa << " mahasiswa\n";
    }
};

// ==========================================
// PROGRAM UTAMA
// ==========================================

int main() {
    NilaiManager manager;
    int pilihan;

    do {
        cout << "\n";
        cout << "============================================\n";
        cout << "     SISTEM PENGOLAHAN NILAI MATA KULIAH\n";
        cout << "============================================\n";

        cout << "1. Menambahkan Mahasiswa\n";
        cout << "2. Menghitung Nilai Akhir, Huruf, dan Kelulusan\n";
        cout << "3. Mencari NIM dan Mengubah Nilai\n";
        cout << "4. Menghitung Ulang Nilai\n";
        cout << "5. Menampilkan Seluruh Mahasiswa\n";
        cout << "6. Menghitung Rata-rata, Tertinggi, dan Terendah\n";
        cout << "7. Menghitung Jumlah Setiap Kategori Nilai\n";
        cout << "8. Keluar\n";

        cout << "============================================\n";

        pilihan = (int)inputAngka("Pilih menu (1-8): ", 1, 8);

        switch (pilihan) {
            case 1:
                manager.tambahMahasiswa();
                break;

            case 2:
                manager.prosesNilai();
                break;

            case 3:
                manager.cariDanUbah();
                break;

            case 4:
                manager.hitungUlang();
                break;

            case 5:
                manager.tampilkanSemua();
                break;

            case 6:
                manager.statistikNilai();
                break;

            case 7:
                manager.hitungKategori();
                break;

            case 8:
                cout << "\nTerima kasih telah menggunakan program!\n";
                break;
        }

    } while (pilihan != 8);

    return 0;
}
