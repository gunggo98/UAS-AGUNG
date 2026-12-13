/*
 * ============================================================================
 *  UAS ALGORITMA DAN PEMROGRAMAN - UNIVERSITAS PAMULANG
 *  Tema : Perancangan dan Implementasi Aplikasi Sistem Parkir Kendaraan
 *         Menggunakan Bahasa Pemrograman C++
 *  Jenis: Aplikasi console (VERSI FINAL - SELURUH BUG DIPERBAIKI)
 * ============================================================================
 *  FITUR UTAMA
 *   1. Jenis kendaraan (Sepeda, Motor, Mobil, Bus/Truk) + kapasitas tiap jenis
 *   2. Kendaraan masuk  -> mencetak tiket masuk
 *   3. Kendaraan keluar -> hitung durasi, tarif, diskon member, denda tiket
 *                          hilang, pembayaran, kembalian, struk
 *   4. Daftar kendaraan yang sedang parkir
 *   5. Pencarian kendaraan berdasarkan plat nomor
 *   6. Rekap pendapatan (per jenis, total diskon, denda, rata-rata durasi)
 *   7. Riwayat transaksi diurutkan dari tarif terbesar (bubble sort)
 *   8. Tabel tarif + data contoh (demo)
 *
 *  ATURAN BISNIS
 *   - Gratis jika durasi <= 15 menit.
 *   - Durasi dibulatkan ke atas per jam, minimal 1 jam.
 *   - Tarif = jam pertama + (jam berikutnya x tarif per jam berikutnya).
 *   - Ada batas maksimum tarif per 24 jam. Jika parkir lebih dari 24 jam,
 *     setiap 24 jam penuh dihitung sebesar tarif maksimum per hari.
 *   - Member mendapat diskon 10% dari tarif parkir.
 *   - Tiket hilang dikenakan denda Rp 20.000 (tambahan).
 *   - Pembayaran harus >= total bayar; jika kurang, diminta input ulang.
 * ============================================================================
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
using namespace std;

// ---------------------------------------------------------------------------
//  KONSTANTA
// ---------------------------------------------------------------------------
const int MAKS_DATA            = 200;    // kapasitas array transaksi
const int JUMLAH_JENIS         = 4;      // jumlah jenis kendaraan
const int MENIT_GRATIS         = 15;     // batas gratis (menit)
const long long DENDA_TIKET_HILANG = 20000LL;
const int DISKON_MEMBER_PERSEN = 50;

// Array konstanta tarif (indeks 0..3 = Sepeda, Motor, Mobil, Bus/Truk)
const string NAMA_JENIS[JUMLAH_JENIS]             = {"Sepeda", "Motor", "Mobil", "Bus/Truk"};
const long long TARIF_JAM_PERTAMA[JUMLAH_JENIS]     = {1000LL, 2000LL, 4000LL, 8000LL};
const long long TARIF_JAM_BERIKUTNYA[JUMLAH_JENIS]  = {500LL, 1000LL, 2000LL, 4000LL};
const long long TARIF_MAKS_HARIAN[JUMLAH_JENIS]     = {3000LL, 8000LL, 20000LL, 40000LL};
const int KAPASITAS_JENIS[JUMLAH_JENIS]             = {20, 50, 30, 10};

// ---------------------------------------------------------------------------
//  STRUCT DATA KENDARAAN / TRANSAKSI
// ---------------------------------------------------------------------------
struct Kendaraan {
    int       noTiket;
    string    plat;
    int       jenis;          // indeks jenis kendaraan
    int       jamMasuk;
    int       menitMasuk;
    int       hariKeluar;     // 0 = keluar di hari yang sama
    int       jamKeluar;
    int       menitKeluar;
    int       durasiMenit;
    long long tarif;          // tarif sebelum diskon
    long long diskon;
    long long denda;
    long long total;          // total yang harus dibayar
    long long bayar;
    long long kembalian;
    bool      member;
    bool      tiketHilang;
    bool      aktif;          // true = masih parkir, false = sudah keluar
};

// ---------------------------------------------------------------------------
//  VARIABEL GLOBAL
// ---------------------------------------------------------------------------
Kendaraan dataParkir[MAKS_DATA];   // array utama penyimpan entri
int jumlahData = 0;                // jumlah entri yang tersimpan
int nomorTiketBerikutnya = 1001;   // penomoran tiket otomatis

// ---------------------------------------------------------------------------
//  PROTOTYPE FUNGSI
// ---------------------------------------------------------------------------
long long hitungTarif(int jenis, int durasiMenit);
int       hitungDurasiMenit(int jamMasuk, int menitMasuk, int hariKeluar, int jamKeluar, int menitKeluar);
int       cariAktif(const string &plat);
int       hitungAktifPerJenis(int jenis);
int       bacaAngka(const string &pesan, int minimum, int maksimum);
bool      bacaYaTidak(const string &pesan);
bool      platValid(const string &plat);
string    rapikanSpasiKapital(string teks);
string    bacaPlat();
string    bacaCariPlat();
string    formatRupiah(long long angka);
string    formatJam(int jam, int menit);
string    formatDurasi(int menit);

void garis(char karakter = '=', int panjang = 60);
void tampilJudul();
void tampilMenu();
void tampilTabelTarif();
void pilihJenisKendaraan(int &jenis);
void kendaraanMasuk();
void kendaraanKeluar();
void cetakTiketMasuk(const Kendaraan *k);
void cetakStruk(const Kendaraan *k);
void tampilKendaraanParkir();
void cariKendaraan();
void rekapPendapatan();
void riwayatTerurut();
void isiDataContoh();
void tungguEnter();

// ===========================================================================
//  FUNGSI PEMBANTU TAMPILAN & INPUT
// ===========================================================================

void garis(char karakter, int panjang) {
    for (int i = 0; i < panjang; i++) {
        cout << karakter;
    }
    cout << endl;
}

void tungguEnter() {
    cout << "\nTekan ENTER untuk kembali ke menu...";
    string sisa;
    getline(cin, sisa);
}

int bacaAngka(const string &pesan, int minimum, int maksimum) {
    string masukan;
    while (true) {
        cout << pesan << " [" << minimum << "-" << maksimum << "]: ";
        getline(cin, masukan);

        bool valid = !masukan.empty() && masukan.length() <= 9;
        for (size_t i = 0; i < masukan.length() && valid; i++) {
            if (!isdigit((unsigned char)masukan[i])) {
                valid = false;
            }
        }

        if (!valid) {
            cout << "  [!] Input tidak valid. Masukkan angka bulat saja.\n";
            continue;
        }

        int nilai = stoi(masukan);
        if (nilai < minimum || nilai > maksimum) {
            cout << "  [!] Nilai di luar batas. Harus antara "
                 << minimum << " sampai " << maksimum << ".\n";
            continue;
        }
        return nilai;
    }
}

bool bacaYaTidak(const string &pesan) {
    string masukan;
    while (true) {
        cout << pesan << " (y/n): ";
        getline(cin, masukan);
        if (masukan.length() == 1) {
            char c = (char)tolower((unsigned char)masukan[0]);
            if (c == 'y') return true;
            if (c == 'n') return false;
        }
        cout << "  [!] Jawab dengan 'y' atau 'n'.\n";
    }
}

string rapikanSpasiKapital(string teks) {
    while (!teks.empty() && teks[0] == ' ') teks.erase(0, 1);
    while (!teks.empty() && teks[teks.length() - 1] == ' ') teks.erase(teks.length() - 1, 1);

    string hasil = "";
    bool spasiSebelumnya = false;
    for (size_t i = 0; i < teks.length(); i++) {
        unsigned char c = (unsigned char)teks[i];
        if (c == ' ') {
            if (!spasiSebelumnya) {
                hasil += ' ';
                spasiSebelumnya = true;
            }
        } else {
            hasil += (char)toupper(c);
            spasiSebelumnya = false;
        }
    }
    return hasil;
}

bool platValid(const string &plat) {
    if (plat.length() < 3 || plat.length() > 10) return false;
    bool adaHuruf = false, adaAngka = false;
    for (size_t i = 0; i < plat.length(); i++) {
        unsigned char c = (unsigned char)plat[i];
        if (isalpha(c)) adaHuruf = true;
        else if (isdigit(c)) adaAngka = true;
        else if (c != ' ') return false;
    }
    return adaHuruf && adaAngka;
}

string bacaPlat() {
    string plat;
    while (true) {
        cout << "Masukkan plat nomor (contoh: B 1234 XYZ): ";
        getline(cin, plat);
        plat = rapikanSpasiKapital(plat);

        if (!platValid(plat)) {
            cout << "  [!] Plat tidak valid (3-10 karakter, harus ada huruf dan angka).\n";
            continue;
        }
        return plat;
    }
}

string bacaCariPlat() {
    string plat;
    while (true) {
        cout << "Masukkan plat nomor yang dicari: ";
        getline(cin, plat);
        plat = rapikanSpasiKapital(plat);

        if (plat.empty()) {
            cout << "  [!] Plat nomor tidak boleh kosong.\n";
            continue;
        }
        return plat;
    }
}

// Bug #8 sudah diperbaiki: pemisah ribuan dihitung dari kanan ke kiri
string formatRupiah(long long angka) {
    bool negatif = angka < 0;
    unsigned long long nilai = negatif ? (unsigned long long)(-(angka + 1)) + 1ULL : (unsigned long long)angka;
    string s = to_string(nilai);
    string hasil = "";
    int hitung = 0;
    for (int i = (int)s.length() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i != 0) {
            hasil = "." + hasil;
        }
    }
    return (negatif ? "-Rp " : "Rp ") + hasil;
}

string formatJam(int jam, int menit) {
    string j = (jam < 10 ? "0" : "") + to_string(jam);
    string m = (menit < 10 ? "0" : "") + to_string(menit);
    return j + ":" + m;
}

string formatDurasi(int menit) {
    int jam = menit / 60;
    int sisa = menit % 60;
    return to_string(jam) + " jam " + to_string(sisa) + " menit";
}

// ===========================================================================
//  FUNGSI PROSES / PERHITUNGAN
// ===========================================================================

int hitungDurasiMenit(int jamMasuk, int menitMasuk, int hariKeluar, int jamKeluar, int menitKeluar) {
    int totalMasuk  = jamMasuk * 60 + menitMasuk;
    int totalKeluar = hariKeluar * 1440 + jamKeluar * 60 + menitKeluar;
    return totalKeluar - totalMasuk;
}

long long hitungTarif(int jenis, int durasiMenit) {
    if (durasiMenit <= MENIT_GRATIS) {
        return 0LL;
    }

    int totalJam = durasiMenit / 60;
    if (durasiMenit % 60 != 0) {
        totalJam++;
    }
    if (totalJam < 1) {
        totalJam = 1;
    }

    int hariPenuh = totalJam / 24;
    int sisaJam   = totalJam % 24;

    long long tarifSisa = 0LL;
    if (sisaJam > 0) {
        tarifSisa = TARIF_JAM_PERTAMA[jenis] + (long long)(sisaJam - 1) * TARIF_JAM_BERIKUTNYA[jenis];
        if (tarifSisa > TARIF_MAKS_HARIAN[jenis]) {
            tarifSisa = TARIF_MAKS_HARIAN[jenis];
        }
    }

    return (long long)hariPenuh * TARIF_MAKS_HARIAN[jenis] + tarifSisa;
}

int cariAktif(const string &plat) {
    for (int i = 0; i < jumlahData; i++) {
        if (dataParkir[i].aktif && dataParkir[i].plat == plat) {
            return i;
        }
    }
    return -1;
}

int hitungAktifPerJenis(int jenis) {
    int jumlah = 0;
    for (int i = 0; i < jumlahData; i++) {
        if (dataParkir[i].aktif && dataParkir[i].jenis == jenis) {
            jumlah++;
        }
    }
    return jumlah;
}

// ===========================================================================
//  TAMPILAN
// ===========================================================================

void tampilJudul() {
    garis('=');
    cout << "         SISTEM PARKIR KENDARAAN - UNIVERSITAS PAMULANG\n";
    cout << "            Aplikasi Console C++ | UAS Algoritma\n";
    garis('=');
}

void tampilMenu() {
    cout << "\n";
    garis('-');
    cout << "                       MENU UTAMA\n";
    garis('-');
    cout << " 1. Kendaraan Masuk (cetak tiket)\n";
    cout << " 2. Kendaraan Keluar (hitung tarif & bayar)\n";
    cout << " 3. Daftar Kendaraan yang Sedang Parkir\n";
    cout << " 4. Cari Kendaraan berdasarkan Plat\n";
    cout << " 5. Rekap Pendapatan\n";
    cout << " 6. Riwayat Transaksi (urut tarif terbesar)\n";
    cout << " 7. Tabel Tarif & Aturan\n";
    cout << " 8. Isi Data Contoh (5 kendaraan)\n";
    cout << " 0. Keluar\n";
    garis('-');
}

void tampilTabelTarif() {
    cout << "\n";
    garis('=', 72);
    cout << "                         TABEL TARIF PARKIR\n";
    garis('=', 72);
    cout << left << setw(5) << "No" << setw(12) << "Jenis"
         << right << setw(13) << "Jam Pertama" << setw(13) << "Jam Berikut"
         << setw(14) << "Maks/24 Jam" << setw(10) << "Kapasitas" << endl;
    garis('-', 72);
    for (int i = 0; i < JUMLAH_JENIS; i++) {
        cout << left << setw(5) << (i + 1) << setw(12) << NAMA_JENIS[i]
             << right << setw(13) << formatRupiah(TARIF_JAM_PERTAMA[i])
             << setw(13) << formatRupiah(TARIF_JAM_BERIKUTNYA[i])
             << setw(14) << formatRupiah(TARIF_MAKS_HARIAN[i])
             << setw(10) << KAPASITAS_JENIS[i] << endl;
    }
    garis('-', 72);
    cout << "Aturan:\n";
    cout << " - Durasi <= " << MENIT_GRATIS << " menit GRATIS.\n";
    cout << " - Durasi dibulatkan ke atas per jam (minimal 1 jam).\n";
    cout << " - Diskon member " << DISKON_MEMBER_PERSEN << "% dari tarif parkir.\n";
    cout << " - Denda tiket hilang " << formatRupiah(DENDA_TIKET_HILANG) << ".\n";
    cout << " - Lebih dari 24 jam: tiap 24 jam penuh = tarif maksimum harian.\n";
}

void pilihJenisKendaraan(int &jenis) {
    cout << "\nJenis kendaraan:\n";
    for (int i = 0; i < JUMLAH_JENIS; i++) {
        cout << "  " << (i + 1) << ". " << left << setw(10) << NAMA_JENIS[i]
             << " (sisa slot: " << (KAPASITAS_JENIS[i] - hitungAktifPerJenis(i)) << ")\n";
    }
    jenis = bacaAngka("Pilih jenis kendaraan", 1, JUMLAH_JENIS) - 1;
}

void cetakTiketMasuk(const Kendaraan *k) {
    cout << "\n";
    garis('*', 40);
    cout << "          TIKET PARKIR MASUK\n";
    garis('*', 40);
    cout << " No. Tiket   : " << k->noTiket << endl;
    cout << " Plat Nomor  : " << k->plat << endl;
    cout << " Jenis       : " << NAMA_JENIS[k->jenis] << endl;
    cout << " Jam Masuk   : " << formatJam(k->jamMasuk, k->menitMasuk) << endl;
    cout << " Status      : " << (k->member ? "MEMBER" : "UMUM") << endl;
    garis('*', 40);
    cout << " Simpan tiket ini. Tiket hilang kena denda\n " << formatRupiah(DENDA_TIKET_HILANG) << ".\n";
    garis('*', 40);
}

void cetakStruk(const Kendaraan *k) {
    bool gratisWaktu = (k->durasiMenit <= MENIT_GRATIS);

    cout << "\n";
    garis('=', 46);
    cout << "          STRUK PEMBAYARAN PARKIR\n";
    garis('=', 46);
    cout << " No. Tiket    : " << k->noTiket << endl;
    cout << " Plat Nomor   : " << k->plat << endl;
    cout << " Jenis        : " << NAMA_JENIS[k->jenis] << endl;
    cout << " Status       : " << (k->member ? "MEMBER (Diskon 50%)" : "UMUM") << endl;
    cout << " Jam Masuk    : " << formatJam(k->jamMasuk, k->menitMasuk) << endl;
    cout << " Jam Keluar   : " << formatJam(k->jamKeluar, k->menitKeluar);
    if (k->hariKeluar > 0) {
        cout << " (+" << k->hariKeluar << " hari)";
    }
    cout << endl;
    cout << " Durasi       : " << formatDurasi(k->durasiMenit)
         << (gratisWaktu ? " [GRATIS]" : "") << endl;
    garis('-', 46);
    cout << left << setw(24) << " Tarif Parkir" << right << setw(22) << formatRupiah(k->tarif) << endl;
    if (k->member || k->diskon > 0) {
        cout << left << setw(24) << " Diskon Member (50%)" << right << setw(22)
             << (k->diskon > 0 ? ("- " + formatRupiah(k->diskon)) : formatRupiah(0LL)) << endl;
    }
    if (k->tiketHilang || k->denda > 0) {
        cout << left << setw(24) << " Denda Tiket Hilang" << right << setw(22) << formatRupiah(k->denda) << endl;
    }
    garis('-', 46);
    cout << left << setw(24) << " TOTAL BAYAR" << right << setw(22) << formatRupiah(k->total) << endl;
    cout << left << setw(24) << " Uang Dibayar" << right << setw(22) << formatRupiah(k->bayar) << endl;
    cout << left << setw(24) << " Kembalian" << right << setw(22) << formatRupiah(k->kembalian) << endl;
    if (gratisWaktu && k->tiketHilang) {
        cout << " Catatan      : Durasi gratis; bayar denda tiket.\n";
    }
    garis('=', 46);
    cout << "        Terima kasih, hati-hati di jalan!\n";
    garis('=', 46);
}

// ===========================================================================
//  FITUR UTAMA
// ===========================================================================

void kendaraanMasuk() {
    cout << "\n=== KENDARAAN MASUK ===\n";

    if (jumlahData >= MAKS_DATA) {
        cout << "[!] Data penuh (" << MAKS_DATA << " transaksi). Tidak bisa menambah kendaraan.\n";
        return;
    }

    int jenis;
    pilihJenisKendaraan(jenis);

    if (hitungAktifPerJenis(jenis) >= KAPASITAS_JENIS[jenis]) {
        cout << "[!] Slot parkir untuk " << NAMA_JENIS[jenis] << " sudah PENUH.\n";
        return;
    }

    string plat = bacaPlat();

    if (cariAktif(plat) != -1) {
        cout << "[!] Kendaraan dengan plat " << plat << " sudah tercatat parkir.\n";
        return;
    }

    int jam     = bacaAngka("Jam masuk (24 jam)", 0, 23);
    int menit   = bacaAngka("Menit masuk", 0, 59);
    bool member = bacaYaTidak("Apakah kendaraan ini member");

    Kendaraan baru;
    baru.noTiket     = nomorTiketBerikutnya++;
    baru.plat        = plat;
    baru.jenis       = jenis;
    baru.jamMasuk    = jam;
    baru.menitMasuk  = menit;
    baru.hariKeluar  = 0;
    baru.jamKeluar   = 0;
    baru.menitKeluar = 0;
    baru.durasiMenit = 0;
    baru.tarif       = 0LL;
    baru.diskon      = 0LL;
    baru.denda       = 0LL;
    baru.total       = 0LL;
    baru.bayar       = 0LL;
    baru.kembalian   = 0LL;
    baru.member      = member;
    baru.tiketHilang = false;
    baru.aktif       = true;

    dataParkir[jumlahData] = baru;
    jumlahData++;

    cetakTiketMasuk(&dataParkir[jumlahData - 1]);
}

void kendaraanKeluar() {
    cout << "\n=== KENDARAAN KELUAR ===\n";

    string plat = bacaPlat();
    int idx = cariAktif(plat);

    if (idx == -1) {
        cout << "[!] Kendaraan dengan plat " << plat << " tidak ditemukan / sudah keluar.\n";
        return;
    }

    Kendaraan *k = &dataParkir[idx];
    cout << "Ditemukan: tiket " << k->noTiket << ", " << NAMA_JENIS[k->jenis]
         << ", masuk pukul " << formatJam(k->jamMasuk, k->menitMasuk) << endl;

    int hari  = bacaAngka("Keluar berapa hari setelah masuk (0 = hari yang sama)", 0, 30);
    int jam   = bacaAngka("Jam keluar (24 jam)", 0, 23);
    int menit = bacaAngka("Menit keluar", 0, 59);

    int durasi = hitungDurasiMenit(k->jamMasuk, k->menitMasuk, hari, jam, menit);
    if (durasi < 0) {
        cout << "[!] Waktu keluar lebih awal dari waktu masuk. Transaksi dibatalkan.\n";
        return;
    }

    bool hilang = bacaYaTidak("Apakah tiket hilang");

    long long tarif  = hitungTarif(k->jenis, durasi);
    long long diskon = 0LL;
    if (k->member) {
        diskon = tarif * DISKON_MEMBER_PERSEN / 100LL;
    }
    long long denda = hilang ? DENDA_TIKET_HILANG : 0LL;
    long long total = tarif - diskon + denda;

    cout << "\nDurasi parkir : " << formatDurasi(durasi) << endl;
    cout << "Total bayar   : " << formatRupiah(total) << endl;

    long long bayar = 0LL;
    while (true) {
        int inputBayar = bacaAngka("Masukkan uang pembayaran (Rp)", 0, 100000000);
        bayar = (long long)inputBayar;
        if (bayar >= total) {
            break;
        }
        cout << "  [!] Uang kurang " << formatRupiah(total - bayar) << ". Masukkan ulang.\n";
    }

    k->hariKeluar  = hari;
    k->jamKeluar   = jam;
    k->menitKeluar = menit;
    k->durasiMenit = durasi;
    k->tarif       = tarif;
    k->diskon      = diskon;
    k->denda       = denda;
    k->total       = total;
    k->bayar       = bayar;
    k->kembalian   = bayar - total;
    k->tiketHilang = hilang;
    k->aktif       = false;

    cetakStruk(k);
}

void tampilKendaraanParkir() {
    cout << "\n=== DAFTAR KENDARAAN YANG SEDANG PARKIR ===\n";
    garis('=', 66);
    cout << left << setw(6) << "No" << setw(9) << "Tiket" << setw(14) << "Plat"
         << setw(11) << "Jenis" << setw(8) << "Masuk" << setw(10) << "Status" << endl;
    garis('-', 66);

    int nomor = 0;
    for (int i = 0; i < jumlahData; i++) {
        if (dataParkir[i].aktif) {
            nomor++;
            cout << left << setw(6) << nomor
                 << setw(9) << dataParkir[i].noTiket
                 << setw(14) << dataParkir[i].plat
                 << setw(11) << NAMA_JENIS[dataParkir[i].jenis]
                 << setw(8) << formatJam(dataParkir[i].jamMasuk, dataParkir[i].menitMasuk)
                 << setw(10) << (dataParkir[i].member ? "Member" : "Umum") << endl;
        }
    }
    if (nomor == 0) {
        cout << "  (Tidak ada kendaraan yang sedang parkir)\n";
    }
    garis('-', 66);
    cout << "Total kendaraan parkir: " << nomor << endl;

    cout << "Isi per jenis        : ";
    for (int j = 0; j < JUMLAH_JENIS; j++) {
        cout << NAMA_JENIS[j] << "=" << hitungAktifPerJenis(j) << "/" << KAPASITAS_JENIS[j];
        if (j < JUMLAH_JENIS - 1) cout << ", ";
    }
    cout << endl;
}

void cariKendaraan() {
    cout << "\n=== CARI KENDARAAN ===\n";
    string plat = bacaCariPlat();

    bool ketemu = false;
    for (int i = 0; i < jumlahData; i++) {
        if (dataParkir[i].plat == plat) {
            ketemu = true;
            cout << "\nTiket " << dataParkir[i].noTiket << " | "
                 << NAMA_JENIS[dataParkir[i].jenis]
                 << (dataParkir[i].member ? " [Member]" : " [Umum]")
                 << " | masuk " << formatJam(dataParkir[i].jamMasuk, dataParkir[i].menitMasuk) << " | ";
            if (dataParkir[i].aktif) {
                cout << "STATUS: MASIH PARKIR\n";
            } else {
                cout << "STATUS: SUDAH KELUAR | durasi "
                     << formatDurasi(dataParkir[i].durasiMenit)
                     << " | total " << formatRupiah(dataParkir[i].total) << endl;
            }
        }
    }
    if (!ketemu) {
        cout << "Kendaraan dengan plat " << plat << " tidak ditemukan.\n";
    }
}

void rekapPendapatan() {
    cout << "\n=== REKAP PENDAPATAN PARKIR ===\n";

    int       jumlahKeluar[JUMLAH_JENIS] = {0, 0, 0, 0};
    long long pendapatan[JUMLAH_JENIS]   = {0LL, 0LL, 0LL, 0LL};
    long long totalPendapatan = 0LL, totalDiskon = 0LL, totalDenda = 0LL;
    long long totalDurasi = 0LL;
    int       banyakKeluar = 0, banyakParkir = 0, banyakGratis = 0, banyakMember = 0;

    for (int i = 0; i < jumlahData; i++) {
        if (dataParkir[i].aktif) {
            banyakParkir++;
        } else {
            int j = dataParkir[i].jenis;
            jumlahKeluar[j]++;
            pendapatan[j] += dataParkir[i].total;
            totalPendapatan += dataParkir[i].total;
            totalDiskon += dataParkir[i].diskon;
            totalDenda  += dataParkir[i].denda;
            totalDurasi += (long long)dataParkir[i].durasiMenit;
            banyakKeluar++;
            if (dataParkir[i].tarif == 0LL) banyakGratis++;
            if (dataParkir[i].member) banyakMember++;
        }
    }

    garis('=', 56);
    cout << left << setw(14) << "Jenis" << setw(14) << "Jml Keluar" << right << setw(20) << "Pendapatan" << endl;
    garis('-', 56);
    for (int j = 0; j < JUMLAH_JENIS; j++) {
        cout << left << setw(14) << NAMA_JENIS[j] << setw(14) << jumlahKeluar[j]
             << right << setw(20) << formatRupiah(pendapatan[j]) << endl;
    }
    garis('-', 56);
    cout << left << setw(28) << "Total pendapatan"       << right << setw(28) << formatRupiah(totalPendapatan) << endl;
    cout << left << setw(28) << "Total diskon member"    << right << setw(28) << formatRupiah(totalDiskon) << endl;
    cout << left << setw(28) << "Total denda tiket"      << right << setw(28) << formatRupiah(totalDenda) << endl;
    garis('-', 56);
    cout << "Kendaraan sudah keluar  : " << banyakKeluar << endl;
    cout << "Kendaraan masih parkir  : " << banyakParkir << endl;
    cout << "Transaksi gratis        : " << banyakGratis << endl;
    cout << "Transaksi member        : " << banyakMember << endl;
    if (banyakKeluar > 0) {
        double rataDurasi = (double)totalDurasi / banyakKeluar;
        long long rataPendapatan = (totalPendapatan + (banyakKeluar / 2LL)) / banyakKeluar;
        cout << fixed << setprecision(1);
        cout << "Rata-rata durasi parkir : " << rataDurasi << " menit\n";
        cout << "Rata-rata pendapatan    : " << formatRupiah(rataPendapatan) << " / kendaraan\n";
    } else {
        cout << "(Belum ada kendaraan yang keluar)\n";
    }
    garis('=', 56);
}

void riwayatTerurut() {
    cout << "\n=== RIWAYAT TRANSAKSI (URUT TOTAL BAYAR TERBESAR) ===\n";

    int idx[MAKS_DATA];
    int n = 0;
    for (int i = 0; i < jumlahData; i++) {
        if (!dataParkir[i].aktif) {
            idx[n] = i;
            n++;
        }
    }

    if (n == 0) {
        cout << "Belum ada transaksi selesai.\n";
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (dataParkir[idx[j]].total < dataParkir[idx[j + 1]].total) {
                int tmp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = tmp;
            }
        }
    }

    garis('=', 78);
    cout << left << setw(5) << "No" << setw(8) << "Tiket" << setw(13) << "Plat"
         << setw(10) << "Jenis" << setw(16) << "Durasi" << right << setw(14) << "Total Bayar" << endl;
    garis('-', 78);
    for (int i = 0; i < n; i++) {
        const Kendaraan &k = dataParkir[idx[i]];
        cout << left << setw(5) << (i + 1) << setw(8) << k.noTiket << setw(13) << k.plat
             << setw(10) << NAMA_JENIS[k.jenis] << setw(16) << formatDurasi(k.durasiMenit)
             << right << setw(14) << formatRupiah(k.total) << endl;
    }
    garis('=', 78);
}

void isiDataContoh() {
    cout << "\n=== ISI DATA CONTOH ===\n";

    const string platContoh[5]  = {"B 1234 ABC", "D 5678 XY", "B 9012 KLM", "A 3456 QR", "F 7788 ZT"};
    const int jenisContoh[5]    = {2, 1, 1, 3, 0};
    const int jamContoh[5]      = {8, 9, 10, 7, 11};
    const int menitContoh[5]    = {15, 30, 0, 45, 20};
    const bool memberContoh[5]  = {true, false, true, false, false};

    int ditambah = 0;
    for (int i = 0; i < 5; i++) {
        if (jumlahData >= MAKS_DATA) {
            cout << "[!] Data penuh.\n";
            break;
        }
        if (cariAktif(platContoh[i]) != -1) {
            cout << "  - " << platContoh[i] << " dilewati (sudah parkir).\n";
            continue;
        }
        if (hitungAktifPerJenis(jenisContoh[i]) >= KAPASITAS_JENIS[jenisContoh[i]]) {
            cout << "  - " << platContoh[i] << " dilewati (slot penuh).\n";
            continue;
        }

        Kendaraan k;
        k.noTiket     = nomorTiketBerikutnya++;
        k.plat        = platContoh[i];
        k.jenis       = jenisContoh[i];
        k.jamMasuk    = jamContoh[i];
        k.menitMasuk  = menitContoh[i];
        k.hariKeluar  = 0;
        k.jamKeluar   = 0;
        k.menitKeluar = 0;
        k.durasiMenit = 0;
        k.tarif = k.diskon = k.denda = k.total = k.bayar = k.kembalian = 0LL;
        k.member      = memberContoh[i];
        k.tiketHilang = false;
        k.aktif       = true;

        dataParkir[jumlahData] = k;
        jumlahData++;
        ditambah++;
        cout << "  + " << k.plat << " (" << NAMA_JENIS[k.jenis] << ") masuk "
             << formatJam(k.jamMasuk, k.menitMasuk) << endl;
    }
    cout << ditambah << " kendaraan contoh ditambahkan.\n";
}

// ===========================================================================
//  PROGRAM UTAMA
// ===========================================================================
int main() {
    int pilihan;

    tampilJudul();

    do {
        tampilMenu();
        pilihan = bacaAngka("Pilih menu", 0, 8);

        switch (pilihan) {
            case 1:
                kendaraanMasuk();
                tungguEnter();
                break;
            case 2:
                kendaraanKeluar();
                tungguEnter();
                break;
            case 3:
                tampilKendaraanParkir();
                tungguEnter();
                break;
            case 4:
                cariKendaraan();
                tungguEnter();
                break;
            case 5:
                rekapPendapatan();
                tungguEnter();
                break;
            case 6:
                riwayatTerurut();
                tungguEnter();
                break;
            case 7:
                tampilTabelTarif();
                tungguEnter();
                break;
            case 8:
                isiDataContoh();
                tungguEnter();
                break;
            case 0:
                cout << "\nTerima kasih telah menggunakan Sistem Parkir Kendaraan.\n";
                break;
            default:
                cout << "[!] Menu tidak tersedia.\n";
        }
    } while (pilihan != 0);

    return 0;
}