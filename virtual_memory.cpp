#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

// Membaca reference string
vector<int> inputReference() {
    int jumlah, nilai;
    vector<int> pages;

    cout << "Jumlah page reference (1-100): ";
    cin >> jumlah;

    if (jumlah < 1 || jumlah > 100) {
        cout << "Jumlah reference tidak valid!\n";
        return {};
    }

    cout << "Masukkan reference string:\n";

    for (int i = 0; i < jumlah; i++) {
        cin >> nilai;

        if (nilai < 0) {
            cout << "Nomor page tidak boleh negatif!\n";
            return {};
        }

        pages.push_back(nilai);
    }

    return pages;
}

// 1. PAGING
void pagingSimulation() {
    int logical, pageSize, frameCount;

    cout << "\n========== PAGING ==========\n";

    cout << "Masukkan logical address: ";
    cin >> logical;

    cout << "Masukkan ukuran page: ";
    cin >> pageSize;

    cout << "Masukkan jumlah frame: ";
    cin >> frameCount;

    if (logical < 0 || pageSize <= 0 || frameCount <= 0) {
        cout << "Input tidak valid!\n";
        return;
    }

    int pageNumber = logical / pageSize;
    int offset = logical % pageSize;

    cout << "\nPage Number: " << pageNumber << endl;
    cout << "Offset: " << offset << endl;

    vector<int> pageTable(pageNumber + 1, -1);

    cout << "\nMasukkan frame untuk setiap page dari 0 sampai "
         << pageNumber << ":\n";

    for (int i = 0; i <= pageNumber; i++) {
        cout << "Page " << i << ": ";
        cin >> pageTable[i];

        if (pageTable[i] < 0 || pageTable[i] >= frameCount) {
            cout << "Nomor frame tidak valid!\n";
            return;
        }
    }

    int physical = pageTable[pageNumber] * pageSize + offset;

    cout << "\n========== HASIL PAGING ==========\n";
    cout << "Page Number: " << pageNumber << endl;
    cout << "Offset: " << offset << endl;
    cout << "Frame Number: " << pageTable[pageNumber] << endl;
    cout << "Physical Address: " << physical << endl;
}

// 2. SEGMENTATION
void segmentationSimulation() {
    int jumlah, segment, offset;

    cout << "\n========== SEGMENTATION ==========\n";

    cout << "Jumlah segment (1-20): ";
    cin >> jumlah;

    if (jumlah < 1 || jumlah > 20) {
        cout << "Jumlah segment tidak valid!\n";
        return;
    }

    vector<int> base(jumlah), limit(jumlah);

    cout << "\nMasukkan Base dan Limit setiap segment:\n";

    for (int i = 0; i < jumlah; i++) {
        cout << "Segment " << i << endl;

        cout << "Base: ";
        cin >> base[i];

        cout << "Limit: ";
        cin >> limit[i];

        if (base[i] < 0 || limit[i] <= 0) {
            cout << "Data segment tidak valid!\n";
            return;
        }
    }

    cout << "\nMasukkan nomor segment: ";
    cin >> segment;

    cout << "Masukkan offset: ";
    cin >> offset;

    if (segment < 0 || segment >= jumlah || offset < 0) {
        cout << "Alamat tidak valid!\n";
        return;
    }

    cout << "\n========== HASIL SEGMENTATION ==========\n";

    if (offset >= limit[segment]) {
        cout << "INVALID ADDRESS\n";
        cout << "Offset melebihi limit segment.\n";
    } else {
        cout << "VALID ADDRESS\n";
        cout << "Physical Address: "
             << base[segment] + offset << endl;
    }
}

// 3. DEMAND PAGING
void demandPaging() {
    cout << "\n========== DEMAND PAGING ==========\n";

    vector<int> pages = inputReference();

    if (pages.empty())
        return;

    int frameCount;

    cout << "Jumlah frame tersedia: ";
    cin >> frameCount;

    if (frameCount < 1 || frameCount > 50) {
        cout << "Jumlah frame tidak valid!\n";
        return;
    }

    vector<int> frames;
    int pageFault = 0;
    int pageHit = 0;
    int fifoIndex = 0;

    cout << "\nProses Demand Paging:\n";

    for (int page : pages) {
        auto it = find(frames.begin(), frames.end(), page);

        if (it != frames.end()) {
            pageHit++;
            cout << "Page " << page << ": PAGE HIT";
        } else {
            pageFault++;

            cout << "Page " << page << ": PAGE FAULT";

            if ((int)frames.size() < frameCount) {
                frames.push_back(page);
                cout << " | Memuat page ke frame kosong";
            } else {
                int victim = frames[fifoIndex];

                frames[fifoIndex] = page;
                fifoIndex = (fifoIndex + 1) % frameCount;

                cout << " | Mengganti page " << victim;
            }
        }

        cout << "\nFrame: ";

        for (int p : frames)
            cout << p << " ";

        cout << endl;
    }

    cout << "\n========== HASIL DEMAND PAGING ==========\n";
    cout << "Total Page Fault: " << pageFault << endl;
    cout << "Total Page Hit: " << pageHit << endl;
}

// 4. PAGE REPLACEMENT
void pageReplacement(int algoritma, const vector<int>& pages,
                     int frameCount) {

    vector<int> frames;
    vector<int> lastUsed;

    int faults = 0;
    int hits = 0;

    // Menyimpan posisi penggantian FIFO
    int fifoIndex = 0;

    cout << "\n========== PROSES SIMULASI ==========\n";

    for (int i = 0; i < (int)pages.size(); i++) {
        int page = pages[i];

        auto it = find(frames.begin(), frames.end(), page);

        if (it != frames.end()) {
            hits++;

            int index = it - frames.begin();

            cout << "Page " << page << ": HIT";

            // Memperbarui waktu akses terakhir untuk LRU
            lastUsed[index] = i;
        } else {
            faults++;

            cout << "Page " << page << ": FAULT";

            // Jika masih ada frame kosong
            if ((int)frames.size() < frameCount) {
                frames.push_back(page);
                lastUsed.push_back(i);
            } else {
                int victim = 0;

                // FIFO: mengganti page yang paling dahulu masuk
                if (algoritma == 1) {
                    victim = fifoIndex;

                    fifoIndex = (fifoIndex + 1) % frameCount;
                }

                // OPTIMAL: mengganti page yang paling lama
                // tidak digunakan lagi pada masa mendatang
                else if (algoritma == 2) {
                    int nextFarthest = -1;

                    for (int j = 0; j < (int)frames.size(); j++) {
                        int nextUse = pages.size() + 1;

                        for (int k = i + 1;
                             k < (int)pages.size(); k++) {

                            if (pages[k] == frames[j]) {
                                nextUse = k;
                                break;
                            }
                        }

                        if (nextUse > nextFarthest) {
                            nextFarthest = nextUse;
                            victim = j;
                        }
                    }
                }

                // LRU: mengganti page yang paling lama
                // tidak digunakan pada masa lalu
                else if (algoritma == 3) {
                    victim = min_element(
                        lastUsed.begin(),
                        lastUsed.end()
                    ) - lastUsed.begin();
                }

                cout << " | Mengganti page " << frames[victim];

                frames[victim] = page;
                lastUsed[victim] = i;
            }
        }

        cout << " | Frame: ";

        for (int p : frames)
            cout << p << " ";

        cout << endl;
    }

    cout << "\nTotal Page Fault: " << faults << endl;
    cout << "Total Page Hit: " << hits << endl;
}

// MENU PAGE REPLACEMENT
void pageReplacementMenu() {
    cout << "\n========== PAGE REPLACEMENT ==========\n";

    vector<int> pages = inputReference();

    if (pages.empty())
        return;

    int frameCount;

    cout << "Jumlah frame: ";
    cin >> frameCount;

    if (frameCount < 1 || frameCount > 50) {
        cout << "Jumlah frame tidak valid!\n";
        return;
    }

    int pilihan;

    cout << "\nPilih Algoritma:\n";
    cout << "1. FIFO\n";
    cout << "2. Optimal\n";
    cout << "3. LRU\n";
    cout << "4. Bandingkan Semua\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    if (pilihan < 1 || pilihan > 4) {
        cout << "Pilihan tidak tersedia!\n";
        return;
    }

    if (pilihan == 1 || pilihan == 4) {
        cout << "\n========== FIFO ==========\n";
        pageReplacement(1, pages, frameCount);
    }

    if (pilihan == 2 || pilihan == 4) {
        cout << "\n========== OPTIMAL ==========\n";
        pageReplacement(2, pages, frameCount);
    }

    if (pilihan == 3 || pilihan == 4) {
        cout << "\n========== LRU ==========\n";
        pageReplacement(3, pages, frameCount);
    }
}

// 5. THRASHING
void thrashingSimulation() {
    int jumlahFrame, jumlahPageFault, jumlahReference;

    cout << "\n========== THRASHING ==========\n";

    cout << "Jumlah frame tersedia: ";
    cin >> jumlahFrame;

    cout << "Jumlah page reference: ";
    cin >> jumlahReference;

    cout << "Jumlah page fault: ";
    cin >> jumlahPageFault;

    if (jumlahFrame <= 0 ||
        jumlahReference <= 0 ||
        jumlahPageFault < 0 ||
        jumlahPageFault > jumlahReference) {

        cout << "Input tidak valid!\n";
        return;
    }

    double faultRate =
        (double)jumlahPageFault / jumlahReference * 100;

    cout << "\n========== ANALISIS THRASHING ==========\n";

    cout << "Jumlah Frame: " << jumlahFrame << endl;
    cout << "Jumlah Reference: " << jumlahReference << endl;
    cout << "Jumlah Page Fault: " << jumlahPageFault << endl;
    cout << "Page Fault Rate: " << faultRate << "%\n";

    // Batas 50% hanya digunakan sebagai indikator simulasi,
    // bukan standar mutlak penentuan thrashing.
    if (faultRate >= 50) {
        cout << "\nIndikasi: PAGE FAULT TINGGI\n";
        cout << "Terdapat indikasi kondisi thrashing.\n";
        cout << "Proses membutuhkan lebih banyak aktivitas paging.\n";
    } else {
        cout << "\nIndikasi: PAGE FAULT RELATIF RENDAH\n";
        cout << "Belum terdapat indikasi thrashing berdasarkan simulasi ini.\n";
    }
}

// MENU UTAMA VIRTUAL MEMORY
void virtualMemoryMenu() {
    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "      VIRTUAL MEMORY MANAGEMENT\n";
        cout << "====================================\n";
        cout << "1. Paging\n";
        cout << "2. Segmentation\n";
        cout << "3. Demand Paging\n";
        cout << "4. Page Replacement\n";
        cout << "5. Thrashing\n";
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
                pagingSimulation();
                break;

            case 2:
                segmentationSimulation();
                break;

            case 3:
                demandPaging();
                break;

            case 4:
                pageReplacementMenu();
                break;

            case 5:
                thrashingSimulation();
                break;

            case 0:
                cout << "Kembali ke menu utama...\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}