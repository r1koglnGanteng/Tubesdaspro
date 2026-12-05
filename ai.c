#include <stdio.h>
#include <string.h>

// 1. STRUCT (2 Struct terpisah agar mudah dibaca)
struct Tarif {
    float listrik; // Rp 1.500 / kWh
    float air;     // Rp 4.500 / m3
    float wifi;    // Rp 240.000 / bulan
};

struct Tagihan {
    int id;
    char nama[30];
    float kwh;
    float air;
    int pakaiWifi; // 1 = Ya, 0 = Tidak
    float total;
    char status[15]; // "BELUM" atau "LUNAS"
};

// Deklarasi 5 Fungsi
void inputData(struct Tagihan data[], int *jumlah, struct Tarif t);
float hitungBiaya(float kwh, float air, int wifi, struct Tarif t);
void tampilData(struct Tagihan data[], int jumlah);
void bayarTagihan(struct Tagihan *ptrTagihan);
float totalRekursif(struct Tagihan data[], int n);

int main() {
    // 2. STORAGE CLASS ('auto' adalah variabel lokal biasa)
    auto struct Tarif tarifDasar = {1500.0, 4500.0, 240000.0};
    
    // 3. ARRAY OF STRUCT (Menampung maksimal 20 tagihan)
    struct Tagihan daftar[20]; 
    int jumlahData = 0;
    int pilihan, cariId;

    // 4. LOOPS (do-while untuk mengulang menu)
    do {
        printf("\n=== SISTEM TAGIHAN RUMAH TANGGA ===\n");
        printf("1. Tambah Tagihan\n");
        printf("2. Lihat Semua Tagihan\n");
        printf("3. Lunasi Tagihan (Pointer)\n");
        printf("4. Total Semua Tagihan (Rekursif)\n");
        printf("5. Keluar\n");
        printf("Pilih (1-5): ");
        scanf("%d", &pilihan); // 5. BASIC I/O

        // 6. DECISIONS (switch-case untuk menu)
        switch (pilihan) {
            case 1:
                inputData(daftar, &jumlahData, tarifDasar);
                break;
            case 2:
                tampilData(daftar, jumlahData);
                break;
            case 3:
                printf("Masukkan ID yang dibayar: ");
                scanf("%d", &cariId);
                for (int i = 0; i < jumlahData; i++) {
                    if (daftar[i].id == cariId) {
                        // Mengirim alamat memori (&) ke fungsi pointer
                        bayarTagihan(&daftar[i]); 
                    }
                }
                break;
            case 4:
                printf("Total Seluruh Tagihan = Rp %.0f\n", totalRekursif(daftar, jumlahData));
                break;
            case 5:
                printf("Program selesai.\n");
                break;
            default:
                printf("Pilihan salah!\n");
        }
    } while (pilihan != 5);

    return 0;
}

// FUNGSI 1: Input Data (Menggunakan Storage Class 'static' & String)
void inputData(struct Tagihan data[], int *jumlah, struct Tarif t) {
    // STORAGE CLASS 'static': Nilai nomorId tidak reset meski fungsi selesai
    static int nomorId = 101; 
    int idx = *jumlah;

    data[idx].id = nomorId++;
    printf("\n--- Input Data (ID: %d) ---\n", data[idx].id);
    printf("Nama (1 kata)       : ");
    scanf("%s", data[idx].nama);
    printf("Listrik (kWh)       : ");
    scanf("%f", &data[idx].kwh);
    printf("Air PDAM (m3)       : ");
    scanf("%f", &data[idx].air);
    printf("WiFi 75Mbps (1=Ya, 0=Tidak): ");
    scanf("%d", &data[idx].pakaiWifi);

    // Memanggil fungsi hitung
    data[idx].total = hitungBiaya(data[idx].kwh, data[idx].air, data[idx].pakaiWifi, t);
    
    // 7. STRING: Mengisi teks awal dengan strcpy
    strcpy(data[idx].status, "BELUM");

    // 8. VARIABLE & MEMORY ADDRESS: Menampilkan lokasi RAM data disimpan
    printf("Tersimpan! Total = Rp %.0f (Alamat Memori: %p)\n", data[idx].total, (void*)&data[idx]);
    
    (*jumlah)++; // Menambah jumlah data lewat pointer
}

// FUNGSI 2: Operator & Expressions + Decisions (if-else)
float hitungBiaya(float kwh, float air, int wifi, struct Tarif t) {
    float total = (kwh * t.listrik) + (air * t.air);
    
    if (wifi == 1) {
        total = total + t.wifi;
    }
    return total;
}

// FUNGSI 3: Menampilkan Array dengan Loop 'for'
void tampilData(struct Tagihan data[], int jumlah) {
    printf("\n--- DAFTAR TAGIHAN ---\n");
    for (int i = 0; i < jumlah; i++) {
        printf("ID: %d | Nama: %s | Total: Rp %.0f | Status: %s\n", 
               data[i].id, data[i].nama, data[i].total, data[i].status);
    }
}

// FUNGSI 4: POINTER (Mengubah isi struct langsung lewat alamat memori)
void bayarTagihan(struct Tagihan *ptrTagihan) {
    // Menggunakan tanda panah (->) karena ptrTagihan adalah pointer
    strcpy(ptrTagihan->status, "LUNAS");
    printf("Tagihan ID %d atas nama %s berhasil dilunasi!\n", ptrTagihan->id, ptrTagihan->nama);
}

// FUNGSI 5: RECURSIVE FUNCTION (Menjumlahkan total dari belakang ke depan)
float totalRekursif(struct Tagihan data[], int n) {
    if (n == 0) {
        return 0; // Syarat berhenti (Base Case)
    }
    return data[n - 1].total + totalRekursif(data, n - 1);
}