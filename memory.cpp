
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
using namespace std;

// ==================================================
// 1. LOGICAL TO PHYSICAL ADDRESS
// ==================================================

void addressTranslation() {
    int base, limit, logical;

    cout << "\n========== ADDRESS TRANSLATION ==========\n";

    cout << "Masukkan Base Register: ";
    cin >> base;

    cout << "Masukkan Limit Register: ";
    cin >> limit;

    cout << "Masukkan Logical Address: ";
    cin >> logical;

    if (base < 0 || limit <= 0 || logical < 0) {
        cout << "Input tidak valid!\n";
        return;
    }

    cout << "\n========== HASIL TRANSLASI ==========\n";
    cout << "Base Register  : " << base << endl;
    cout << "Limit Register : " << limit << endl;
    cout << "Logical Address: " << logical << endl;

    // Logical address harus lebih kecil dari limit.
    if (logical >= limit) {
        cout << "Status: INVALID ADDRESS\n";
        cout << "Logical address melewati batas limit.\n";
    } else {
        // Menghitung alamat fisik.
        int physical = base + logical;

        cout << "Status: VALID ADDRESS\n";
        cout << "Physical Address: " << physical << endl;
    }
}

// ==================================================
// 2. SWAPPING
// ==================================================

void swappingSimulation() {
    int jumlah;

    cout << "\n========== SWAPPING SIMULATION ==========\n";

    cout << "Jumlah proses (1-10): ";
    cin >> jumlah;

    if (jumlah < 1 || jumlah > 10) {
        cout << "Jumlah proses tidak valid!\n";
        return;
    }

    vector<int> proses(jumlah);

    // true = proses berada di memori.
    // false = proses berada di disk.
    vector<bool> diMemori(jumlah, true);

    cout << "\nMasukkan ukuran setiap proses (MB):\n";

    for (int i = 0; i < jumlah; i++) {
        cout << "P" << i + 1 << ": ";
        cin >> proses[i];

        if (proses[i] <= 0) {
            cout << "Ukuran proses harus lebih dari 0!\n";
            return;
        }
    }

    int pilihan, nomor;

    do {
        cout << "\n========== MENU SWAPPING ==========\n";
        cout << "1. Swap Out\n";
        cout << "2. Swap In\n";
        cout << "3. Lihat Status Proses\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";
        cin >> pilihan;

        if (pilihan == 1 || pilihan == 2) {
            cout << "Pilih nomor proses (1-" << jumlah << "): ";
            cin >> nomor;

            if (nomor < 1 || nomor > jumlah) {
                cout << "Nomor proses tidak valid!\n";
                continue;
            }

            int index = nomor - 1;

            if (pilihan == 1) {
                // Memindahkan proses dari memori ke disk.
                if (!diMemori[index]) {
                    cout << "Proses sudah berada di disk.\n";
                } else {
                    diMemori[index] = false;

                    cout << "P" << nomor
                         << " berhasil di-swap out.\n";

                    cout << "Memori dibebaskan: "
                         << proses[index] << " MB\n";
                }
            } else {
                // Mengembalikan proses dari disk ke memori.
                if (diMemori[index]) {
                    cout << "Proses sudah berada di memori.\n";
                } else {
                    diMemori[index] = true;

                    cout << "P" << nomor
                         << " berhasil di-swap in.\n";

                    cout << "Memori digunakan: "
                         << proses[index] << " MB\n";
                }
            }
        } else if (pilihan == 3) {
            // Menampilkan lokasi setiap proses.
            cout << "\nStatus Proses:\n";

            for (int i = 0; i < jumlah; i++) {
                cout << "P" << i + 1
                     << " | Ukuran: " << proses[i] << " MB"
                     << " | Status: "
                     << (diMemori[i] ? "Di Memori" : "Di Disk")
                     << endl;
            }
        } else if (pilihan != 0) {
            cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}

// ==================================================
// 3. CONTIGUOUS MEMORY ALLOCATION
// ==================================================

void memoryAllocation() {
    int jumlahBlok, jumlahProses;

    cout << "\n========== MEMORY ALLOCATION ==========\n";

    cout << "Jumlah blok memori (1-20): ";
    cin >> jumlahBlok;

    if (jumlahBlok < 1 || jumlahBlok > 20) {
        cout << "Jumlah blok tidak valid!\n";
        return;
    }

    vector<int> ukuranBlok(jumlahBlok);

    cout << "\nMasukkan ukuran setiap blok (MB):\n";

    for (int i = 0; i < jumlahBlok; i++) {
        cout << "Blok " << i + 1 << ": ";
        cin >> ukuranBlok[i];

        if (ukuranBlok[i] <= 0) {
            cout << "Ukuran blok harus lebih dari 0!\n";
            return;
        }
    }

    cout << "\nJumlah proses (1-20): ";
    cin >> jumlahProses;

    if (jumlahProses < 1 || jumlahProses > 20) {
        cout << "Jumlah proses tidak valid!\n";
        return;
    }

    vector<int> proses(jumlahProses);

    cout << "\nMasukkan kebutuhan memori proses (MB):\n";

    for (int i = 0; i < jumlahProses; i++) {
        cout << "P" << i + 1 << ": ";
        cin >> proses[i];

        if (proses[i] <= 0) {
            cout << "Ukuran proses harus lebih dari 0!\n";
            return;
        }
    }

    int metode;

    cout << "\nPilih Algoritma Alokasi:\n";
    cout << "1. First Fit\n";
    cout << "2. Best Fit\n";
    cout << "3. Worst Fit\n";
    cout << "4. Bandingkan Semua Algoritma\n";
    cout << "Pilihan: ";
    cin >> metode;

    if (metode < 1 || metode > 4) {
        cout << "Pilihan tidak tersedia!\n";
        return;
    }

    // Fungsi untuk menjalankan algoritma alokasi.
    // 1 = First Fit, 2 = Best Fit, 3 = Worst Fit.
    auto simulasi = [&](int algoritma, string nama) {

        // Setiap algoritma dimulai dari kondisi memori yang sama.
        vector<int> sisa = ukuranBlok;

        // -1 berarti proses belum mendapatkan blok.
        vector<int> alokasi(jumlahProses, -1);

        // Mengalokasikan proses satu per satu.
        for (int i = 0; i < jumlahProses; i++) {
            int terpilih = -1;

            for (int j = 0; j < jumlahBlok; j++) {

                // Lewati blok yang tidak cukup besar.
                if (sisa[j] < proses[i])
                    continue;

                // FIRST FIT: memilih blok pertama yang cukup.
                if (algoritma == 1) {
                    terpilih = j;
                    break;
                }

                // Kandidat awal untuk Best Fit dan Worst Fit.
                if (terpilih == -1) {
                    terpilih = j;
                }
                // BEST FIT: memilih blok terkecil yang cukup.
                else if (algoritma == 2 &&
                         sisa[j] < sisa[terpilih]) {
                    terpilih = j;
                }
                // WORST FIT: memilih blok terbesar.
                else if (algoritma == 3 &&
                         sisa[j] > sisa[terpilih]) {
                    terpilih = j;
                }
            }

            // Mengurangi kapasitas blok setelah alokasi.
            if (terpilih != -1) {
                alokasi[i] = terpilih;
                sisa[terpilih] -= proses[i];
            }
        }

        // Menampilkan hasil alokasi.
        cout << "\n========== " << nama << " ==========\n";

        cout << left << setw(12) << "Proses"
             << setw(15) << "Ukuran"
             << setw(15) << "Blok"
             << "Status\n";

        for (int i = 0; i < jumlahProses; i++) {
            cout << left << setw(12)
                 << ("P" + to_string(i + 1))
                 << setw(15) << proses[i];

            if (alokasi[i] != -1) {
                cout << setw(15)
                     << ("Blok " + to_string(alokasi[i] + 1))
                     << "Berhasil\n";
            } else {
                cout << setw(15) << "-"
                     << "Tidak dialokasikan\n";
            }
        }

        // Menghitung total ruang kosong.
        int totalSisa = 0;
        int blokKosong = 0;
        int sisaTerbesar = 0;

        cout << "\nSisa setiap blok:\n";

        for (int i = 0; i < jumlahBlok; i++) {
            cout << "Blok " << i + 1
                 << ": " << sisa[i] << " MB\n";

            totalSisa += sisa[i];

            if (sisa[i] > 0) {
                blokKosong++;
                sisaTerbesar = max(sisaTerbesar, sisa[i]);
            }
        }

        cout << "Total memori bebas: "
             << totalSisa << " MB\n";

        cout << "Jumlah blok yang masih memiliki ruang: "
             << blokKosong << endl;

        cout << "Ruang kosong terbesar: "
             << sisaTerbesar << " MB\n";

        // Memeriksa indikasi fragmentasi eksternal.
        // Kondisi: proses gagal dialokasikan meskipun total
        // ruang kosong cukup, tetapi tidak ada satu blok
        // yang cukup besar untuk menampung proses tersebut.
        bool externalFragmentation = false;

        for (int i = 0; i < jumlahProses; i++) {
            if (alokasi[i] == -1 &&
                totalSisa >= proses[i] &&
                sisaTerbesar < proses[i]) {

                externalFragmentation = true;
                break;
            }
        }

        cout << "Fragmentasi eksternal: ";

        if (externalFragmentation) {
            cout << "Terindikasi\n";
        } else {
            cout << "Tidak terindikasi\n";
        }

        // Model alokasi ini membagi sisa ruang dalam blok
        // menjadi ruang bebas yang dapat digunakan kembali.
        // Karena itu fragmentasi internal diasumsikan 0 MB.
        cout << "Fragmentasi internal: 0 MB"
             << " (asumsi model alokasi)\n";
    };

    // Menjalankan algoritma sesuai pilihan.
    if (metode == 1 || metode == 4)
        simulasi(1, "FIRST FIT");

    if (metode == 2 || metode == 4)
        simulasi(2, "BEST FIT");

    if (metode == 3 || metode == 4)
        simulasi(3, "WORST FIT");
}

// ==================================================
// 4. MEMORY COMPACTION
// ==================================================

void memoryCompaction() {
    int jumlah;

    cout << "\n========== MEMORY COMPACTION ==========\n";

    cout << "Jumlah ruang memori (1-20): ";
    cin >> jumlah;

    if (jumlah < 1 || jumlah > 20) {
        cout << "Jumlah ruang tidak valid!\n";
        return;
    }

    vector<int> ruang(jumlah);

    int total = 0;

    cout << "\nMasukkan ukuran setiap ruang kosong (MB):\n";

    for (int i = 0; i < jumlah; i++) {
        cout << "Ruang " << i + 1 << ": ";
        cin >> ruang[i];

        if (ruang[i] < 0) {
            cout << "Ukuran tidak boleh negatif!\n";
            return;
        }

        // Menjumlahkan seluruh ruang kosong.
        total += ruang[i];
    }

    cout << "\n========== SEBELUM COMPACTION ==========\n";

    for (int i = 0; i < jumlah; i++) {
        cout << "Ruang " << i + 1
             << ": " << ruang[i] << " MB\n";
    }

    cout << "Total ruang kosong: " << total << " MB\n";

    // Simulasi penggabungan seluruh ruang kosong.
    cout << "\n========== SETELAH COMPACTION ==========\n";

    cout << "Ruang kosong digabung menjadi satu blok.\n";
    cout << "Ukuran blok kosong: " << total << " MB\n";

    cout << "\nCompaction selesai secara simulatif.\n";
}

// ==================================================
// MENU UTAMA MEMORY
// ==================================================

void memoryMenu() {
    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "       MAIN MEMORY MANAGEMENT\n";
        cout << "====================================\n";
        cout << "1. Address Translation\n";
        cout << "2. Swapping\n";
        cout << "3. Contiguous Memory Allocation\n";
        cout << "4. Memory Compaction\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "====================================\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Input harus berupa angka!\n";
            continue;
        }

        switch (pilihan) {
            case 1:
                addressTranslation();
                break;

            case 2:
                swappingSimulation();
                break;

            case 3:
                memoryAllocation();
                break;

            case 4:
                memoryCompaction();
                break;

            case 0:
                cout << "Kembali ke Menu Utama...\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}
