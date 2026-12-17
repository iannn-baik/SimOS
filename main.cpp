
#include <iostream>
using namespace std;

// Deklarasi fungsi dari file modul
void synchronizationMenu();
void deadlockMenu();
void memoryMenu();
void virtualMemoryMenu();
void massStorageMenu();
void fileSystemMenu();

int main() {
    int pilihan;

    do {
        cout << "\n============================================\n";
        cout << "       OS RESOURCE MANAGEMENT SIMULATOR\n";
        cout << "============================================\n";
        cout << "1. Process Synchronization\n";
        cout << "2. Deadlock Management\n";
        cout << "3. Main Memory Management\n";
        cout << "4. Virtual Memory Management\n";
        cout << "5. Mass Storage Management\n";
        cout << "6. File System Management\n";
        cout << "0. Exit\n";
        cout << "============================================\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Input harus berupa angka!\n";
            continue;
        }

        switch (pilihan) {
            case 1:
                synchronizationMenu();
                break;

            case 2:
                deadlockMenu();
                break;

            case 3:
                memoryMenu();
                break;

            case 4:
                virtualMemoryMenu();
                break;

            case 5:
                massStorageMenu();
                break;

            case 6:
                fileSystemMenu();
                break;

            case 0:
                cout << "\nProgram OS-RMS selesai.\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);

    return 0;
}
