#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <limits>
#include <stdexcept>

using namespace std;

const int FS_TOTAL_BLOCKS = 100;
const int FS_BLOCK_SIZE = 50; // byte per blok data; konsisten untuk seluruh disk simulasi

struct SimFile {
    string name;
    string content;
    string created;
    string modified;
    bool canRead = true;
    bool canWrite = true;
    int inode;
    vector<int> blocks;
    string allocation;
};

map<string, SimFile> fsFiles;
set<int> fsUsedBlocks;
int fsNextInode = 1000;

string fsCurrentTime() {
    time_t now = time(nullptr);
    tm* local = localtime(&now);

    char buffer[30];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local);

    return string(buffer);
}

int fsReadInt(string message, int minValue, int maxValue) {
    string line;
    while (true) {
        cout << message;
        if (!getline(cin, line)) throw runtime_error("Input ditutup.");
        try {
            size_t start = line.find_first_not_of(" \t\r");
            if (start != string::npos) {
                string token = line.substr(start);
                size_t end = 0;
                long long value = stoll(token, &end);
                if (token.find_first_not_of(" \t\r", end) == string::npos &&
                    value >= minValue && value <= maxValue)
                    return static_cast<int>(value);
            }
        } catch (const exception&) {}
        cout << "Input tidak valid. Masukkan bilangan bulat " << minValue
             << " sampai " << maxValue << ".\n";
    }
}

string fsReadLine(string message) {
    string value;
    cout << message;
    if (!getline(cin, value)) throw runtime_error("Input ditutup.");
    return value;
}

int fsFindFreeBlock() {
    for (int i = 0; i < FS_TOTAL_BLOCKS; i++) {
        if (!fsUsedBlocks.count(i)) {
            return i;
        }
    }

    return -1;
}

// Transaksi alokasi: pilih semua blok dulu, tandai hanya bila semuanya tersedia.
// Untuk Indexed, elemen pertama adalah blok indeks; sisanya blok data.
vector<int> fsAllocateBlocks(int count, string method) {
    vector<int> result;
    if (count <= 0 || count > FS_TOTAL_BLOCKS) return result;
    if (method != "Contiguous" && method != "Linked" && method != "Indexed") return result;
    int needed = count + (method == "Indexed" ? 1 : 0);
    if (needed > FS_TOTAL_BLOCKS - static_cast<int>(fsUsedBlocks.size())) return result;
    if (method == "Contiguous") {
        int run = 0;
        for (int b = 0; b < FS_TOTAL_BLOCKS; ++b) {
            run = fsUsedBlocks.count(b) ? 0 : run + 1;
            if (run == needed) {
                for (int x = b - needed + 1; x <= b; ++x) result.push_back(x);
                break;
            }
        }
    } else {
        for (int b = 0; b < FS_TOTAL_BLOCKS && static_cast<int>(result.size()) < needed; ++b)
            if (!fsUsedBlocks.count(b)) result.push_back(b);
    }
    if (static_cast<int>(result.size()) != needed) return {};
    fsUsedBlocks.insert(result.begin(), result.end());
    return result;
}

vector<int> fsDataBlocks(const SimFile& file) {
    if (file.allocation == "Indexed" && !file.blocks.empty())
        return vector<int>(file.blocks.begin() + 1, file.blocks.end());
    return file.blocks;
}

void fsPrintAllocation(const SimFile& file) {
    vector<int> data = fsDataBlocks(file);
    cout << "Alokasi " << file.allocation << ", blok data " << data.size()
         << ", ukuran blok " << FS_BLOCK_SIZE << " byte\n";
    if (data.empty()) { cout << "Tidak ada blok (file kosong setelah truncate).\n"; return; }
    if (file.allocation == "Indexed") {
        cout << "Blok indeks " << file.blocks.front() << " menyimpan pemetaan:\n";
        for (size_t i = 0; i < data.size(); ++i)
            cout << "  indeks[" << i << "] -> blok data " << data[i] << '\n';
    } else if (file.allocation == "Linked") {
        for (int b : data) cout << b << " -> ";
        cout << "NULL\n";
    } else {
        cout << "Awal " << data.front() << ", panjang " << data.size() << ": ";
        for (int b : data) cout << b << ' ';
        cout << '\n';
    }
    cout << "Pointer dan tabel indeks dimodelkan sebagai metadata; ukuran pointer tidak dihitung.\n";
}

void fsReleaseBlocks(const vector<int>& blocks) {
    for (int block : blocks) {
        fsUsedBlocks.erase(block);
    }
}

void fsCreateFile() {
    cout << "\n=== CREATE FILE ===\n";

    string name = fsReadLine("Nama file: ");

    if (name.empty()) {
        cout << "Nama file tidak boleh kosong.\n";
        return;
    }

    if (fsFiles.count(name)) {
        cout << "File sudah ada.\n";
        return;
    }

    string content = fsReadLine("Isi file: ");

    cout << "\nMetode alokasi:\n";
    cout << "1. Contiguous Allocation\n";
    cout << "2. Linked Allocation\n";
    cout << "3. Indexed Allocation\n";

    int method = fsReadInt("Pilih metode: ", 1, 3);

    string allocation;

    if (method == 1)
        allocation = "Contiguous";
    else if (method == 2)
        allocation = "Linked";
    else
        allocation = "Indexed";

    int requiredBlocks = max(
        1,
        (int)((content.size() + FS_BLOCK_SIZE - 1) / FS_BLOCK_SIZE)
    );

    vector<int> blocks = fsAllocateBlocks(
        requiredBlocks,
        allocation
    );

    if (blocks.empty()) {
        cout << "Alokasi gagal. Ruang kosong tidak mencukupi "
             << "atau blok tidak berurutan.\n";
        return;
    }

    SimFile file;

    file.name = name;
    file.content = content;
    file.created = file.modified = fsCurrentTime();
    file.inode = fsNextInode++;
    file.blocks = blocks;
    file.allocation = allocation;

    fsFiles[name] = file;

    cout << "\nFile berhasil dibuat.\n";
    cout << "Inode: " << file.inode << "\n";
    cout << "Ukuran: " << content.size() << " bytes\n";
    cout << "Jumlah blok termasuk indeks: " << blocks.size() << "\n";
    fsPrintAllocation(file);
}

void fsReadFile() {
    cout << "\n=== READ FILE ===\n";

    string name = fsReadLine("Nama file: ");

    if (!fsFiles.count(name)) {
        cout << "File tidak ditemukan.\n";
        return;
    }

    SimFile& file = fsFiles[name];

    if (!file.canRead) {
        cout << "Akses ditolak. File tidak memiliki izin read.\n";
        return;
    }

    cout << "\nNama: " << file.name << "\n";
    cout << "Isi: " << file.content << "\n";
    cout << "Ukuran: " << file.content.size() << " bytes\n";
    cout << "Inode: " << file.inode << "\n";
    cout << "Dibuat: " << file.created << "\n";
    cout << "Diubah: " << file.modified << "\n";
    fsPrintAllocation(file);
}

void fsWriteFile() {
    cout << "\n=== WRITE FILE ===\n";

    string name = fsReadLine("Nama file: ");

    if (!fsFiles.count(name)) {
        cout << "File tidak ditemukan.\n";
        return;
    }

    SimFile& file = fsFiles[name];

    if (!file.canWrite) {
        cout << "Akses ditolak. File tidak memiliki izin write.\n";
        return;
    }

    string content = fsReadLine("Isi baru: ");

    int requiredBlocks = max(
        1,
        (int)((content.size() + FS_BLOCK_SIZE - 1) / FS_BLOCK_SIZE)
    );

    // Simpan keadaan disk agar kegagalan tidak merusak alokasi lama.
    set<int> previous = fsUsedBlocks;
    fsReleaseBlocks(file.blocks);
    vector<int> newBlocks = fsAllocateBlocks(requiredBlocks, file.allocation);
    if (newBlocks.empty()) {
        fsUsedBlocks = previous;
        cout << "Penulisan gagal. Isi dan blok lama tetap utuh.\n";
        return;
    }
    file.content = content;
    file.blocks = newBlocks;
    file.modified = fsCurrentTime();
    fsPrintAllocation(file);

    cout << "Isi file berhasil diperbarui.\n";
}

void fsRenameFile() {
    cout << "\n=== RENAME FILE ===\n";

    string oldName = fsReadLine("Nama file lama: ");

    if (!fsFiles.count(oldName)) {
        cout << "File tidak ditemukan.\n";
        return;
    }

    if (!fsFiles[oldName].canWrite) { cout << "Akses ditolak (write).\n"; return; }
    string newName = fsReadLine("Nama file baru: ");

    if (newName.empty() || fsFiles.count(newName)) {
        cout << "Nama baru kosong atau sudah digunakan.\n";
        return;
    }

    SimFile file = fsFiles[oldName];
    fsFiles.erase(oldName);

    file.name = newName;
    file.modified = fsCurrentTime();
    fsFiles[newName] = file;

    cout << "File berhasil diubah namanya.\n";
}

void fsCopyFile() {
    cout << "\n=== COPY FILE ===\n";

    string source = fsReadLine("Nama file sumber: ");

    if (!fsFiles.count(source)) {
        cout << "File sumber tidak ditemukan.\n";
        return;
    }

    string destination = fsReadLine("Nama file salinan: ");

    if (destination.empty() || fsFiles.count(destination)) {
        cout << "Nama tujuan kosong atau sudah digunakan.\n";
        return;
    }

    if (!fsFiles[source].canRead) {
        cout << "Akses ditolak. Copy membutuhkan izin read sumber.\n";
        return;
    }
    SimFile original = fsFiles[source];

    int requiredBlocks = max(
        1,
        (int)((original.content.size() + FS_BLOCK_SIZE - 1) / FS_BLOCK_SIZE)
    );

    vector<int> blocks = fsAllocateBlocks(
        requiredBlocks,
        original.allocation
    );

    if (blocks.empty()) {
        cout << "Ruang penyimpanan tidak mencukupi.\n";
        return;
    }

    SimFile copy = original;

    copy.name = destination;
    copy.inode = fsNextInode++;
    copy.created = copy.modified = fsCurrentTime();
    copy.blocks = blocks;

    fsFiles[destination] = copy;

    cout << "File berhasil disalin.\n";
    fsPrintAllocation(copy);
}

void fsTruncateFile() {
    cout << "\n=== TRUNCATE FILE ===\n";

    string name = fsReadLine("Nama file: ");

    if (!fsFiles.count(name)) {
        cout << "File tidak ditemukan.\n";
        return;
    }

    SimFile& file = fsFiles[name];

    if (!file.canWrite) {
        cout << "Akses ditolak. File tidak memiliki izin write.\n";
        return;
    }

    int length = fsReadInt("Panjang baru dalam byte (0 = kosong): ", 0,
                           static_cast<int>(file.content.size()));
    int dataCount = (length + FS_BLOCK_SIZE - 1) / FS_BLOCK_SIZE;
    int keep = dataCount + (file.allocation == "Indexed" && dataCount > 0 ? 1 : 0);
    while (static_cast<int>(file.blocks.size()) > keep) {
        fsUsedBlocks.erase(file.blocks.back());
        file.blocks.pop_back();
    }
    file.content.resize(length);
    file.modified = fsCurrentTime();
    cout << "Truncate berhasil; bagian awal dipertahankan. Ukuran: " << length << " byte\n";
    fsPrintAllocation(file);
}

void fsDeleteFile() {
    cout << "\n=== DELETE FILE ===\n";

    string name = fsReadLine("Nama file: ");

    if (!fsFiles.count(name)) {
        cout << "File tidak ditemukan.\n";
        return;
    }

    if (!fsFiles[name].canWrite) { cout << "Akses ditolak (write).\n"; return; }
    fsReleaseBlocks(fsFiles[name].blocks);
    fsFiles.erase(name);

    cout << "File berhasil dihapus.\n";
}

void fsSetPermission() {
    cout << "\n=== FILE PERMISSION ===\n";

    string name = fsReadLine("Nama file: ");

    if (!fsFiles.count(name)) {
        cout << "File tidak ditemukan.\n";
        return;
    }

    SimFile& file = fsFiles[name];

    cout << "1. Read dan Write\n";
    cout << "2. Read Only\n";
    cout << "3. Write Only\n";
    cout << "4. No Permission\n";

    int choice = fsReadInt("Pilih permission: ", 1, 4);

    file.canRead = (choice == 1 || choice == 2);
    file.canWrite = (choice == 1 || choice == 3);

    cout << "Permission berhasil diperbarui.\n";
}

void fsListFiles() {
    cout << "\n=== SINGLE-LEVEL DIRECTORY (root/) ===\n";

    if (fsFiles.empty()) {
        cout << "Belum ada file.\n";
        return;
    }

    cout << left
         << setw(20) << "Nama"
         << setw(12) << "Ukuran"
         << setw(12) << "Inode"
         << setw(12) << "Permission"
         << "Allocation\n";

    cout << string(75, '-') << "\n";

    for (const auto& entry : fsFiles) {
        const SimFile& file = entry.second;

        string permission;

        if (file.canRead && file.canWrite)
            permission = "RW";
        else if (file.canRead)
            permission = "R";
        else if (file.canWrite)
            permission = "W";
        else
            permission = "None";

        cout << left
             << setw(20) << file.name
             << setw(12) << file.content.size()
             << setw(12) << file.inode
             << setw(12) << permission
             << file.allocation << "\n";
        cout << "  Dibuat: " << file.created << " | Diubah: " << file.modified << "\n";
    }
}

void fsShowBlocks() {
    cout << "\n=== BLOCK MANAGEMENT ===\n";

    cout << "Total blok: " << FS_TOTAL_BLOCKS << "\n";
    cout << "Blok terpakai: " << fsUsedBlocks.size() << "\n";
    cout << "Blok kosong: "
         << FS_TOTAL_BLOCKS - fsUsedBlocks.size() << "\n";

    for (const auto& entry : fsFiles) {
        cout << "\nFile " << entry.first << "\n";
        fsPrintAllocation(entry.second);
    }
    cout << "\nBlok yang digunakan:\n";

    if (fsUsedBlocks.empty()) {
        cout << "Belum ada blok yang digunakan.\n";
    } else {
        for (int block : fsUsedBlocks) {
            cout << block << " ";
        }
        cout << "\n";
    }
}

void fsAccessMethods() {
    string name = fsReadLine("Nama file: ");
    if (!fsFiles.count(name)) { cout << "File tidak ditemukan.\n"; return; }
    const SimFile& f = fsFiles.at(name);
    if (!f.canRead) { cout << "Akses ditolak (read).\n"; return; }
    if (f.content.empty()) { cout << "File kosong, tidak ada record.\n"; return; }
    vector<int> blocks = fsDataBlocks(f);
    cout << "Model: 1 record = potongan maksimal 50 byte; nomor record dimulai dari 1.\n";
    cout << "Metode akses berbeda dari metode alokasi blok.\n";
    int count = (static_cast<int>(f.content.size()) + FS_BLOCK_SIZE - 1) / FS_BLOCK_SIZE;
    int target = fsReadInt("Nomor record tujuan: ", 1, count);
    int method = fsReadInt("1 Sequential, 2 Direct, 3 Indexed, 4 Bandingkan: ", 1, 4);
    auto show = [&](int r) {
        cout << "Record " << r << " -> blok " << blocks.at(r - 1)
             << " | isi: " << f.content.substr((r - 1) * FS_BLOCK_SIZE, FS_BLOCK_SIZE) << '\n';
    };
    if (method == 1 || method == 4) {
        cout << "SEQUENTIAL: baca dari awal sampai tujuan\n";
        for (int r = 1; r <= target; ++r) show(r);
        cout << "Record dikunjungi: " << target << '\n';
    }
    if (method == 2 || method == 4) {
        cout << "DIRECT: offset logis " << (target - 1) * FS_BLOCK_SIZE << " byte\n";
        show(target);
        cout << "Record diminta: 1; biaya pencarian blok tergantung metode alokasi.\n";
    }
    if (method == 3 || method == 4) {
        cout << "INDEXED ACCESS: tabel kunci record -> lokasi (indeks akses simulatif)\n";
        map<int, int> index;
        for (int r = 1; r <= count; ++r) {
            index[r] = blocks.at(r - 1);
            cout << "R" << r << " -> " << index[r] << '\n';
        }
        cout << "Cari R" << target << " di indeks, lokasi " << index.at(target) << '\n';
        show(target);
        cout << "Satu lookup indeks dan satu record; pembuatan indeks punya biaya tambahan.\n";
    }
}

void fsFreeSpaceMethods() {
    cout << "\n=== BIT VECTOR: 1 kosong, 0 terpakai ===\n";
    vector<int> free;
    for (int b = 0; b < FS_TOTAL_BLOCKS; ++b) {
        bool available = !fsUsedBlocks.count(b);
        if (available) free.push_back(b);
        cout << (available ? '1' : '0');
        if (b % 10 == 9) cout << "  blok " << b - 9 << '-' << b << '\n';
    }
    cout << "\nLINKED LIST BLOK KOSONG:\n";
    for (int b : free) cout << b << " -> ";
    cout << "NULL\n\nGROUPING (metadata ilustratif; tidak mengalokasikan blok baru):\n";
    for (size_t i = 0; i < free.size(); i += 5) {
        cout << "Kelompok pada blok " << free[i] << "; anggota:";
        for (size_t j = i; j < min(i + 5, free.size()); ++j) cout << ' ' << free[j];
        cout << "; kelompok berikut: " << (i + 5 < free.size() ? to_string(free[i + 5]) : "NULL") << '\n';
    }
    cout << "\nCOUNTING (alamat awal, panjang run):\n";
    for (size_t i = 0; i < free.size();) {
        size_t j = i + 1;
        while (j < free.size() && free[j] == free[j - 1] + 1) ++j;
        cout << '(' << free[i] << ", " << j - i << ")\n";
        i = j;
    }
    cout << "Total kosong: " << free.size() << ", terpakai: " << fsUsedBlocks.size() << '\n';
}

static void fileSystemMenuImpl() {
    cout << "Disk simulasi: 100 blok, masing-masing 50 byte data.\n";
    cout << "Kebijakan sederhana: read untuk baca/copy; write untuk tulis/truncate/rename/delete.\n";
    cout << "Ini bukan model permission direktori Unix. Metadata indeks/pointer disederhanakan.\n";
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "          FILE SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Create File\n";
        cout << "2. Read File\n";
        cout << "3. Write File\n";
        cout << "4. Rename File\n";
        cout << "5. Copy File\n";
        cout << "6. Truncate File\n";
        cout << "7. Delete File\n";
        cout << "8. Set Permission\n";
        cout << "9. List Files\n";
        cout << "10. Show Block Management\n";
        cout << "11. File Access Methods\n";
        cout << "12. Free Space Management\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "====================================\n";

        choice = fsReadInt("Pilih menu: ", 0, 12);

        switch (choice) {
            case 1: fsCreateFile(); break;
            case 2: fsReadFile(); break;
            case 3: fsWriteFile(); break;
            case 4: fsRenameFile(); break;
            case 5: fsCopyFile(); break;
            case 6: fsTruncateFile(); break;
            case 7: fsDeleteFile(); break;
            case 8: fsSetPermission(); break;
            case 9: fsListFiles(); break;
            case 10: fsShowBlocks(); break;
            case 11: fsAccessMethods(); break;
            case 12: fsFreeSpaceMethods(); break;
            case 0:
                cout << "Kembali ke menu utama...\n";
                break;
        }

    } while (choice != 0);
}

void fileSystemMenu() {
    try {
        // Kompatibel dengan pemanggil yang membaca pilihan lewat operator >>.
        // Buang sisa baris (newline) dari input menu utama; tidak menunggu input baru.
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (cin.eof()) return;
        fileSystemMenuImpl();
    } catch (const runtime_error& e) { cout << e.what() << "\n"; }
}
void fileSystemManagement() { fileSystemMenu(); }