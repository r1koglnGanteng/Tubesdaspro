/* ======================================================================
 *  SISTEM MANAJEMEN TAGIHAN LISTRIK, AIR & INTERNET RUMAH TANGGA
 *  Praktikum Dasar Pemrograman - Bahasa C
 * ----------------------------------------------------------------------
 *  Kelompok : (isi nama & NIM 3 anggota di sini)
 *
 *  TARIF
 *    - Listrik 900-1300 VA : Rp 1.500 / kWh
 *    - Air (PDAM)          : Rp 4.500 / m3
 *    - WiFi 75 Mbps        : Rp 240.000 / bulan (flat)
 *
 *  ALGORITMA UTAMA
 *    1. Mulai, tampilkan banner
 *    2. Registrasi pelanggan (nama, ID, alamat, daya VA)
 *    3. Ulangi menu sampai pilihan = 0:
 *         1 input tagihan bulanan   5 statistik & total
 *         2 detail/struk tagihan    6 info tarif
 *         3 riwayat tagihan         7 info variabel & memori
 *         4 bayar tagihan
 *    4. Selesai
 *
 *  PETA MATERI -> KODE
 *    Basic I/O ........ printf, fgets, sscanf (bacaTeks, bacaInt, bacaDouble)
 *    Variable & address  infoMemori() : &variabel, %p, sizeof
 *    Operator ......... aritmatika, relasional, logika, +=, ++, ?:, cast
 *    Decisions ........ if / else if / else, switch-case, ternary
 *    Loops ............ for, while, do-while
 *    Pointer .......... parameter pointer, ->, aritmetika pointer, tukar()
 *    Array ............ riwayat[MAX_BULAN], NAMA_BULAN[]
 *    Function ......... 20+ fungsi (lihat prototype)
 *    Recursive ........ totalRekursif(), formatRupiah()
 *    String ........... strlen, strcpy, strcat, strcmp, sprintf, toupper
 *    Struct ........... Tarif, Pelanggan, Tagihan
 *    Storage class .... auto, register, static, extern
 * ====================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ===== KONSTANTA ===== */
#define MAX_BULAN       12
#define PANJANG_NAMA    50
#define PANJANG_ID      15
#define PANJANG_ALAMAT  60
#define DAYA_MIN        900
#define DAYA_MAX        1300

/* Batas kategori pemakaian (asumsi simulasi, boleh disesuaikan) */
#define LISTRIK_HEMAT   100.0   /* kWh */
#define LISTRIK_BOROS   250.0   /* kWh */
#define AIR_HEMAT       15.0    /* m3  */
#define AIR_BOROS       40.0    /* m3  */

/* ===== STRUCT ===== */
typedef struct {            /* data tarif layanan */
    long perKwh;            /* Rp per kWh */
    long perM3;             /* Rp per m3 */
    long wifiBulanan;       /* Rp per bulan */
    int  kecepatanMbps;     /* kecepatan paket wifi */
} Tarif;

typedef struct {            /* data pelanggan */
    char nama[PANJANG_NAMA];
    char idPelanggan[PANJANG_ID];
    char alamat[PANJANG_ALAMAT];
    int  dayaVA;
} Pelanggan;

typedef struct {            /* data tagihan satu bulan */
    int    bulan;           /* 1-12 */
    double kwh;             /* pemakaian listrik */
    double m3;              /* pemakaian air */
    long   biayaListrik;
    long   biayaAir;
    long   biayaWifi;
    long   totalBayar;
    int    lunas;           /* 0 = belum, 1 = lunas */
} Tagihan;

/* ===== VARIABEL GLOBAL & STORAGE CLASS ===== */
extern int jumlahTagihan;   /* extern: deklarasi, definisinya tepat di bawah */
int jumlahTagihan = 0;      /* jumlah bulan yang sudah tercatat */

static const char *NAMA_BULAN[MAX_BULAN + 1] = {   /* static: hanya terlihat di file ini */
    "", "Januari", "Februari", "Maret", "April", "Mei", "Juni",
    "Juli", "Agustus", "September", "Oktober", "November", "Desember"
};

/* ===== PROTOTYPE FUNGSI ===== */
/* input & validasi */
void   bacaTeks(const char *prompt, char *buffer, int ukuran);
int    bacaInt(const char *prompt, int min, int maks);
double bacaDouble(const char *prompt, double min, double maks);
int    konfirmasi(const char *pertanyaan);
int    validasiId(const char *id);
/* string */
void   kapitalAwalKata(char *s);
void   ubahKapital(char *s);
void   buatKodeTagihan(const Pelanggan *p, int bulan, char *hasil);
/* tampilan */
void   tampilkanBanner(void);
void   tampilkanMenu(void);
void   tampilkanTarif(const Tarif *tarif, const Pelanggan *p);
void   tampilkanTagihan(const Tagihan *t, const Pelanggan *p);
void   tampilkanRiwayat(const Tagihan arr[], int n);
void   tampilkanStatistik(const Tagihan arr[], int n);
void   cetakBaris(const char *label, long nilai);
/* logika tagihan */
void   inputPelanggan(Pelanggan *p);
void   inputTagihanBaru(Tagihan riwayat[], const Tarif *tarif, const Pelanggan *p);
void   hitungTagihan(Tagihan *t, const Tarif *tarif);
void   lihatDetailTagihan(const Tagihan riwayat[], int n, const Pelanggan *p);
void   bayarTagihan(Tagihan riwayat[], int n);
int    cariBulan(const Tagihan arr[], int n, int bulan);
void   urutkanRiwayat(Tagihan arr[], int n);
const char *kategoriPemakaian(double nilai, double batasHemat, double batasBoros);
int    catatTransaksi(void);
/* rekursif & pointer */
long   totalRekursif(const Tagihan arr[], int n, int hanyaBelumLunas);
void   formatRupiah(long n, char *hasil);
const Tagihan *cariTertinggi(const Tagihan *arr, int n);
const Tagihan *cariTerendah(const Tagihan *arr, int n);
void   tukar(int *a, int *b);
void   infoMemori(const Tagihan riwayat[]);

/* ======================================================================
 *  MAIN
 * ====================================================================== */
int main(void)
{
    Tarif tarif = {1500, 4500, 240000, 75};   /* listrik, air, wifi, Mbps */
    Pelanggan pelanggan;
    Tagihan riwayat[MAX_BULAN] = {0};
    int pilihan;

    tampilkanBanner();
    inputPelanggan(&pelanggan);

    do {                                       /* loop menu utama */
        tampilkanMenu();
        pilihan = bacaInt("Pilih menu [0-7] : ", 0, 7);

        switch (pilihan) {
            case 1: inputTagihanBaru(riwayat, &tarif, &pelanggan);          break;
            case 2: lihatDetailTagihan(riwayat, jumlahTagihan, &pelanggan); break;
            case 3: tampilkanRiwayat(riwayat, jumlahTagihan);               break;
            case 4: bayarTagihan(riwayat, jumlahTagihan);                   break;
            case 5: tampilkanStatistik(riwayat, jumlahTagihan);             break;
            case 6: tampilkanTarif(&tarif, &pelanggan);                     break;
            case 7: infoMemori(riwayat);                                    break;
            case 0: printf("\nTerima kasih, %s. Sampai jumpa!\n", pelanggan.nama); break;
            default: printf("[!] Menu tidak dikenal.\n");
        }
    } while (pilihan != 0);

    return 0;
}

/* ======================================================================
 *  BASIC I/O & VALIDASI
 * ====================================================================== */

/* Baca satu baris teks dengan aman (fgets), buang newline & sisa input */
void bacaTeks(const char *prompt, char *buffer, int ukuran)
{
    size_t panjang;
    int ch;

    printf("%s", prompt);
    if (fgets(buffer, ukuran, stdin) == NULL) {
        printf("\n[!] Input berakhir. Program ditutup.\n");
        exit(EXIT_FAILURE);
    }
    panjang = strlen(buffer);
    if (panjang > 0 && buffer[panjang - 1] == '\n') {
        buffer[panjang - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) { }   /* buang sisa input */
    }
}

/* Baca bilangan bulat dalam rentang [min, maks], ulangi sampai valid */
int bacaInt(const char *prompt, int min, int maks)
{
    char baris[64];
    int nilai;

    while (1) {
        bacaTeks(prompt, baris, sizeof(baris));
        if (sscanf(baris, "%d", &nilai) == 1 && nilai >= min && nilai <= maks) {
            return nilai;
        }
        printf("  [!] Masukkan bilangan bulat %d - %d.\n", min, maks);
    }
}

/* Baca bilangan desimal dalam rentang [min, maks], ulangi sampai valid */
double bacaDouble(const char *prompt, double min, double maks)
{
    char baris[64];
    double nilai;

    while (1) {
        bacaTeks(prompt, baris, sizeof(baris));
        if (sscanf(baris, "%lf", &nilai) == 1 && nilai >= min && nilai <= maks) {
            return nilai;
        }
        printf("  [!] Masukkan angka %.0f - %.0f.\n", min, maks);
    }
}

/* Pertanyaan ya/tidak: return 1 jika jawaban "y" atau "ya" */
int konfirmasi(const char *pertanyaan)
{
    char jawab[10];
    char *p;

    bacaTeks(pertanyaan, jawab, sizeof(jawab));
    for (p = jawab; *p != '\0'; p++) {
        *p = (char)tolower((unsigned char)*p);
    }
    return (strcmp(jawab, "y") == 0 || strcmp(jawab, "ya") == 0);
}

/* ID valid: 5-14 karakter, hanya huruf/angka */
int validasiId(const char *id)
{
    int panjang = (int)strlen(id);
    int i;

    if (panjang < 5 || panjang >= PANJANG_ID) {
        return 0;
    }
    for (i = 0; i < panjang; i++) {
        if (!isalnum((unsigned char)id[i])) {
            return 0;
        }
    }
    return 1;
}

/* ======================================================================
 *  STRING
 * ====================================================================== */

/* "budi santoso" -> "Budi Santoso" (memakai aritmetika pointer) */
void kapitalAwalKata(char *s)
{
    int awalKata = 1;

    while (*s != '\0') {
        if (awalKata && isalpha((unsigned char)*s)) {
            *s = (char)toupper((unsigned char)*s);
        } else {
            *s = (char)tolower((unsigned char)*s);
        }
        awalKata = (*s == ' ');
        s++;
    }
}

/* Ubah seluruh string menjadi huruf besar */
void ubahKapital(char *s)
{
    int i;
    for (i = 0; s[i] != '\0'; i++) {
        s[i] = (char)toupper((unsigned char)s[i]);
    }
}

/* Bentuk kode tagihan, contoh: INV-RT12345-02 */
void buatKodeTagihan(const Pelanggan *p, int bulan, char *hasil)
{
    char sufiks[8];

    strcpy(hasil, "INV-");
    strcat(hasil, p->idPelanggan);
    sprintf(sufiks, "-%02d", bulan);
    strcat(hasil, sufiks);
}

/* ======================================================================
 *  TAMPILAN
 * ====================================================================== */

void tampilkanBanner(void)
{
    printf("==================================================\n");
    printf("   SISTEM MANAJEMEN TAGIHAN RUMAH TANGGA\n");
    printf("   Listrik  |  Air (PDAM)  |  Internet (WiFi)\n");
    printf("==================================================\n");
}

void tampilkanMenu(void)
{
    printf("\n------------------- MENU UTAMA -------------------\n");
    printf("  1. Input tagihan bulanan\n");
    printf("  2. Lihat detail / struk tagihan\n");
    printf("  3. Lihat riwayat tagihan\n");
    printf("  4. Bayar tagihan\n");
    printf("  5. Statistik & total tagihan\n");
    printf("  6. Info tarif\n");
    printf("  7. Info variabel & alamat memori\n");
    printf("  0. Keluar\n");
    printf("--------------------------------------------------\n");
}

/* Cetak satu baris "label ....... Rp nilai" dengan format titik ribuan */
void cetakBaris(const char *label, long nilai)
{
    char rp[24];

    formatRupiah(nilai, rp);
    printf("  %-30s Rp %13s\n", label, rp);
}

void tampilkanTarif(const Tarif *tarif, const Pelanggan *p)
{
    char rp[24];

    printf("\n=============== INFO TARIF ===============\n");
    formatRupiah(tarif->perKwh, rp);
    printf("  Listrik %d VA   : Rp %s / kWh\n", p->dayaVA, rp);
    formatRupiah(tarif->perM3, rp);
    printf("  Air (PDAM)       : Rp %s / m3\n", rp);
    formatRupiah(tarif->wifiBulanan, rp);
    printf("  WiFi %d Mbps     : Rp %s / bulan\n", tarif->kecepatanMbps, rp);
    printf("==========================================\n");
}

/* Struk tagihan satu bulan */
void tampilkanTagihan(const Tagihan *t, const Pelanggan *p)
{
    char kode[30];
    char label[48];

    buatKodeTagihan(p, t->bulan, kode);

    printf("\n==================================================\n");
    printf("                  STRUK TAGIHAN\n");
    printf("==================================================\n");
    printf("  Kode       : %s\n", kode);
    printf("  Pelanggan  : %s\n", p->nama);
    printf("  Alamat     : %s\n", p->alamat);
    printf("  Periode    : %s\n", NAMA_BULAN[t->bulan]);
    printf("--------------------------------------------------\n");

    snprintf(label, sizeof(label), "Listrik %d VA (%.1f kWh)", p->dayaVA, t->kwh);
    cetakBaris(label, t->biayaListrik);
    snprintf(label, sizeof(label), "Air PDAM (%.1f m3)", t->m3);
    cetakBaris(label, t->biayaAir);
    cetakBaris("Internet WiFi (flat)", t->biayaWifi);

    printf("--------------------------------------------------\n");
    cetakBaris("TOTAL TAGIHAN", t->totalBayar);
    printf("  Status     : %s\n", t->lunas ? "LUNAS" : "BELUM LUNAS");
    printf("  Kategori   : Listrik %s | Air %s\n",
           kategoriPemakaian(t->kwh, LISTRIK_HEMAT, LISTRIK_BOROS),
           kategoriPemakaian(t->m3, AIR_HEMAT, AIR_BOROS));
    printf("==================================================\n");
}

/* Tabel riwayat semua tagihan */
void tampilkanRiwayat(const Tagihan arr[], int n)
{
    register int i;          /* register: counter loop yang sering dipakai */
    char rp[24];

    if (n == 0) {
        printf("[!] Belum ada data tagihan.\n");
        return;
    }

    printf("\n%-3s %-10s %8s %8s %15s  %-12s\n",
           "No", "Bulan", "kWh", "m3", "Total (Rp)", "Status");
    printf("----------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        formatRupiah(arr[i].totalBayar, rp);
        printf("%-3d %-10s %8.1f %8.1f %15s  %-12s\n",
               i + 1, NAMA_BULAN[arr[i].bulan], arr[i].kwh, arr[i].m3,
               rp, arr[i].lunas ? "Lunas" : "Belum lunas");
    }
}

/* Statistik: total, rata-rata, tertinggi, terendah, proporsi biaya */
void tampilkanStatistik(const Tagihan arr[], int n)
{
    long totalSemua, totalBelumLunas;
    long sumListrik = 0, sumAir = 0, sumWifi = 0;
    int i = 0;
    const Tagihan *tertinggi;
    const Tagihan *terendah;
    char label[48];

    if (n == 0) {
        printf("[!] Belum ada data tagihan.\n");
        return;
    }

    totalSemua      = totalRekursif(arr, n, 0);   /* semua tagihan */
    totalBelumLunas = totalRekursif(arr, n, 1);   /* hanya yang belum lunas */

    while (i < n) {                               /* akumulasi per komponen */
        sumListrik += arr[i].biayaListrik;
        sumAir     += arr[i].biayaAir;
        sumWifi    += arr[i].biayaWifi;
        i++;
    }

    tertinggi = cariTertinggi(arr, n);
    terendah  = cariTerendah(arr, n);

    printf("\n================= STATISTIK =================\n");
    printf("  Jumlah bulan tercatat : %d\n", n);
    cetakBaris("Total seluruh tagihan", totalSemua);
    cetakBaris("Total belum lunas", totalBelumLunas);
    cetakBaris("Rata-rata per bulan", totalSemua / n);
    snprintf(label, sizeof(label), "Tertinggi (%s)", NAMA_BULAN[tertinggi->bulan]);
    cetakBaris(label, tertinggi->totalBayar);
    snprintf(label, sizeof(label), "Terendah (%s)", NAMA_BULAN[terendah->bulan]);
    cetakBaris(label, terendah->totalBayar);
    printf("  Proporsi biaya : Listrik %.1f%% | Air %.1f%% | WiFi %.1f%%\n",
           (double)sumListrik * 100.0 / totalSemua,
           (double)sumAir * 100.0 / totalSemua,
           (double)sumWifi * 100.0 / totalSemua);
    printf("=============================================\n");
}

/* ======================================================================
 *  LOGIKA TAGIHAN
 * ====================================================================== */

/* Registrasi pelanggan: data diisi lewat pointer */
void inputPelanggan(Pelanggan *p)
{
    printf("\n=========== REGISTRASI PELANGGAN ===========\n");

    do {
        bacaTeks("Nama kepala keluarga           : ", p->nama, PANJANG_NAMA);
        if (strlen(p->nama) == 0) {
            printf("  [!] Nama tidak boleh kosong.\n");
        }
    } while (strlen(p->nama) == 0);
    kapitalAwalKata(p->nama);

    do {
        bacaTeks("ID pelanggan (5-14 huruf/angka): ", p->idPelanggan, PANJANG_ID);
        if (!validasiId(p->idPelanggan)) {
            printf("  [!] ID harus 5-14 karakter huruf/angka tanpa spasi.\n");
        }
    } while (!validasiId(p->idPelanggan));
    ubahKapital(p->idPelanggan);

    bacaTeks("Alamat rumah                   : ", p->alamat, PANJANG_ALAMAT);
    if (strlen(p->alamat) == 0) {
        strcpy(p->alamat, "-");
    }

    p->dayaVA = bacaInt("Daya listrik (900-1300 VA)     : ", DAYA_MIN, DAYA_MAX);
    printf("\n[OK] Selamat datang, %s!\n", p->nama);
}

/* Hitung seluruh biaya satu tagihan (t diubah langsung lewat pointer) */
void hitungTagihan(Tagihan *t, const Tarif *tarif)
{
    auto long subtotalUtilitas;     /* auto: variabel lokal biasa (default) */

    t->biayaListrik  = (long)(t->kwh * tarif->perKwh + 0.5);
    t->biayaAir      = (long)(t->m3 * tarif->perM3 + 0.5);
    t->biayaWifi     = tarif->wifiBulanan;
    subtotalUtilitas = t->biayaListrik + t->biayaAir;
    t->totalBayar    = subtotalUtilitas + t->biayaWifi;
    t->lunas         = 0;
}

/* Input pemakaian satu bulan -> hitung -> simpan ke array riwayat */
void inputTagihanBaru(Tagihan riwayat[], const Tarif *tarif, const Pelanggan *p)
{
    Tagihan *t;
    int bulan;

    if (jumlahTagihan >= MAX_BULAN) {
        printf("[!] Riwayat penuh (maksimal %d bulan).\n", MAX_BULAN);
        return;
    }

    bulan = bacaInt("Bulan tagihan (1-12)        : ", 1, 12);
    if (cariBulan(riwayat, jumlahTagihan, bulan) != -1) {
        printf("[!] Tagihan bulan %s sudah ada.\n", NAMA_BULAN[bulan]);
        return;
    }

    t = &riwayat[jumlahTagihan];       /* pointer ke slot kosong berikutnya */
    t->bulan = bulan;
    t->kwh   = bacaDouble("Pemakaian listrik (kWh)   : ", 0, 5000);
    t->m3    = bacaDouble("Pemakaian air (m3)        : ", 0, 1000);

    hitungTagihan(t, tarif);
    jumlahTagihan++;
    urutkanRiwayat(riwayat, jumlahTagihan);   /* urut berdasarkan bulan */

    printf("\n[OK] Tagihan tersimpan. No. transaksi #%03d\n", catatTransaksi());
    tampilkanTagihan(&riwayat[cariBulan(riwayat, jumlahTagihan, bulan)], p);
}

/* Cari tagihan berdasarkan bulan, tampilkan struknya */
void lihatDetailTagihan(const Tagihan riwayat[], int n, const Pelanggan *p)
{
    int bulan, idx;

    if (n == 0) {
        printf("[!] Belum ada data tagihan.\n");
        return;
    }
    bulan = bacaInt("Bulan yang dilihat (1-12)   : ", 1, 12);
    idx = cariBulan(riwayat, n, bulan);
    if (idx == -1) {
        printf("[!] Tagihan bulan %s belum diinput.\n", NAMA_BULAN[bulan]);
    } else {
        tampilkanTagihan(&riwayat[idx], p);
    }
}

/* Pembayaran: cek uang, hitung kembalian, ubah status jadi lunas */
void bayarTagihan(Tagihan riwayat[], int n)
{
    int bulan, idx;
    long uang, kembalian;
    char rp[24];

    if (n == 0) {
        printf("[!] Belum ada data tagihan.\n");
        return;
    }
    if (totalRekursif(riwayat, n, 1) == 0) {
        printf("[OK] Semua tagihan sudah lunas.\n");
        return;
    }

    tampilkanRiwayat(riwayat, n);
    bulan = bacaInt("\nBulan yang dibayar (1-12)    : ", 1, 12);
    idx = cariBulan(riwayat, n, bulan);

    if (idx == -1) {
        printf("[!] Tagihan bulan %s belum diinput.\n", NAMA_BULAN[bulan]);
        return;
    }
    if (riwayat[idx].lunas) {
        printf("[!] Tagihan bulan %s sudah lunas.\n", NAMA_BULAN[bulan]);
        return;
    }

    formatRupiah(riwayat[idx].totalBayar, rp);
    printf("Total yang harus dibayar : Rp %s\n", rp);
    if (!konfirmasi("Lanjutkan pembayaran? (y/n)   : ")) {
        printf("Pembayaran dibatalkan.\n");
        return;
    }

    uang = (long)bacaDouble("Uang diterima (Rp)          : ", 0, 1000000000);
    if (uang < riwayat[idx].totalBayar) {
        printf("[!] Uang kurang. Pembayaran gagal.\n");
        return;
    }

    kembalian = uang - riwayat[idx].totalBayar;
    riwayat[idx].lunas = 1;
    formatRupiah(kembalian, rp);
    printf("[OK] Tagihan %s lunas. Kembalian Rp %s. No. transaksi #%03d\n",
           NAMA_BULAN[bulan], rp, catatTransaksi());
}

/* Linear search: return indeks tagihan untuk bulan tertentu, atau -1 */
int cariBulan(const Tagihan arr[], int n, int bulan)
{
    int i;
    for (i = 0; i < n; i++) {
        if (arr[i].bulan == bulan) {
            return i;
        }
    }
    return -1;
}

/* Bubble sort (nested loop) berdasarkan nomor bulan */
void urutkanRiwayat(Tagihan arr[], int n)
{
    int i, j;
    Tagihan temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].bulan > arr[j + 1].bulan) {
                temp       = arr[j];
                arr[j]     = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

/* Kategori pemakaian: hemat / normal / boros */
const char *kategoriPemakaian(double nilai, double batasHemat, double batasBoros)
{
    if (nilai <= batasHemat) {
        return "Hemat";
    } else if (nilai <= batasBoros) {
        return "Normal";
    } else {
        return "Boros";
    }
}

/* Nomor transaksi otomatis naik: static menjaga nilai antar pemanggilan */
int catatTransaksi(void)
{
    static int totalTransaksi = 0;
    totalTransaksi++;
    return totalTransaksi;
}

/* ======================================================================
 *  REKURSIF & POINTER
 * ====================================================================== */

/* Jumlahkan totalBayar secara rekursif.
 * hanyaBelumLunas = 1 -> hanya tagihan yang belum lunas */
long totalRekursif(const Tagihan arr[], int n, int hanyaBelumLunas)
{
    long nilai;

    if (n <= 0) {                                   /* base case */
        return 0;
    }
    nilai = (!hanyaBelumLunas || !arr[n - 1].lunas) ? arr[n - 1].totalBayar : 0;
    return nilai + totalRekursif(arr, n - 1, hanyaBelumLunas);   /* recursive case */
}

/* Format angka dengan titik ribuan secara rekursif: 1234567 -> "1.234.567" */
void formatRupiah(long n, char *hasil)
{
    if (n < 1000) {                                 /* base case */
        sprintf(hasil, "%ld", n);
        return;
    }
    formatRupiah(n / 1000, hasil);                  /* proses bagian depan dulu */
    sprintf(hasil + strlen(hasil), ".%03ld", n % 1000);
}

/* Return pointer ke tagihan dengan total tertinggi (aritmetika pointer) */
const Tagihan *cariTertinggi(const Tagihan *arr, int n)
{
    const Tagihan *maks = arr;
    const Tagihan *p;

    for (p = arr + 1; p < arr + n; p++) {
        if (p->totalBayar > maks->totalBayar) {
            maks = p;
        }
    }
    return maks;
}

/* Return pointer ke tagihan dengan total terendah */
const Tagihan *cariTerendah(const Tagihan *arr, int n)
{
    const Tagihan *min = arr;
    const Tagihan *p;

    for (p = arr + 1; p < arr + n; p++) {
        if (p->totalBayar < min->totalBayar) {
            min = p;
        }
    }
    return min;
}

/* Tukar dua nilai lewat pointer (call by reference) */
void tukar(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Demo variabel, alamat memori, pointer, dan array */
void infoMemori(const Tagihan riwayat[])
{
    int jumlahPenghuni = 4;
    int a = 10, b = 20;
    double tarifAir = 4500.0;
    char huruf = 'A';
    int *ptrPenghuni = &jumlahPenghuni;

    printf("\n========== VARIABEL & ALAMAT MEMORI ==========\n");
    printf("%-16s %-10s %-20s %s\n", "Variabel", "Nilai", "Alamat", "Ukuran(byte)");
    printf("%-16s %-10d %-20p %lu\n", "jumlahPenghuni", jumlahPenghuni,
           (void *)&jumlahPenghuni, (unsigned long)sizeof(jumlahPenghuni));
    printf("%-16s %-10.1f %-20p %lu\n", "tarifAir", tarifAir,
           (void *)&tarifAir, (unsigned long)sizeof(tarifAir));
    printf("%-16s %-10c %-20p %lu\n", "huruf", huruf,
           (void *)&huruf, (unsigned long)sizeof(huruf));
    printf("%-16s %-10d %-20p %lu\n", "jumlahTagihan", jumlahTagihan,
           (void *)&jumlahTagihan, (unsigned long)sizeof(jumlahTagihan));

    printf("\n[Pointer]\n");
    printf("ptrPenghuni menyimpan alamat %p, isi *ptrPenghuni = %d\n",
           (void *)ptrPenghuni, *ptrPenghuni);
    *ptrPenghuni = 5;                               /* ubah nilai lewat pointer */
    printf("Setelah *ptrPenghuni = 5, jumlahPenghuni = %d\n", jumlahPenghuni);

    printf("\n[Call by reference] sebelum: a=%d b=%d\n", a, b);
    tukar(&a, &b);
    printf("                    sesudah: a=%d b=%d\n", a, b);

    printf("\n[Array berurutan di memori]\n");
    printf("&riwayat[0] = %p\n&riwayat[1] = %p\n",
           (void *)&riwayat[0], (void *)&riwayat[1]);
    printf("Selisih = %ld byte (sizeof(Tagihan) = %lu byte)\n",
           (long)((const char *)&riwayat[1] - (const char *)&riwayat[0]),
           (unsigned long)sizeof(Tagihan));
    printf("==============================================\n");
}