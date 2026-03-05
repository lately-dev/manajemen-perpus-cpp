#include <iostream>
#include <windows.h> // UTF-8 needs
#include <cstdlib>   // Windows CMD access (like cls command)
#include "header.h"

using namespace std;

int main() {
    // Making console output as UTF-8 (aesthetic needs)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    ListBuku LB;
    ListPeminjam LP;
    infotype_buku buku;
    infotype_peminjam peminjam;

    createListBuku(LB);
    createListPeminjam(LP);

    // Hardcoding the datas
    int i;
    infotype_buku listBuku[10] = {
        {"B001", "Bumi", "Novel", 2015, 3},
        {"B002", "Laskar_Pelangi", "Novel", 2010, 2},
        {"B003", "Struktur_Data", "Informatika", 2025, 5},
        {"B004", "Algoritma_Pemrograman", "Informatika", 2024, 2},
        {"B005", "Biografi_BJ_Habibie", "Biografi", 1999, 1},
        {"B006", "Aljabar_Linear_dan_Matriks", "Matematika", 2020, 0},
        {"B007", "Literatur_Inggris_I", "Bahasa", 2016, 0},
        {"B008", "Bulan", "Novel", 2018, 2},
        {"B009", "Negeri_Para_Bedebah", "Novel", 2017, 1},
        {"B010", "Jaringan_Komputer", "Informatika", 2012, 0},
    };

    infotype_peminjam listPeminjam[5] = {
        {"P001", "Ani", 0, 24},
        {"P002", "Budi", 0, 18},
        {"P003", "Firman", 0, 16},
        {"P004", "Siti", 0, 19},
        {"P005", "Rahma", 0, 20},
    };

    string listRelasiBuku[5] = {"B001", "B001", "B005", "B003", "B003"};
    string listRelasiPeminjam[5] = {"P001", "P002", "P001", "P005", "P002"};

    // Inserting the hardcoded books, borrowers, and the relations
    for (int i = 0; i < 10; i++) {
        insertLastBuku(LB, alokasiBuku(listBuku[i]));
    }
    for (int i = 0; i < 5; i++) {
        insertLastPeminjam(LP, alokasiPeminjam(listPeminjam[i]));
    }
    for (int i = 0; i < 5; i++) {
        adrBuku B = findBuku(LB, listRelasiBuku[i]);
        adrPeminjam P = findPeminjam(LP, listRelasiPeminjam[i]);

        adrRelasi newR = new elmRelasi;
        newR->child = P;
        newR->next = nullptr;
        insertFirstRelasi(B, newR);
        B->info.stok--;
    }

    int pil = -1;
    while (pil != 0) {
        system("cls"); // Clear the CMD from previous output
        showMenu();
        cin >> pil;

        system("cls");
        switch (pil) {
            case 1: addBuku(LB, buku); break;                       // a. Insert element parent                                                     (fazli)
            case 2: addPeminjam(LP, peminjam); break;               // b. Insert element child                                                      (fazli)
            case 3: addRelasi(LB, LP); break;                       // c. Insert element relation                                                   (fazli)
            case 4: showAllBuku(LB); break;                         // j. Show all data di List Parent                                              (fazli)
            case 5: showAllPeminjam(LP); break;                     // k. Show all data di List Child                                               (fazli)
            case 6: showBukuWithPeminjam(LB, LP); break;            // o. Show data parent yang berelasi dengan child tertentu                      (rafi)
            case 7: showPeminjamWithBuku(LB, LP); break;            // l. Show data child dari parent tertentu                                      (rafi)
            case 8: showAllBukuWithPeminjam(LB, LP); break;         // m. Show setiap data parent beserta data child yang berelasi dengannya        (rafi)
            case 9: showAllPeminjamWithBuku(LB, LP); break;         // n. Show data child beserta data parent yang masing-masing child miliki       (rafi)
            case 10: deleteBuku(LB); break;                         // d. Delete element parent                                                     (fazli)
            case 11: deletePeminjam(LB, LP); break;                 // e. Delete element child                                                      (rafi)
            case 12: deleteRelasi(LB, LP); break;                   // f. Delete element relation                                                   (rafi)
            case 13: findMenuBuku(LB); break;                       // g. Find element Parent                                                       (fazli)
            case 14: findMenuPeminjam(LP); break;                   // h. Find element child                                                        (fazli)
            case 15: findMenuRelasi(LB, LP); break;                 // i. Find element relation                                                     (rafi)
            case 16: countMenuRelationBuku(LB); break;              // p. Count relation dari setiap element parent                                 (sarah)
            case 17: countMenuRelationPeminjam(LB, LP); break;      // q. Count relation yang dimiliki oleh child tertentu                          (sarah)
            case 18: countMenuPeminjamTidakMeminjam(LP, LB); break; // r. Count element child yang tidak memiliki relasi                            (sarah)
            case 19: menuEditRelasi(LB, LP); break;                 // s. Edit relasi /mengganti child dari parent tertentu                         (fazli)
            case 20: menuUpdateStokBuku(LB); break;                 // Fitur tambahan                                                               (sarah)
            case 21: menuUpdateNamaPeminjam(LP); break;             // Fitur tambahan                                                               (sarah)
            // case umum
            case 0: break;
            default:
                doubleMsgBox("  Pilihan tidak ada, silahkan cari yang lain  ");
                getOUT();
        }
    }

    system("cls");
    doubleMsgBox("                 Terima Kasih                 ");
    return 0;
}
