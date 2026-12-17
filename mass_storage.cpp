#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <limits>
#include <stdexcept>
#include <iomanip>

using namespace std;

int diskReadInt(string message, int minValue, int maxValue) {
    string token;
    while (true) {
        cout << message;
        if (!(cin >> token)) throw runtime_error("Input ditutup.");
        try {
            size_t end = 0;
            long long value = stoll(token, &end);
            if (end == token.size() && value >= minValue && value <= maxValue)
                return static_cast<int>(value);
        } catch (const exception&) {}
        cout << "Input tidak valid. Masukkan bilangan bulat " << minValue
             << " sampai " << maxValue << ".\n";
    }
}

void diskConcepts() {
    cout << "\n=== KONSEP MASS STORAGE ===\n";
    cout << "1. HDD (Hard Disk Drive)\n";
    cout << "   Menggunakan piringan magnetik untuk menyimpan data.\n\n";

    cout << "2. SSD (Solid State Drive)\n";
    cout << "   Menggunakan flash memory dan tidak memiliki komponen bergerak.\n\n";

    cout << "3. Track\n";
    cout << "   Jalur melingkar pada permukaan disk.\n\n";

    cout << "4. Sector\n";
    cout << "   Bagian kecil dari track untuk menyimpan data.\n\n";

    cout << "5. Cylinder\n";
    cout << "   Kumpulan track pada posisi yang sama di beberapa permukaan disk.\n";
}

long long diskPrintResult(
    string algorithm,
    int head,
    vector<int> sequence
) {
    long long totalMovement = 0;
    int current = head;

    cout << "\n=== HASIL " << algorithm << " ===\n";
    cout << "Posisi awal head: " << head << "\n";
    cout << "Urutan pergerakan:\n";

    for (int request : sequence) {
        int distance = abs(current - request);
        totalMovement += distance;

        cout << current << " -> " << request
             << " | Jarak: " << distance << "\n";

        current = request;
    }

    cout << "\nTotal pergerakan head: "
         << totalMovement << " cylinder\n";
    return totalMovement;
}

void diskFCFS(int head, vector<int> requests) {
    diskPrintResult("FCFS", head, requests);
}

void diskSSTF(int head, vector<int> requests) {
    vector<int> remaining = requests;
    vector<int> sequence;

    int current = head;

    while (!remaining.empty()) {
        int bestIndex = 0;
        int shortestDistance = abs(current - remaining[0]);

        for (int i = 1; i < (int)remaining.size(); i++) {
            int distance = abs(current - remaining[i]);

            if (distance < shortestDistance) {
                shortestDistance = distance;
                bestIndex = i;
            }
        }

        int selected = remaining[bestIndex];

        sequence.push_back(selected);
        current = selected;

        remaining.erase(remaining.begin() + bestIndex);
    }

    diskPrintResult("SSTF", head, sequence);
}

// Request di posisi awal selalu dilayani dahulu. Simulasi berhenti ketika
// request terakhir selesai; lompatan circular tetap dihitung sebagai gerakan.
vector<int> diskSweepSequence(int head, const vector<int>& requests,
                              int maxCylinder, int direction, int algorithm) {
    vector<int> lower, upper, sequence;
    for (int x : requests) {
        if (x == head) sequence.push_back(x);
        else if (x < head) lower.push_back(x);
        else upper.push_back(x);
    }
    sort(lower.begin(), lower.end());
    sort(upper.begin(), upper.end());
    if (direction == 2) {
        reverse(lower.begin(), lower.end());
        reverse(upper.begin(), upper.end());
    }
    const vector<int>& first = direction == 1 ? upper : lower;
    vector<int> second = direction == 1 ? lower : upper;
    sequence.insert(sequence.end(), first.begin(), first.end());
    if (!second.empty()) {
        bool circular = algorithm == 4 || algorithm == 6;
        if (algorithm == 3 || algorithm == 4) {
            int edge = direction == 1 ? maxCylinder : 0;
            if ((sequence.empty() ? head : sequence.back()) != edge)
                sequence.push_back(edge);
            if (circular) sequence.push_back(direction == 1 ? 0 : maxCylinder);
        }
        if (!circular) reverse(second.begin(), second.end());
        sequence.insert(sequence.end(), second.begin(), second.end());
    }
    return sequence;
}

void diskSCAN(int head, vector<int> requests, int maximum, int direction) {
    diskPrintResult("SCAN", head, diskSweepSequence(head, requests, maximum, direction, 3));
}
void diskCSCAN(int head, vector<int> requests, int maximum, int direction) {
    diskPrintResult("C-SCAN", head, diskSweepSequence(head, requests, maximum, direction, 4));
}
void diskLOOK(int head, vector<int> requests, int direction) {
    diskPrintResult("LOOK", head, diskSweepSequence(head, requests, 0, direction, 5));
}
void diskCLOOK(int head, vector<int> requests, int direction) {
    diskPrintResult("C-LOOK", head, diskSweepSequence(head, requests, 0, direction, 6));
}

vector<int> diskServiceSequence(int algorithm, int head, vector<int> requests,
                                int maximum, int direction) {
    if (algorithm == 1) return requests;
    if (algorithm >= 3) return diskSweepSequence(head, requests, maximum, direction, algorithm);
    vector<int> result;
    while (!requests.empty()) {
        auto nearest = min_element(requests.begin(), requests.end(), [head](int a, int b) {
            return abs(a - head) < abs(b - head);
        });
        head = *nearest;
        result.push_back(head);
        requests.erase(nearest);
    }
    return result;
}

void diskScheduling() {
    cout << "\n=== DISK SCHEDULING ===\n";
    cout << "1. FCFS\n";
    cout << "2. SSTF\n";
    cout << "3. SCAN\n";
    cout << "4. C-SCAN\n";
    cout << "5. LOOK\n";
    cout << "6. C-LOOK\n";

    cout << "7. Bandingkan semua (input sama)\n";
    int choice = diskReadInt("Pilih algoritma: ", 1, 7);

    int maxCylinder = diskReadInt(
        "Jumlah cylinder (contoh 200): ", 2, 100000
    ) - 1;

    int head = diskReadInt(
        "Posisi awal head: ", 0, maxCylinder
    );

    int count = diskReadInt(
        "Jumlah request: ", 1, 1000
    );

    vector<int> requests;

    cout << "Masukkan posisi request:\n";

    for (int i = 0; i < count; i++) {
        int value = diskReadInt(
            "Request " + to_string(i + 1) + ": ",
            0,
            maxCylinder
        );

        requests.push_back(value);
    }

    int direction = 1;

    if (choice >= 3) {
        cout << "\nArah pergerakan:\n";
        cout << "1. Ke cylinder lebih besar\n";
        cout << "2. Ke cylinder lebih kecil\n";

        direction = diskReadInt("Pilih arah: ", 1, 2);
    }

    const string names[] = {"", "FCFS", "SSTF", "SCAN", "C-SCAN", "LOOK", "C-LOOK"};
    cout << "Catatan: berhenti setelah request terakhir. Lompatan circular dihitung.\n";
    cout << "Batas disk pada SCAN/C-SCAN dapat muncul sebagai titik lintasan, bukan request.\n";
    if (choice <= 6) {
        diskPrintResult(names[choice], head,
            diskServiceSequence(choice, head, requests, maxCylinder, direction));
    } else {
        vector<long long> totals(7);
        for (int a = 1; a <= 6; ++a)
            totals[a] = diskPrintResult(names[a], head,
                diskServiceSequence(a, head, requests, maxCylinder, direction));
        cout << "\nRINGKASAN ANTREAN YANG SAMA\n";
        for (int a = 1; a <= 6; ++a)
            cout << left << setw(10) << names[a] << totals[a] << " cylinder\n";
        cout << "Hasil berbeda karena urutan layanan dan aturan arah berbeda.\n";
    }
}

void diskRaidLayout(int level, int disks) {
    cout << "\nIlustrasi 3 stripe/baris (D = data; P = parity):\n";
    for (int d = 0; d < disks; ++d) cout << setw(10) << ("Disk" + to_string(d));
    cout << '\n';
    int next = 0;
    for (int row = 0; row < 3; ++row) {
        int parity = disks - 1 - row % disks;
        for (int d = 0; d < disks; ++d) {
            string cell;
            if (level == 2) cell = "D" + to_string(row);
            else if (level == 4) cell = "D" + to_string(row * (disks / 2) + d / 2);
            else if (level == 3 && d == parity) cell = "P" + to_string(row);
            else cell = "D" + to_string(next++);
            cout << setw(10) << cell;
        }
        cout << '\n';
    }
    if (level == 1) cout << "RAID 0: data dibagi, tanpa toleransi kegagalan disk.\n";
    if (level == 2) cout << "RAID 1: semua disk mencerminkan data yang sama; satu salinan sehat cukup.\n";
    if (level == 3) cout << "RAID 5: parity tersebar, dapat menoleransi satu disk gagal.\n";
    if (level == 4) cout << "RAID 10: pasangan disk saling mirror; jangan sampai kedua disk satu pasangan gagal.\n";
    cout << "Label parity bersifat ilustratif, bukan perhitungan isi parity.\n";
}

void raidSimulation() {
    cout << "\n=== RAID SIMULATION ===\n";
    cout << "1. RAID 0 (Striping)\n";
    cout << "2. RAID 1 (Mirroring)\n";
    cout << "3. RAID 5 (Distributed Parity)\n";
    cout << "4. RAID 10 (Striping + Mirroring)\n";

    int choice = diskReadInt("Pilih RAID: ", 1, 4);

    int disks = diskReadInt(
        "Jumlah disk: ", 1, 100
    );

    int capacity = diskReadInt(
        "Kapasitas setiap disk (GB): ", 1, 1000000
    );

    cout << "\n=== HASIL SIMULASI RAID ===\n";

    switch (choice) {
        case 1:
            if (disks < 2) {
                cout << "RAID 0 membutuhkan minimal 2 disk.\n";
                return;
            }

            cout << "RAID 0: Striping\n";
            cout << "Kapasitas efektif: "
                 << (long long)disks * capacity << " GB\n";
            cout << "Redundansi: Tidak ada\n";
            break;

        case 2:
            if (disks < 2) {
                cout << "RAID 1 membutuhkan minimal 2 disk.\n";
                return;
            }

            cout << "RAID 1: Mirroring\n";
            cout << "Kapasitas efektif: "
                 << capacity << " GB\n";
            cout << "Data disalin pada setiap disk.\n";
            break;

        case 3:
            if (disks < 3) {
                cout << "RAID 5 membutuhkan minimal 3 disk.\n";
                return;
            }

            cout << "RAID 5: Distributed Parity\n";
            cout << "Kapasitas efektif: "
                 << (long long)(disks - 1) * capacity
                 << " GB\n";
            cout << "Menggunakan satu disk ekuivalen untuk parity.\n";
            break;

        case 4:
            if (disks < 4 || disks % 2 != 0) {
                cout << "RAID 10 membutuhkan minimal 4 disk "
                     << "dengan jumlah genap.\n";
                return;
            }

            cout << "RAID 10: Striping + Mirroring\n";
            cout << "Kapasitas efektif: "
                 << (long long)(disks / 2) * capacity
                 << " GB\n";
            cout << "Menggabungkan performa dan redundansi.\n";
            break;
    }

    diskRaidLayout(choice, disks);
    cout << "Catatan: Tidak mengubah disk fisik.\n";
}

void secondaryStorageConcepts() {
    cout << "\n=== SECONDARY STORAGE MANAGEMENT ===\n";

    cout << "\n1. Formatting\n";
    cout << "   Proses menyiapkan media penyimpanan "
         << "agar dapat digunakan.\n";

    cout << "\n2. Low-Level Formatting\n";
    cout << "   Pengaturan struktur dasar media penyimpanan.\n";

    cout << "\n3. High-Level Formatting\n";
    cout << "   Membuat struktur file system seperti FAT atau NTFS.\n";

    cout << "\n4. Boot Block\n";
    cout << "   Bagian penyimpanan yang berisi informasi "
         << "untuk proses booting.\n";

    cout << "\n5. Bad Blocks\n";
    cout << "   Bagian disk yang tidak dapat digunakan "
         << "secara normal.\n";

    cout << "\nSemua konsep ditampilkan secara simulasi.\n";
}

// ===================== MEMORY MANAGEMENT (simulasi) =====================
struct MemBlock { int start, size, pid; }; // pid 0 = hole (kosong)

vector<MemBlock> memBlocks;               // urut berdasarkan alamat
vector<pair<int, int>> memSwapped;        // {pid, ukuran} di backing store
int memNextPid = 1;

int memFind(int pid) {
    for (int i = 0; i < (int)memBlocks.size(); ++i)
        if (memBlocks[i].pid == pid) return i;
    return -1;
}

void memShow() {
    cout << "\nPETA MEMORI (KB)\n";
    for (const MemBlock& b : memBlocks)
        cout << "  " << b.start << " - " << b.start + b.size - 1 << " | "
             << (b.pid ? "P" + to_string(b.pid) : string("KOSONG"))
             << " | " << b.size << " KB\n";
    cout << "Backing store:";
    if (memSwapped.empty()) cout << " (kosong)";
    for (const auto& p : memSwapped) cout << " P" << p.first << "(" << p.second << " KB)";
    cout << "\n";
}

// Contiguous allocation: proses harus menempati satu hole yang utuh.
bool memPlace(int pid, int size) {
    int method = diskReadInt("1. First Fit  2. Best Fit  3. Worst Fit: ", 1, 3);
    int chosen = -1;
    for (int i = 0; i < (int)memBlocks.size(); ++i) {
        const MemBlock& b = memBlocks[i];
        if (b.pid != 0 || b.size < size) continue;
        if (chosen < 0 ||
            (method == 2 && b.size < memBlocks[chosen].size) ||
            (method == 3 && b.size > memBlocks[chosen].size))
            chosen = i;
    }
    if (chosen < 0) {
        int freeTotal = 0;
        for (const MemBlock& b : memBlocks)
            if (b.pid == 0) freeTotal += b.size;
        cout << "Alokasi gagal. Total kosong " << freeTotal << " KB.\n";
        if (freeTotal >= size)
            cout << "Terjadi fragmentasi eksternal, coba Memory Compaction.\n";
        return false;
    }
    MemBlock hole = memBlocks[chosen];
    memBlocks[chosen] = {hole.start, size, pid};
    if (hole.size > size)
        memBlocks.insert(memBlocks.begin() + chosen + 1,
                         {hole.start + size, hole.size - size, 0});
    cout << "P" << pid << " ditempatkan. Base = " << hole.start
         << " KB, Limit = " << size << " KB\n";
    return true;
}

// Bebaskan partisi lalu gabungkan hole yang bersebelahan.
void memFree(int index) {
    memBlocks[index].pid = 0;
    for (int i = 0; i + 1 < (int)memBlocks.size();) {
        if (memBlocks[i].pid == 0 && memBlocks[i + 1].pid == 0) {
            memBlocks[i].size += memBlocks[i + 1].size;
            memBlocks.erase(memBlocks.begin() + i + 1);
        } else ++i;
    }
}

int memAskProcess() {
    int pid = diskReadInt("Nomor proses (angka saja): ", 1, 1000000);
    int index = memFind(pid);
    if (index < 0) cout << "Proses tidak ada di memori utama.\n";
    return index;
}

void memTranslate() {
    int index = memAskProcess();
    if (index < 0) return;
    MemBlock b = memBlocks[index];
    int logical = diskReadInt("Alamat logis (KB): ", 0, 1000000);
    cout << "Base = " << b.start << ", Limit = " << b.size << "\n";
    if (logical < b.size)
        cout << "Valid: alamat fisik = " << b.start << " + " << logical
             << " = " << b.start + logical << " KB\n";
    else
        cout << "TRAP: alamat logis >= limit (addressing error).\n";
}

void memSwapOut() {
    int index = memAskProcess();
    if (index < 0) return;
    memSwapped.push_back({memBlocks[index].pid, memBlocks[index].size});
    cout << "P" << memBlocks[index].pid << " di-swap out ke backing store.\n";
    memFree(index);
}

void memSwapIn() {
    int pid = diskReadInt("Nomor proses yang di-swap in: ", 1, 1000000);
    for (int i = 0; i < (int)memSwapped.size(); ++i) {
        if (memSwapped[i].first != pid) continue;
        if (memPlace(pid, memSwapped[i].second))
            memSwapped.erase(memSwapped.begin() + i);
        return;
    }
    cout << "Proses tidak ada di backing store.\n";
}

// Geser semua proses ke alamat rendah agar hole menyatu di akhir.
void memCompact() {
    int total = 0, next = 0, moved = 0;
    vector<MemBlock> result;
    for (MemBlock b : memBlocks) {
        total += b.size;
        if (b.pid == 0) continue;
        if (b.start != next) {
            cout << "P" << b.pid << ": base " << b.start << " -> " << next << "\n";
            moved += b.size;
            b.start = next;
        }
        next += b.size;
        result.push_back(b);
    }
    if (next < total) result.push_back({next, total - next, 0});
    memBlocks = result;
    cout << "Compaction selesai. Data dipindahkan: " << moved << " KB\n";
}

void memoryManagement() {
    if (memBlocks.empty()) {
        int total = diskReadInt("Ukuran memori utama (KB, contoh 1000): ", 1, 1000000);
        memBlocks.push_back({0, total, 0});
    }
    int choice;
    do {
        cout << "\n=== MEMORY MANAGEMENT ===\n"
             << "1. Alokasi Proses (Contiguous)\n"
             << "2. Hapus Proses\n"
             << "3. Address Translation (Base dan Limit)\n"
             << "4. Swap Out\n"
             << "5. Swap In\n"
             << "6. Memory Compaction\n"
             << "7. Tampilkan Memori\n"
             << "0. Kembali\n";
        choice = diskReadInt("Pilih menu: ", 0, 7);
        if (choice == 1) {
            int size = diskReadInt("Ukuran proses (KB): ", 1, 1000000);
            if (memPlace(memNextPid, size)) ++memNextPid;
        } else if (choice == 2) {
            int index = memAskProcess();
            if (index >= 0) memFree(index);
        } else if (choice == 3) memTranslate();
        else if (choice == 4) memSwapOut();
        else if (choice == 5) memSwapIn();
        else if (choice == 6) memCompact();
        if (choice != 0) memShow();
    } while (choice != 0);
}

static void massStorageMenuImpl() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       MASS STORAGE MANAGEMENT\n";
        cout << "====================================\n";
        cout << "1. Disk Concepts (HDD dan SSD)\n";
        cout << "2. Disk Scheduling Algorithms\n";
        cout << "3. RAID Simulation\n";
        cout << "4. Secondary Storage Management\n";
        cout << "5. Memory Management\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "====================================\n";

        choice = diskReadInt("Pilih menu: ", 0, 5);

        switch (choice) {
            case 1:
                diskConcepts();
                break;
            case 2:
                diskScheduling();
                break;
            case 3:
                raidSimulation();
                break;
            case 4:
                secondaryStorageConcepts();
                break;
            case 5:
                memoryManagement();
                break;
            case 0:
                cout << "Kembali ke menu utama...\n";
                break;
        }

    } while (choice != 0);
}
void massStorageMenu() {
    try { massStorageMenuImpl(); }
    catch (const runtime_error& e) { cout << e.what() << "\n"; }
}
// Kompatibel dengan main.cpp proyek sebelumnya.
void massStorageManagement() { massStorageMenu(); }