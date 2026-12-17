
#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore>
#include <vector>
#include <queue>
#include <chrono>
using namespace std;

mutex counterMutex;
mutex bufferMutex;

void pauseSync() {
    cout << "\nTekan Enter untuk kembali...";
    cin.ignore(10000, '\n');
    cin.get();
}

// 1. RACE CONDITION
void raceCondition() {
    cout << "\n========== RACE CONDITION ==========\n";

    int counter = 0;

    cout << "Simulasi dua thread tanpa perlindungan.\n";

    int t1 = counter;
    int t2 = counter;

    cout << "Thread 1 membaca: " << t1 << endl;
    cout << "Thread 2 membaca: " << t2 << endl;

    counter = t1 + 1;
    cout << "Thread 1 menulis: " << counter << endl;

    counter = t2 + 1;
    cout << "Thread 2 menulis: " << counter << endl;

    cout << "Counter akhir: " << counter << endl;
    cout << "Target seharusnya: 2\n";
    cout << "Terjadi kehilangan update karena race condition.\n";
}

// 2. MUTEX
void mutexSimulation() {
    cout << "\n========== MUTEX ==========\n";

    int counter = 0;
    int jumlah;

    cout << "Masukkan jumlah iterasi setiap thread: ";
    cin >> jumlah;

    if (jumlah <= 0 || jumlah > 1000000) {
        cout << "Jumlah iterasi tidak valid!\n";
        return;
    }

    auto worker = [&]() {
        for (int i = 0; i < jumlah; i++) {
            lock_guard<mutex> lock(counterMutex);
            counter++;
        }
    };

    thread t1(worker);
    thread t2(worker);

    t1.join();
    t2.join();

    cout << "Thread 1 dan Thread 2 selesai.\n";
    cout << "Counter akhir: " << counter << endl;
    cout << "Target seharusnya: " << 2LL * jumlah << endl;
    cout << "Mutex menjaga critical section.\n";
}

// 3. SEMAPHORE
void semaphoreSimulation() {
    cout << "\n========== SEMAPHORE ==========\n";

    int resource, jumlahProses;

    cout << "Jumlah resource tersedia: ";
    cin >> resource;

    cout << "Jumlah proses: ";
    cin >> jumlahProses;

    if (resource < 1 || resource > 20 ||
        jumlahProses < 1 || jumlahProses > 50) {
        cout << "Input tidak valid!\n";
        return;
    }

    counting_semaphore<20> sem(resource);

    int aktif = 0;
    int maksimumAktif = 0;
    mutex m;

    vector<thread> proses;

    for (int i = 1; i <= jumlahProses; i++) {
        proses.emplace_back([&, i]() {
            sem.acquire();

            {
                lock_guard<mutex> lock(m);
                aktif++;

                if (aktif > maksimumAktif)
                    maksimumAktif = aktif;

                cout << "P" << i
                     << " menggunakan resource. Aktif: "
                     << aktif << endl;
            }

            this_thread::sleep_for(
                chrono::milliseconds(100)
            );

            {
                lock_guard<mutex> lock(m);
                aktif--;

                cout << "P" << i
                     << " melepas resource. Aktif: "
                     << aktif << endl;
            }

            sem.release();
        });
    }

    for (auto& t : proses)
        t.join();

    cout << "\nMaksimum proses bersamaan: "
         << maksimumAktif << endl;

    cout << "Batas resource semaphore: "
         << resource << endl;
}

// 4. PRODUCER CONSUMER
void producerConsumer() {
    cout << "\n========== PRODUCER-CONSUMER ==========\n";

    int kapasitas, jumlahItem;

    cout << "Kapasitas buffer: ";
    cin >> kapasitas;

    cout << "Jumlah item: ";
    cin >> jumlahItem;

    if (kapasitas < 1 || kapasitas > 10 ||
        jumlahItem < 1 || jumlahItem > 30) {
        cout << "Input tidak valid!\n";
        return;
    }

    queue<int> buffer;

    counting_semaphore<10> empty(kapasitas);
    counting_semaphore<10> full(0);

    thread producer([&]() {
        for (int i = 1; i <= jumlahItem; i++) {
            empty.acquire();

            {
                lock_guard<mutex> lock(bufferMutex);

                buffer.push(i);

                cout << "Producer menghasilkan item "
                     << i << endl;

                cout << "Isi buffer: "
                     << buffer.size() << "/"
                     << kapasitas << endl;
            }

            full.release();
        }
    });

    thread consumer([&]() {
        for (int i = 1; i <= jumlahItem; i++) {
            full.acquire();

            {
                lock_guard<mutex> lock(bufferMutex);

                int item = buffer.front();
                buffer.pop();

                cout << "Consumer mengambil item "
                     << item << endl;

                cout << "Isi buffer: "
                     << buffer.size() << "/"
                     << kapasitas << endl;
            }

            empty.release();

            this_thread::sleep_for(
                chrono::milliseconds(50)
            );
        }
    });

    producer.join();
    consumer.join();

    cout << "\nSimulasi selesai.\n";
    cout << "Sisa buffer: " << buffer.size() << endl;
}

// MENU UTAMA MODUL
void synchronizationMenu() {
    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "       PROCESS SYNCHRONIZATION\n";
        cout << "====================================\n";
        cout << "1. Race Condition\n";
        cout << "2. Mutex\n";
        cout << "3. Semaphore\n";
        cout << "4. Producer-Consumer\n";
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
                raceCondition();
                pauseSync();
                break;

            case 2:
                mutexSimulation();
                pauseSync();
                break;

            case 3:
                semaphoreSimulation();
                pauseSync();
                break;

            case 4:
                producerConsumer();
                pauseSync();
                break;

            case 0:
                cout << "Kembali ke menu utama...\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}
