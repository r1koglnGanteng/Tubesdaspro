/*  
    SIMANTARA - Sistem Manajemen Tagihan Rumah Tangga
    Dibuat oleh: Kelompok 3
    Anggota:
    1. 261402138 - Sabam Andriko Jeremi Nainggolan
    2. 261402065 - Christoper Boga Jr Bangun
    3. 261402132 - M Alwi Rizky Thoha Sirait

    Pembagian Tugas : 
    1. Sabam Andriko Jeremi Nainggolan
    Membuat sistem input, pengelolaan, dan pencarian data pelanggan
       - Membuat fungsi bersihkanBuffer().
       - Membuat fungsi bacaInt().
       - Membuat fungsi bacaDoubleNonNegatif().
       - Membuat fungsi bacaString().
       - Membuat fungsi cariPelanggan().
       - Membuat fungsi tambahPelanggan().

    2. Christoper Boga Jr Bangun
    Membuat sistem pembuatan tagihan dan perhitungan biaya layanan listrik, air, dan internet.
       - Membuat struct Pelanggan. 
       - Membuat struct Tagihan.
       - Menentukan tarif listrik, air, dan internet.
       - Membuat fungsi cariTagihan().
       - Membuat fungsi buatTagihan().
       - Membuat fungsi tampilkanTagihan().

    3. M Alwi Rizky Thoha Sirait
    Membuat sistem pembayaran, rekapitulasi, dan membuat flowchart program.
       - Membuat fungsi tampilkanSemuaTagihan().
       - Membuat fungsi cariDanTampilkanTagihan().
       - Membuat fungsi tandaiLunas().
       - Membuat fungsi totalTagihanRekursif().
       - Membuat fungsi tampilkanRekap().
       - Membuat fungsi main().
*/

#include <stdio.h>
#include <string.h>

#define MAX_DATA 100

// Tarif layanan
const double TARIF_LISTRIK = 1500;
const double TARIF_AIR = 4500;
const double TARIF_INTERNET = 240000;

// Variabel global
int jumlahTransaksi = 0;

// Struct data pelanggan
typedef struct {
    int idPelanggan;
    char nama[50];
    char alamat[100];
} Pelanggan;

// Struct data tagihan
typedef struct {
    int idTagihan;
    int idPelanggan;
    char periode[20];

    double pemakaianListrik;
    double pemakaianAir;

    double biayaListrik;
    double biayaAir;
    double biayaInternet;
    double totalTagihan;

    int statusBayar;
} Tagihan;


// Membersihkan sisa input
void bersihkanBuffer() {
    int karakter;
    while ((karakter = getchar()) != '\n' &&
            karakter != EOF) {
    }
}


// Fungsi untuk membaca bilangan bulat
int bacaInt(const char pesan[]) {
    int nilai;

    while (1) {
        printf("%s", pesan);

        if (scanf("%d", &nilai) == 1) {
            bersihkanBuffer();
            return nilai;
        }

        printf("Tolong input angka!\n");
        bersihkanBuffer();
    }
}


// Fungsi untuk membaca bilangan desimal nonnegatif
double bacaDoubleNonNegatif(const char pesan[]) {
    double nilai;

    while (1) {
        printf("%s", pesan);

        if (scanf("%lf", &nilai) == 1) {
            bersihkanBuffer();

            if (nilai >= 0) {
                return nilai;
            }
        } else {
            bersihkanBuffer();
        }

        printf("Masukkan angka yang valid dan tidak negatif!\n");
    }
}


// Fungsi untuk membaca string
void bacaString(const char pesan[], char tujuan[], int ukuran) {
    printf("%s", pesan);

    if (fgets(tujuan, ukuran, stdin) != NULL) {
        size_t panjang = strcspn(tujuan, "\n");

        if (tujuan[panjang] == '\n') {
            tujuan[panjang] = '\0';
        } else {
            bersihkanBuffer();
        }
    } else {
        tujuan[0] = '\0';
    }
}


// Mencari pelanggan berdasarkan ID nya
Pelanggan *cariPelanggan(
    Pelanggan daftar[], int jumlah, int id
) {
    register int i;

    for (i = 0; i < jumlah; i++) {
        if (daftar[i].idPelanggan == id) {
            return &daftar[i];
        }
    }

    return NULL;
}


// Mencari tagihan berdasarkan ID nya
Tagihan *cariTagihan(
    Tagihan daftar[], int jumlah, int id
) {
    register int i;

    for (i = 0; i < jumlah; i++) {
        if (daftar[i].idTagihan == id) {
            return &daftar[i];
        }
    }

    return NULL;
}


// Menambahkan pelanggan baru
void tambahPelanggan(
    Pelanggan daftar[], int *jumlah
) {
    if (*jumlah >= MAX_DATA) {
        printf("\nData pelanggan sudah penuh!!!\n");
        return;
    }

    // Menyimpan nilai antar pemanggilan fungsi
    static int jumlahPelangganDibuat = 0;

    // Merupakan penyimpanan lokal otomatis
    auto int idBaru = *jumlah + 1;

    // Pointer yang menunjuk data pelanggan berikutnya
    Pelanggan *p = &daftar[*jumlah];

    p->idPelanggan = idBaru;

    printf("\n=== TAMBAH PELANGGAN ===\n");

    bacaString("Masukkan nama: ", p->nama, sizeof(p->nama));
    bacaString("Masukkan alamat: ", p->alamat, sizeof(p->alamat));

    (*jumlah)++;
    jumlahPelangganDibuat++;

    printf("\nPelanggan berhasil ditambahkan!\n");
    printf("ID Pelanggan       : %d\n", idBaru);
    printf("Total pendaftaran  : %d\n", jumlahPelangganDibuat);
}


// Membuat tagihan pelanggan
void buatTagihan(
    Pelanggan pelanggan[], int jumlahPelanggan,
    Tagihan tagihan[], int *jumlahTagihan
) {
    if (*jumlahTagihan >= MAX_DATA) {
        printf("\nData tagihan sudah penuh!\n");
        return;
    }

    int id;
    int i;

    printf("\n=== BUAT TAGIHAN ===\n");

    id = bacaInt("Masukkan ID pelanggan: ");

    Pelanggan *p = cariPelanggan(
        pelanggan, jumlahPelanggan, id
    );

    if (p == NULL) {
        printf("Pelanggan tidak ditemukan!\n");
        return;
    }

    // Pointer yang menunjuk tempat penyimpanan tagihan
    Tagihan *t = &tagihan[*jumlahTagihan];

    t->idPelanggan = id;

    bacaString(
        "Masukkan periode (contoh: Agustus 1945): ",
        t->periode,
        sizeof(t->periode)
    );

    // Mencegah ada tagihan ganda pada periode yang sama
    for (i = 0; i < *jumlahTagihan; i++) {
        if (tagihan[i].idPelanggan == id &&
            strcmp(tagihan[i].periode, t->periode) == 0) {

            printf("Tagihan periode tersebut sudah ada!\n");
            return;
        }
    }

    t->idTagihan = *jumlahTagihan + 1;

    t->pemakaianListrik = bacaDoubleNonNegatif(
        "Pemakaian listrik (kWh): "
    );

    t->pemakaianAir = bacaDoubleNonNegatif(
        "Pemakaian air (m3): "
    );

    // Menghitung biaya masing-masing layanan
    t->biayaListrik =
        t->pemakaianListrik * TARIF_LISTRIK;

    t->biayaAir =
        t->pemakaianAir * TARIF_AIR;

    t->biayaInternet = TARIF_INTERNET;

    t->totalTagihan =
        t->biayaListrik +
        t->biayaAir +
        t->biayaInternet;

    t->statusBayar = 0;

    (*jumlahTagihan)++;

    // Mengakses variabel global dari fungsi
    extern int jumlahTransaksi;
    jumlahTransaksi++;

    printf("\nTagihan berhasil dibuat!\n");
    printf("ID Tagihan: %d\n", t->idTagihan);
}


// Menampilkan rincian satu tagihan
void tampilkanTagihan(
    Tagihan *t, Pelanggan pelanggan[], int jumlahPelanggan
) {
    Pelanggan *p = cariPelanggan(
        pelanggan, jumlahPelanggan, t->idPelanggan
    );

    if (p == NULL) {
        printf("Data pelanggan tidak ditemukan!\n");
        return;
    }

    printf("\n====================================\n");
    printf("         RINCIAN TAGIHAN\n");
    printf("====================================\n");

    printf("ID Tagihan       : %d\n", t->idTagihan);
    printf("ID Pelanggan     : %d\n", t->idPelanggan);
    printf("Nama             : %s\n", p->nama);
    printf("Alamat           : %s\n", p->alamat);
    printf("Periode          : %s\n", t->periode);

    printf("------------------------------------\n");

    printf("Listrik (%.2f kWh): Rp%.0f\n",
        t->pemakaianListrik, t->biayaListrik);

    printf("Air (%.2f m3)     : Rp%.0f\n",
        t->pemakaianAir, t->biayaAir);

    printf("Internet          : Rp%.0f\n",
        t->biayaInternet);

    printf("------------------------------------\n");

    printf("TOTAL TAGIHAN     : Rp%.0f\n",
        t->totalTagihan);

    printf("STATUS            : %s\n",
        t->statusBayar ? "LUNAS" : "BELUM LUNAS");

    printf("====================================\n");
}


// Menampilkan seluruh tagihan
void tampilkanSemuaTagihan(
    Tagihan tagihan[], int jumlahTagihan,
    Pelanggan pelanggan[], int jumlahPelanggan
) {
    if (jumlahTagihan == 0) {
        printf("\nBelum ada tagihan!\n");
        return;
    }

    int i;

    for (i = 0; i < jumlahTagihan; i++) {
        tampilkanTagihan(
            &tagihan[i], pelanggan, jumlahPelanggan
        );
    }
}


// Mencari dan menampilkan tagihan
void cariDanTampilkanTagihan(
    Tagihan tagihan[], int jumlahTagihan,
    Pelanggan pelanggan[], int jumlahPelanggan
) {
    int id = bacaInt("\nMasukkan ID tagihan: ");

    Tagihan *t = cariTagihan(tagihan, jumlahTagihan, id);

    if (t == NULL) {
        printf("Tagihan tidak ditemukan!\n");
        return;
    }

    tampilkanTagihan(t, pelanggan, jumlahPelanggan);
}


// Mengubah status tagihan menjadi lunas
void tandaiLunas(Tagihan tagihan[], int jumlahTagihan) {
    int id = bacaInt("\nMasukkan ID tagihan: ");

    Tagihan *t = cariTagihan(tagihan, jumlahTagihan, id);

    if (t == NULL) {
        printf("Tagihan tidak ditemukan!\n");
    } else if (t->statusBayar == 1) {
        printf("Tagihan sudah lunas!\n");
    } else {
        t->statusBayar = 1;
        printf("Pembayaran berhasil!\n");
        printf("Status tagihan sekarang: LUNAS\n");
    }
}


// Fungsi rekursif untuk menghitung seluruh tagihan
double totalTagihanRekursif(
    const Tagihan daftar[], int jumlah
) {
    if (jumlah <= 0) {
        return 0;
    }

    // Menjumlahkan tagihan terakhir dan sebelumnya
    return daftar[jumlah - 1].totalTagihan +
        totalTagihanRekursif(daftar, jumlah - 1);
}


// Menampilkan rekapitulasi
void tampilkanRekap(
    Tagihan tagihan[], int jumlahTagihan,
    int jumlahPelanggan
) {
    int lunas = 0;
    int belumLunas = 0;

    register int i;

    for (i = 0; i < jumlahTagihan; i++) {
        if (tagihan[i].statusBayar == 1) {
            lunas++;
        } else {
            belumLunas++;
        }
    }

    // Mengakses variabel global
    extern int jumlahTransaksi;

    printf("\n====================================\n");
    printf("       REKAPITULASI TAGIHAN\n");
    printf("====================================\n");

    printf("Jumlah pelanggan    : %d\n", jumlahPelanggan);
    printf("Jumlah tagihan      : %d\n", jumlahTagihan);
    printf("Transaksi dibuat    : %d\n", jumlahTransaksi);
    printf("Tagihan lunas       : %d\n", lunas);
    printf("Tagihan belum lunas : %d\n", belumLunas);

    printf("------------------------------------\n");

    printf("Total seluruh tagihan: Rp%.0f\n",
        totalTagihanRekursif(tagihan, jumlahTagihan));

    // Contoh penggunaan operator alamat memori
    printf("Alamat memori jumlahPelanggan: %p\n",
        (void *)&jumlahPelanggan);

    printf("====================================\n");
}


// Menu utama program
int main() {
    Pelanggan daftarPelanggan[MAX_DATA];
    Tagihan daftarTagihan[MAX_DATA];

    int jumlahPelanggan = 0;
    int jumlahTagihan = 0;
    int pilihan;

    do {
        printf("\n==================================================\n");
        printf(" SIMANTARA (Sistem Manajemen Tagihan Rumah Tangga)\n");
        printf("==================================================\n");

        printf("1. Tambah Data Pelanggan\n");
        printf("2. Buat Tagihan Bulanan\n");
        printf("3. Lihat Seluruh Tagihan\n");
        printf("4. Cari Tagihan\n");
        printf("5. Pembayaran Tagihan\n");
        printf("6. Rekapitulasi Tagihan\n");
        printf("7. Keluar\n");

        printf("==================================================\n");

        pilihan = bacaInt("Pilih menu: ");

        switch (pilihan) {
            case 1:
                tambahPelanggan(
                    daftarPelanggan, &jumlahPelanggan
                );
                break;

            case 2:
                buatTagihan(
                    daftarPelanggan, jumlahPelanggan,
                    daftarTagihan, &jumlahTagihan
                );
                break;

            case 3:
                tampilkanSemuaTagihan(
                    daftarTagihan, jumlahTagihan,
                    daftarPelanggan, jumlahPelanggan
                );
                break;

            case 4:
                cariDanTampilkanTagihan(
                    daftarTagihan, jumlahTagihan,
                    daftarPelanggan, jumlahPelanggan
                );
                break;

            case 5:
                tandaiLunas(daftarTagihan, jumlahTagihan);
                break;

            case 6:
                tampilkanRekap(
                    daftarTagihan, jumlahTagihan,
                    jumlahPelanggan
                );
                break;

            case 7:
                printf("\nTerima kasih sudah menggunakan layanan kami!\n");
                break;

            default:
                printf("\nPilihan tidak valid!\n");
        }

    } while (pilihan != 7);

    return 0;
}
