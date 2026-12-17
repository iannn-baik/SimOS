
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// 1. COFFMAN CONDITIONS
void coffmanConditions() {
    cout << "\n========== COFFMAN CONDITIONS ==========\n";

    cout << "1. Mutual Exclusion\n";
    cout << "   Resource hanya dapat digunakan satu proses.\n\n";

    cout << "2. Hold and Wait\n";
    cout << "   Proses memegang resource sambil menunggu resource lain.\n\n";

    cout << "3. No Preemption\n";
    cout << "   Resource tidak dapat diambil paksa dari proses.\n\n";

    cout << "4. Circular Wait\n";
    cout << "   Proses membentuk siklus saling menunggu resource.\n";

    cout << "\nDeadlock dapat terjadi jika keempat kondisi terpenuhi.\n";
}

// 2. DEADLOCK PREVENTION
void deadlockPrevention() {
    cout << "\n========== DEADLOCK PREVENTION ==========\n";

    cout << "Simulasi urutan penguncian resource.\n";

    int proses;
    cout << "Masukkan jumlah proses (1-10): ";
    cin >> proses;

    if (proses < 1 || proses > 10) {
        cout << "Jumlah proses tidak valid!\n";
        return;
    }

    cout << "\nSemua proses menggunakan urutan resource yang sama.\n";

    for (int i = 1; i <= proses; i++) {
        cout << "P" << i << ": Resource A -> Resource B -> selesai\n";
    }

    cout << "\nPrevention diterapkan dengan urutan resource konsisten.\n";
    cout << "Circular wait dapat dicegah melalui aturan urutan tersebut.\n";
}

// 3. BANKER'S ALGORITHM
void bankersAlgorithm() {
    int n, m;

    cout << "\n========== BANKER'S ALGORITHM ==========\n";

    cout << "Jumlah proses: ";
    cin >> n;

    cout << "Jumlah jenis resource: ";
    cin >> m;

    if (n < 1 || n > 10 || m < 1 || m > 10) {
        cout << "Jumlah proses/resource tidak valid!\n";
        return;
    }

    vector<vector<int>> allocation(n, vector<int>(m));
    vector<vector<int>> maximum(n, vector<int>(m));
    vector<vector<int>> need(n, vector<int>(m));
    vector<int> available(m);

    cout << "\nMasukkan Allocation:\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cin >> allocation[i][j];

            if (allocation[i][j] < 0) {
                cout << "Nilai tidak boleh negatif!\n";
                return;
            }
        }
    }

    cout << "\nMasukkan Maximum:\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++) {
            cin >> maximum[i][j];

            if (maximum[i][j] < allocation[i][j]) {
                cout << "Maximum tidak boleh lebih kecil dari Allocation!\n";
                return;
            }

            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    cout << "\nMasukkan Available:\n";

    for (int j = 0; j < m; j++) {
        cin >> available[j];

        if (available[j] < 0) {
            cout << "Available tidak boleh negatif!\n";
            return;
        }
    }

    cout << "\n========== NEED MATRIX ==========\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";

        for (int j = 0; j < m; j++) {
            cout << need[i][j] << " ";
        }

        cout << endl;
    }

    vector<int> work = available;
    vector<bool> finish(n, false);
    vector<int> safeSequence;

    bool ditemukan;

    do {
        ditemukan = false;

        for (int i = 0; i < n; i++) {
            if (finish[i])
                continue;

            bool bisaJalan = true;

            for (int j = 0; j < m; j++) {
                if (need[i][j] > work[j]) {
                    bisaJalan = false;
                    break;
                }
            }

            if (bisaJalan) {
                for (int j = 0; j < m; j++) {
                    work[j] += allocation[i][j];
                }

                finish[i] = true;
                safeSequence.push_back(i);
                ditemukan = true;
            }
        }

    } while (ditemukan);

    bool aman = true;

    for (int i = 0; i < n; i++) {
        if (!finish[i]) {
            aman = false;
            break;
        }
    }

    cout << "\n========== HASIL BANKER'S ==========\n";

    if (aman) {
        cout << "Status: SAFE STATE\n";
        cout << "Safe Sequence: ";

        for (int i = 0; i < safeSequence.size(); i++) {
            cout << "P" << safeSequence[i];

            if (i != safeSequence.size() - 1)
                cout << " -> ";
        }

        cout << endl;
    } else {
        cout << "Status: UNSAFE STATE\n";
        cout << "Tidak ditemukan safe sequence untuk semua proses.\n";
    }
}

// 4. DEADLOCK DETECTION
void deadlockDetection() {
    int n, m;

    cout << "\n========== DEADLOCK DETECTION ==========\n";

    cout << "Jumlah proses: ";
    cin >> n;

    cout << "Jumlah jenis resource: ";
    cin >> m;

    if (n < 1 || n > 10 || m < 1 || m > 10) {
        cout << "Input tidak valid!\n";
        return;
    }

    vector<vector<int>> allocation(n, vector<int>(m));
    vector<vector<int>> request(n, vector<int>(m));
    vector<int> available(m);

    cout << "\nMasukkan Allocation:\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";

        for (int j = 0; j < m; j++) {
            cin >> allocation[i][j];

            if (allocation[i][j] < 0) {
                cout << "Nilai tidak boleh negatif!\n";
                return;
            }
        }
    }

    cout << "\nMasukkan Request:\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";

        for (int j = 0; j < m; j++) {
            cin >> request[i][j];

            if (request[i][j] < 0) {
                cout << "Nilai tidak boleh negatif!\n";
                return;
            }
        }
    }

    cout << "\nMasukkan Available:\n";

    for (int j = 0; j < m; j++) {
        cin >> available[j];

        if (available[j] < 0) {
            cout << "Nilai tidak boleh negatif!\n";
            return;
        }
    }

    vector<int> work = available;
    vector<bool> finish(n, false);

    for (int i = 0; i < n; i++) {
        bool kosong = true;

        for (int j = 0; j < m; j++) {
            if (allocation[i][j] != 0) {
                kosong = false;
                break;
            }
        }

        if (kosong)
            finish[i] = true;
    }

    bool berubah;

    do {
        berubah = false;

        for (int i = 0; i < n; i++) {
            if (finish[i])
                continue;

            bool bisaJalan = true;

            for (int j = 0; j < m; j++) {
                if (request[i][j] > work[j]) {
                    bisaJalan = false;
                    break;
                }
            }

            if (bisaJalan) {
                for (int j = 0; j < m; j++) {
                    work[j] += allocation[i][j];
                }

                finish[i] = true;
                berubah = true;
            }
        }

    } while (berubah);

    cout << "\n========== HASIL DETECTION ==========\n";

    bool deadlock = false;

    for (int i = 0; i < n; i++) {
        if (!finish[i]) {
            cout << "P" << i << " terindikasi deadlock.\n";
            deadlock = true;
        }
    }

    if (!deadlock) {
        cout << "Tidak ditemukan proses yang terindikasi deadlock.\n";
    }
}

// 5. DEADLOCK RECOVERY
void deadlockRecovery() {
    int n;

    cout << "\n========== DEADLOCK RECOVERY ==========\n";

    cout << "Jumlah proses: ";
    cin >> n;

    if (n < 1 || n > 10) {
        cout << "Jumlah proses tidak valid!\n";
        return;
    }

    vector<bool> aktif(n, true);

    cout << "\nDaftar proses:\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << " ";
    }

    int pilihan;

    cout << "\n\nPilih tindakan recovery:\n";
    cout << "1. Menghentikan proses tertentu\n";
    cout << "2. Melepaskan resource proses tertentu\n";
    cout << "Pilihan: ";
    cin >> pilihan;

    int target;

    if (pilihan == 1 || pilihan == 2) {
        cout << "Masukkan nomor proses (0-" << n - 1 << "): ";
        cin >> target;

        if (target < 0 || target >= n) {
            cout << "Nomor proses tidak valid!\n";
            return;
        }

        if (pilihan == 1) {
            aktif[target] = false;

            cout << "P" << target << " dihentikan.\n";
            cout << "Resource proses disimulasikan dilepaskan.\n";
        } else {
            cout << "Resource P" << target
                 << " disimulasikan dilepaskan.\n";
            cout << "Proses tetap aktif.\n";
        }
    } else {
        cout << "Pilihan tidak tersedia!\n";
        return;
    }

    cout << "\nStatus proses:\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": "
             << (aktif[i] ? "Aktif" : "Dihentikan")
             << endl;
    }

    cout << "\nRecovery selesai secara simulatif.\n";
}

// MENU UTAMA DEADLOCK
void deadlockMenu() {
    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "         DEADLOCK MANAGEMENT\n";
        cout << "====================================\n";
        cout << "1. Coffman Conditions\n";
        cout << "2. Deadlock Prevention\n";
        cout << "3. Banker's Algorithm\n";
        cout << "4. Deadlock Detection\n";
        cout << "5. Deadlock Recovery\n";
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
                coffmanConditions();
                break;

            case 2:
                deadlockPrevention();
                break;

            case 3:
                bankersAlgorithm();
                break;

            case 4:
                deadlockDetection();
                break;

            case 5:
                deadlockRecovery();
                break;

            case 0:
                cout << "Kembali ke menu utama...\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}
