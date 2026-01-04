#include "linkedlist_properti.h"
#include "queue_antrian.h"
#include <iostream>
#include <string>

using namespace std;

// ==============================
// DEKLARASI FUNGSI
// ==============================
void bersihkanBuffer();
bool validasiTipe(const string& tipe);
void tampilkanMenu();
void tampilkanMenuCari();
void tampilkanModeTampilan();

// ==============================
// IMPLEMENTASI FUNGSI BANTUAN
// ==============================
void bersihkanBuffer() {
    cin.clear();
    cin.ignore(10000, '\n');
}

bool validasiTipe(const string& tipe) {
    string tipeValid[] = {"Rumah", "Apartemen", "Tanah", "Ruko", "Villa"};
    for (int i = 0; i < 5; i++) {
        if (tipe == tipeValid[i]) return true;
    }
    return false;
}

void tampilkanMenu() {
    cout << "\n" << string(60, '=') << endl;
    cout << "  SISTEM PROPERTI - MULTI STRUKTUR DATA" << endl;
    cout << string(60, '=') << endl;
    cout << "1. Tambah Properti Baru (Doubly Linked List)" << endl;
    cout << "2. Tampilkan Semua Properti (Doubly Linked List)" << endl;
    cout << "3. Tampilkan Properti Tersedia" << endl;
    cout << "4. Cari Properti (Doubly Linked List)" << endl;
    cout << "5. Ubah Status Properti" << endl;
    cout << "6. Hapus Properti (Doubly Linked List)" << endl;
    cout << "7. Tampilkan Statistik (Doubly Linked List)" << endl;
    cout << "8. Tampilkan Riwayat Operasi (Array Stack - LIFO)" << endl;
    cout << "9. Tampilkan Info Struktur Data" << endl;
    cout << "10. Kelola Antrian Pemesanan (Queue - FIFO)" << endl;
    cout << "11. Keluar" << endl;
    cout << string(60, '-') << endl;
}

void tampilkanMenuCari() {
    cout << "\n=== PENCARIAN PROPERTI ===" << endl;
    cout << "1. Cari berdasarkan ID" << endl;
    cout << "2. Cari berdasarkan Lokasi" << endl;
    cout << "3. Cari berdasarkan Rentang Harga" << endl;
    cout << "4. Kembali ke Menu Utama" << endl;
}

void tampilkanModeTampilan() {
    cout << "\n=== MODE TAMPILAN DOUBLY LINKED LIST ===" << endl;
    cout << "1. Tampilkan semua (maju - dari HEAD ke TAIL)" << endl;
    cout << "2. Tampilkan semua (mundur - dari TAIL ke HEAD)" << endl;
    cout << "3. Mode navigasi interaktif dengan pointer prev/next" << endl;
    cout << "4. Kembali ke Menu Utama" << endl;
}

// ==============================
// FUNGSI UTAMA
// ==============================
int main() {
    DoublyLinkedListManager manager;
    int nextId = 1001;
    
    // Data contoh awal
    cout << "=== SISTEM INFORMASI PROPERTI ===" << endl;
    cout << "Menggunakan Multi Struktur Data:" << endl;
    cout << "1. Doubly Linked List untuk data properti" << endl;
    cout << "2. Array Stack untuk riwayat operasi (LIFO)" << endl;
    cout << "3. Queue untuk antrian pemesanan (FIFO)" << endl;
    
    // Tambah data contoh
    manager.tambahData(PropertiLinkedList(nextId++, "Villa Megah BSD", "Villa", 7500000000, "Tangerang"));
    manager.tambahData(PropertiLinkedList(nextId++, "Apartemen Green Park", "Apartemen", 1200000000, "Jakarta Selatan"));
    manager.tambahData(PropertiLinkedList(nextId++, "Ruko Komersial", "Ruko", 3500000000, "Surabaya"));
    manager.tambahData(PropertiLinkedList(nextId++, "Rumah Minimalis", "Rumah", 850000000, "Bandung"));
    manager.tambahData(PropertiLinkedList(nextId++, "Tanah Kavling", "Tanah", 500000000, "Bogor"));
    manager.tambahData(PropertiLinkedList(nextId++, "Apartemen Sky Tower", "Apartemen", 950000000, "Jakarta Pusat"));
    
    // Ubah beberapa status untuk variasi
    manager.ubahStatusProperti(1002, "Terjual");
    manager.ubahStatusProperti(1005, "Dalam Negosiasi");
    
    while (true) {
        tampilkanMenu();
        cout << "Pilih menu (1-11): ";
        
        int pilihan;
        if (!(cin >> pilihan)) {
            cout << "? Input tidak valid!" << endl;
            bersihkanBuffer();
            continue;
        }
        
        switch (pilihan) {
            case 1: {
                string nama, tipe, lokasi;
                double harga;
                
                bersihkanBuffer();
                cout << "\n--- TAMBAH PROPERTI BARU (DLL) ---" << endl;
                cout << "Nama Properti: ";
                getline(cin, nama);
                cout << "Tipe (Rumah/Apartemen/Tanah/Ruko/Villa): ";
                getline(cin, tipe);
                cout << "Lokasi: ";
                getline(cin, lokasi);
                cout << "Harga: Rp";
                cin >> harga;
                
                if (!validasiTipe(tipe)) {
                    cout << "? Tipe tidak valid!" << endl;
                    break;
                }
                
                if (harga <= 0) {
                    cout << "? Harga harus lebih dari 0!" << endl;
                    break;
                }
                
                PropertiLinkedList propBaru(nextId, nama, tipe, harga, lokasi);
                manager.tambahData(propBaru);
                
                nextId++;
                break;
            }
            
            case 2: {
                int pilihanTampilan;
                do {
                    tampilkanModeTampilan();
                    cout << "Pilihan: ";
                    cin >> pilihanTampilan;
                    
                    switch (pilihanTampilan) {
                        case 1:
                            manager.tampilkanSemuaMaju();
                            break;
                        case 2:
                            manager.tampilkanSemuaMundur();
                            break;
                        case 3:
                            manager.tampilkanNavigasi();
                            break;
                        case 4:
                            cout << "Kembali ke menu utama." << endl;
                            break;
                        default:
                            cout << "? Pilihan tidak valid!" << endl;
                    }
                    
                    if (pilihanTampilan != 4) {
                        cout << "\nTekan Enter untuk melanjutkan...";
                        bersihkanBuffer();
                        cin.get();
                    }
                } while (pilihanTampilan != 4);
                break;
            }
                
            case 3:
                manager.tampilkanPropertiByStatus("Tersedia");
                break;
                
            case 4: {
                int pilihanCari;
                do {
                    tampilkanMenuCari();
                    cout << "Pilihan: ";
                    cin >> pilihanCari;
                    
                    switch (pilihanCari) {
                        case 1: {
                            int id;
                            cout << "Masukkan ID Properti: ";
                            cin >> id;
                            PropertiLinkedList* hasil = manager.cariById(id);
                            if (hasil != NULL) {
                                cout << "\n? Properti ditemukan:" << endl;
                                hasil->tampilkan();
                            } else {
                                cout << "? Properti dengan ID " << id << " tidak ditemukan." << endl;
                            }
                            break;
                        }
                        case 2: {
                            string lokasi;
                            bersihkanBuffer();
                            cout << "Masukkan lokasi: ";
                            getline(cin, lokasi);
                            manager.cariByLokasi(lokasi);
                            break;
                        }
                        case 3: {
                            double min, max;
                            cout << "Harga minimum: Rp";
                            cin >> min;
                            cout << "Harga maksimum: Rp";
                            cin >> max;
                            manager.cariByHarga(min, max);
                            break;
                        }
                        case 4:
                            cout << "Kembali ke menu utama." << endl;
                            break;
                        default:
                            cout << "? Pilihan tidak valid!" << endl;
                    }
                    
                    if (pilihanCari != 4) {
                        cout << "\nTekan Enter untuk melanjutkan...";
                        bersihkanBuffer();
                        cin.get();
                    }
                } while (pilihanCari != 4);
                break;
            }
            
            case 5: {
                int id;
                string status;
                
                cout << "Masukkan ID Properti: ";
                cin >> id;
                
                bersihkanBuffer();
                cout << "Status baru (Tersedia/Terjual/Dalam Negosiasi): ";
                getline(cin, status);
                
                manager.ubahStatusProperti(id, status);
                break;
            }
            
            case 6: {
                int id;
                cout << "Masukkan ID Properti yang akan dihapus: ";
                cin >> id;
                manager.hapusData(id);
                break;
            }
            
            case 7:
                manager.tampilkanStatistik();
                break;
                
            case 8:
                manager.tampilkanHistory();
                break;
                
            case 9: {
                cout << "\n=== INFORMASI STRUKTUR DATA ===" << endl;
                cout << "?? DATA UTAMA:" << endl;
                cout << "   - Doubly Linked List" << endl;
                cout << "   - Jumlah node: " << manager.getJumlahData() << endl;
                cout << "   - Ukuran per node: " << sizeof(DoublyNode) << " bytes" << endl;
                
                cout << "\n?? RIWAYAT OPERASI:" << endl;
                cout << "   - Array Stack (LIFO)" << endl;
                cout << "   - Kapasitas maksimum: " << MAX_HISTORY << " operasi" << endl;
                cout << "   - Prinsip: Last-In-First-Out" << endl;
                
                cout << "\n?? ANTRIAN PEMESANAN:" << endl;
                cout << "   - Queue (FIFO)" << endl;
                cout << "   - Jumlah antrian: " << antrianPemesanan.size() << endl;
                cout << "   - Prinsip: First-In-First-Out" << endl;
                cout << "   - Operasi utama: enqueue(), dequeue(), front()" << endl;
                
                cout << "\n?? PERBANDINGAN:" << endl;
                cout << "   DLL  : Bisa traverse maju/mundur, insert/delete di tengah" << endl;
                cout << "   Stack: Last-In-First-Out, untuk riwayat/undo" << endl;
                cout << "   Queue: First-In-First-Out, untuk antrian/proses berurutan" << endl;
                break;
            }
                
            case 10:
                kelolaAntrianPemesanan(manager);
                break;
                
            case 11:
                cout << "\n" << string(60, '=') << endl;
                cout << "  TERIMA KASIH TELAH MENGGUNAKAN SISTEM INI!" << endl;
                cout << string(60, '=') << endl;
                cout << "\nStruktur data yang digunakan:" << endl;
                cout << "? Doubly Linked List untuk data properti" << endl;
                cout << "? Array Stack untuk riwayat operasi (LIFO)" << endl;
                cout << "? Queue untuk antrian pemesanan (FIFO)" << endl;
                cout << "\nSampai jumpa!" << endl;
                return 0;
                
            default:
                cout << "? Pilihan tidak valid!" << endl;
        }
        
        cout << "\nTekan Enter untuk melanjutkan...";
        bersihkanBuffer();
        cin.get();
    }
    
    return 0;
}