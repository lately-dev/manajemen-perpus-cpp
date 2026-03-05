#include <iostream>
#include "header.h"

using namespace std;

void showMenu() {
    // I.S. : -
    // F.S. : Menu utama perpustakaan ditampilkan ke layar
    cout << "╔═════════════════════════════════════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║                                         MENU PERPUSTAKAAN                                       ║" << endl;
    cout << "║                Oleh Fazli Rabbi, Achmad Rafi Dwiyandar dan Sarah Nur Aqilah Tanjung             ║" << endl;
    cout << "╠════════════════════════════════════════════════╦════════════════════════════════════════════════╣" << endl;
    cout << "║      TAMBAH BUKU, PEMINJAM DAN MEMINJAM        ║            CARI BUKU ATAU PEMINJAM             ║" << endl;
    cout << "╟────────────────────────────────────────────────╫────────────────────────────────────────────────╢" << endl;
    cout << "║ 1. Tambah Buku (Insert Last)                   ║ 13. Cari Buku (Parent)                         ║" << endl;
    cout << "║ 2. Tambah Peminjam (Insert Last)               ║ 14. Cari Peminjam (Child)                      ║" << endl;
    cout << "║ 3. Pinjam Buku (Add Relation)                  ║ 15. Cek Status Pinjaman (Find Relation)        ║" << endl;
    cout << "╟────────────────────────────────────────────────╫────────────────────────────────────────────────╢" << endl;
    cout << "║            LIHAT BUKU ATAU PEMINJAM            ║           HITUNG BUKU ATAU PEMINJAM            ║" << endl;
    cout << "╟────────────────────────────────────────────────╫────────────────────────────────────────────────╢" << endl;
    cout << "║ 4. Lihat List Buku (Parent)                    ║ 16. Hitung Jumlah Peminjam dari Buku tertentu  ║" << endl;
    cout << "║ 5. Lihat List Peminjam (Child)                 ║ 17. Hitung Jumlah Buku dari Peminjam tertentu  ║" << endl;
    cout << "║ 6. Lihat List Buku dari Peminjam tertentu      ║ 18. Hitung Jumlah yang tidak meminjam Buku     ║" << endl;
    cout << "║ 7. Lihat List Peminjam dari Buku tertentu      ╟────────────────────────────────────────────────╢" << endl;
    cout << "║ 8. Lihat List Buku beserta Peminjamnya         ║            EDIT BUKU ATAU PEMINJAM             ║" << endl;
    cout << "║ 9. Lihat List Peminjam beserta Bukunya         ╟────────────────────────────────────────────────╢" << endl;
    cout << "╟────────────────────────────────────────────────╢ 19. Ganti Peminjam Buku (Edit Relation)        ║" << endl;
    cout << "║            HAPUS BUKU ATAU PEMINJAM            ║ 20. Update Stok Buku                           ║" << endl;
    cout << "╟────────────────────────────────────────────────╢ 21. Update Nama Peminjam                       ║" << endl;
    cout << "║ 10. Hapus Buku (Parent)                        ╟────────────────────────────────────────────────╢" << endl;
    cout << "║ 11. Hapus Peminjam (Child)                     ║                     LAINNYA                    ║" << endl;
    cout << "║ 12. Pengembalian Buku (Delete Relation)        ╟────────────────────────────────────────────────╢" << endl;
    cout << "║                                                ║ 0. Keluar                                      ║" << endl;
    cout << "╚════════════════════════════════════════════════╩════════════════════════════════════════════════╝" << endl;
    cout << "Masukkan Pilihan: ";
}

void doubleMsgBox(string msg) {
    // I.S. : -
    // F.S. : Pesan msg ditampilkan ke layar dalam kotak dengan border ganda
    cout << "╔══════════════════════════════════════════════╗" << endl;
    cout << "║" << msg << "║" << endl;
    cout << "╚══════════════════════════════════════════════╝" << endl;
}

void msgBox(string msg) {
    // I.S. : -
    // F.S. : Pesan msg ditampilkan ke layar dalam kotak dengan border tunggal
    cout << "┌──────────────────────────────────────────────┐" << endl;
    cout << "│" << msg << "│" << endl;
    cout << "└──────────────────────────────────────────────┘" << endl;
}

bool getOUT() {
    // I.S. : -
    // F.S. : Program menunggu user menekan Enter, mengembalikan true
    cout << "Tekan Enter untuk keluar...";
    cin.ignore(); // membersihkan karakter newline sebelumnya
    cin.get();    // tunggu user menekan Enter
    return true;
}

// ADTs section
// Create List section
void createListBuku(ListBuku &L) {
    // I.S. : L sembarang
    // F.S. : L terdefinisi sebagai list kosong dengan first = nullptr dan last = nullptr
    L.first = nullptr;
    L.last = nullptr;
}

void createListPeminjam(ListPeminjam &L) {
    // I.S. : L sembarang
    // F.S. : L terdefinisi sebagai list kosong dengan first = nullptr
    L.first = nullptr;
}

// Allocation section
adrBuku alokasiBuku(infotype_buku data) {
    // I.S. : -
    // F.S. : Mengembalikan pointer ke elemen buku baru dengan info = data, jmlPeminjam = 0, relasi = nullptr, next = nullptr, prev = nullptr
    adrBuku P = new elmBuku;
    P->info = data;
    P->relasi = nullptr;
    P->next = nullptr; P->prev = nullptr;
    return P;
}
adrPeminjam alokasiPeminjam(infotype_peminjam data) {
    // I.S. : -
    // F.S. : Mengembalikan pointer ke elemen peminjam baru dengan info = data, next = nullptr
    adrPeminjam P = new elmPeminjam;
    P->info = data;
    P->next = nullptr;
    return P;
}
adrRelasi alokasiRelasi(adrPeminjam P) {
    // I.S. : P menunjuk elemen peminjam yang valid
    // F.S. : Mengembalikan pointer ke elemen relasi baru dengan child = P, next = nullptr
    adrRelasi R = new elmRelasi;
    R->child = P;
    R->next = nullptr;
    return R;
}

// Insert section
void insertLastBuku(ListBuku &L, adrBuku B) {
    // I.S. : L terdefinisi, mungkin kosong; B menunjuk elemen buku yang valid
    // F.S. : B ditambahkan sebagai elemen terakhir dari list L, pointer prev dan next dari B dan elemen lain diatur sesuai aturan double linked list
    if (L.first == nullptr) {
        L.first = B;
        L.last = B;
    } else {
        B->prev = L.last;
        L.last->next = B;
        L.last = B;
    }
}

void insertLastPeminjam(ListPeminjam &L, adrPeminjam P) {
    // I.S. : L terdefinisi, mungkin kosong; P menunjuk elemen peminjam yang valid
    // F.S. : P ditambahkan sebagai elemen terakhir dari list L
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrPeminjam Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertFirstRelasi(adrBuku B, adrRelasi R) {
    // I.S. : B menunjuk elemen buku yang valid; R menunjuk elemen relasi yang valid
    // F.S. : R ditambahkan sebagai relasi pertama dari buku B
    if (B->relasi == nullptr) {
        B->relasi = R;
    } else {
        R->next = B->relasi;
        B->relasi = R;
    }
}

// Delete procedures
void deleteFirstBuku(ListBuku &L, adrBuku &B) {
    // I.S. : L tidak kosong
    // F.S. : Elemen pertama list L dihapus dari list, B menunjuk elemen yang dihapus, pointer next dan prev dari B di-set nullptr
    B = L.first;
    if (L.first != L.last) {
        L.first = L.first->next;
        L.first->prev = nullptr;
        B->next = nullptr;
    } else {
        L.first = nullptr;
        L.last = nullptr;
    }
}

void deleteLastBuku(ListBuku &L, adrBuku &B) {
    // I.S. : L tidak kosong
    // F.S. : Elemen terakhir list L dihapus dari list, B menunjuk elemen yang dihapus, pointer next dan prev dari B di-set nullptr
    B = L.last;
    if (L.first != L.last) {
        L.last = L.last->prev;
        L.last->next = nullptr;
        B->prev = nullptr;
    } else {
        L.first = nullptr;
        L.last = nullptr;
    }
}

void deleteAfterBuku(ListBuku &L, adrBuku Prec, adrBuku &B) {
    // I.S. : L tidak kosong, Prec menunjuk elemen yang valid dan bukan elemen terakhir
    // F.S. : Elemen setelah Prec dihapus dari list L, B menunjuk elemen yang dihapus, pointer next dan prev dari B di-set nullptr, hubungan pointer diatur ulang
    B = Prec->next;
    Prec->next = B->next;
    if (B->next != nullptr) {
        B->next->prev = Prec;
    } else {
        L.last = Prec;
    }
    B->next = nullptr;
    B->prev = nullptr;
}

void deleteFirstPeminjam(ListPeminjam &L, adrPeminjam &P) {
    // I.S. : L tidak kosong
    // F.S. : Elemen pertama list L dihapus dari list, P menunjuk elemen yang dihapus, pointer next dari P di-set nullptr
    P = L.first;
    if (L.first->next == nullptr) {
        L.first = nullptr;
    } else {
        L.first = L.first->next;
        P->next = nullptr;
    }
}

void deleteLastPeminjam(ListPeminjam &L, adrPeminjam &P) {
    // I.S. : L tidak kosong
    // F.S. : Elemen terakhir list L dihapus dari list, P menunjuk elemen yang dihapus, pointer next dari P di-set nullptr
    P = L.first;
    adrPeminjam Prev = nullptr;
    while (P->next != nullptr) {
        Prev = P;
        P = P->next;
    }

    if (Prev == nullptr) {
        L.first = nullptr;
    } else {
        Prev->next = nullptr;
    }
}

void deleteAfterPeminjam(ListPeminjam &L, adrPeminjam Prec, adrPeminjam &P) {
    // I.S. : L tidak kosong, Prec menunjuk elemen yang valid dan bukan elemen terakhir
    // F.S. : Elemen setelah Prec dihapus dari list L, P menunjuk elemen yang dihapus, pointer next dari P di-set nullptr
    P = Prec->next;
    Prec->next = P->next;
    P->next = nullptr;
}

void deleteFirstRelasi(adrBuku B, adrRelasi &R) {
    // I.S. : B menunjuk buku yang memiliki minimal satu relasi
    // F.S. : Relasi pertama dari buku B dihapus dari list relasi, R menunjuk relasi yang dihapus, pointer next dari R di-set nullptr
    R = B->relasi;
    if (R->next == nullptr) {
        B->relasi = nullptr;
    } else {
        B->relasi = R->next;
        R->next = nullptr;
    }
}

void deleteLastRelasi(adrBuku B, adrRelasi &R) {
    // I.S. : L menunjuk buku yang valid
    // F.S. : Jika L tidak memiliki relasi, R = nullptr; jika B memiliki relasi, relasi terakhir dihapus dan R menunjuk relasi yang dihapus
    if (B->relasi == nullptr) {
        R = nullptr;
    } else if (B->relasi->next == nullptr) {
        deleteFirstRelasi(B, R);
    } else {
        adrRelasi Q = B->relasi;
        while (Q->next->next != nullptr) {
            Q = Q->next;
        }
        R = Q->next;       // R menunjuk relasi terakhir
        Q->next = nullptr; // Q menjadi relasi terakhir baru
    }
}

void deleteAfterRelasi(adrRelasi Prec, adrRelasi &R) {
    // I.S. : Prec menunjuk relasi yang valid dan bukan relasi terakhir
    // F.S. : Relasi setelah Prec dihapus dari list, R menunjuk relasi yang dihapus, pointer next dari R di-set nullptr
    R = Prec->next;
    Prec->next = R->next;
    R->next = nullptr;
}

// Find prodecures
adrBuku findBuku(ListBuku L, string id) {
    // I.S. : L terdefinisi, mungkin kosong
    // F.S. : Mengembalikan pointer ke elemen buku dengan info.id = id jika ditemukan, atau nullptr jika tidak ditemukan
    adrBuku B = L.first;
    while (B != nullptr) {
        if (B->info.id == id) {
            return B;
        }
        B = B->next;
    }
    return nullptr;
}

adrPeminjam findPeminjam(ListPeminjam L, string id) {
    // I.S. : L terdefinisi, mungkin kosong
    // F.S. : Mengembalikan pointer ke elemen peminjam dengan info.id = id jika ditemukan, atau nullptr jika tidak ditemukan
    adrPeminjam P = L.first;
    while (P != nullptr) {
        if (P->info.id == id) return P;
        P = P->next;
    }
    return nullptr;
}

adrRelasi findRelasi(adrBuku B, string idPeminjam) {
    // I.S. : B menunjuk buku yang valid
    // F.S. : Mengembalikan pointer ke relasi yang child->info.id = idPeminjam jika ditemukan, atau nullptr jika tidak ditemukan
    adrRelasi R = B->relasi;
    while (R != nullptr) {
        if (R->child->info.id == idPeminjam) { return R; }
        R = R->next;
    }
    return nullptr;
}

// Menus section
// Add books, borrower, or relation
void addBuku(ListBuku &L, infotype_buku buku) {
    // I.S. : L terdefinisi, mungkin kosong
    // F.S. : User diminta input data buku (id, judul, genre, tahun, stok); jika id belum ada dalam list maka buku baru ditambahkan ke akhir list L dengan jmlPeminjam = 0; pesan sukses/gagal ditampilkan; program menunggu Enter
    doubleMsgBox("                 Tambah Buku                  ");
    cout << "ID    : "; cin >> buku.id;
    cout << "Judul : "; cin >> buku.judul;
    cout << "Genre : "; cin >> buku.genre;
    cout << "Tahun : "; cin >> buku.tahun;
    cout << "Stok  : "; cin >> buku.stok;

    if (buku.tahun < 0) { buku.tahun = 0; }
    if (buku.stok < 0) { buku.stok = 0; }
    cout << endl;
    if (findBuku(L, buku.id) == nullptr) {
        insertLastBuku(L, alokasiBuku(buku));
        msgBox("         ✓ Buku berhasil ditambahkan!         ");
    } else {
        msgBox("             ⃠  ID Buku sudah ada!             ");
    }
    getOUT();
}

void addPeminjam(ListPeminjam &L, infotype_peminjam peminjam) {
    // I.S. : L terdefinisi, mungkin kosong
    // F.S. : User diminta input data peminjam (id, nama, umur); jika id belum ada dalam list maka peminjam baru ditambahkan ke akhir list L dengan status = false; pesan sukses/gagal ditampilkan; program menunggu Enter
    doubleMsgBox("               Tambah Peminjam                ");
    cout << "ID    : "; cin >> peminjam.id;
    cout << "Nama  : "; cin >> peminjam.nama;
    cout << "Umur  : "; cin >> peminjam.umur;
    peminjam.status = false ;

    if (peminjam.umur < 1) { peminjam.umur = 1; }
    cout << endl;
    if (findPeminjam(L, peminjam.id) == nullptr) {
        insertLastPeminjam(L, alokasiPeminjam(peminjam));
        msgBox("       ✓ Peminjam berhasil didaftarkan!       ");
    } else {
        msgBox("           ⃠  ID Peminjam sudah ada!           ");
    }
    getOUT();
}

void addRelasi(ListBuku &LB, ListPeminjam &LP) {
    // I.S. : LB dan LP terdefinisi, mungkin kosong
    // F.S. : User diminta input id buku dan id peminjam; jika keduanya ditemukan, stok buku > 0, dan belum ada relasi yang sama, maka relasi baru dibuat dan ditambahkan sebagai relasi pertama dari buku, stok buku berkurang 1; pesan sukses/gagal ditampilkan; program menunggu Enter
    string idBuku, idPeminjam;

    doubleMsgBox("          Pinjam Buku (Add Relation)          ");
    cout << "ID Buku    : "; cin >> idBuku;
    cout << "ID Peminjam: "; cin >> idPeminjam;
    adrBuku B = findBuku(LB, idBuku);
    adrPeminjam P = findPeminjam(LP, idPeminjam);

    cout << endl;
    if (B == nullptr) {
        msgBox("   ⃠  Tidak ditemukan buku dengan ID tersebut  ");
    } else if (P == nullptr) {
        msgBox("   ⃠  Tidak ditemukan peminjam dengan ID tsb.  ");
    } else {
        if (B->info.stok > 0) {
            adrRelasi R = B->relasi;

            if (findRelasi(B, idPeminjam) != nullptr) {
                msgBox("     ⃠  Peminjam sedang meminjam buku ini!     ");
            } else {
                adrRelasi newR = new elmRelasi;
                newR->child = P;
                newR->next = nullptr;

                insertFirstRelasi(B, newR);
                B->info.stok--;

                msgBox("           ✓ Peminjaman berhasil!             ");
            }

        } else {
        msgBox("              ⃠  Stok buku habis               ");
        }
    }
    getOUT();
}

// Show books, borrower, etc.
void showAllBuku(ListBuku L) {
    // I.S. : L terdefinisi, mungkin kosong
    // F.S. : Header ditampilkan; jika L tidak kosong, semua data buku (id, judul, genre, tahun, stok) ditampilkan ke layar; jika L kosong, pesan "Kosong" ditampilkan; program menunggu Enter
    adrBuku B = L.first;

    doubleMsgBox("           Lihat List Buku (Parent)           ");

    if (B != nullptr) {
        while (B != nullptr) {
            cout << "ID    : " << B->info.id << endl;
            cout << "Judul : " << B->info.judul << endl;
            cout << "Genre : " << B->info.genre << endl;
            cout << "Tahun : " << B->info.tahun << endl;
            cout << "Stok  : " << B->info.stok<< endl;
            cout << "───────────────────────────────────────────────" << endl;

            B = B->next;
        }
    } else {
        cout << endl; msgBox("                  ⃠  Kosong :(                 ");
    }
    getOUT();
}

void showAllPeminjam(ListPeminjam L) {
    // I.S. : L terdefinisi, mungkin kosong
    // F.S. : Header ditampilkan; jika L tidak kosong, semua data peminjam (id, nama, umur) ditampilkan ke layar; jika L kosong, pesan "Kosong" ditampilkan; program menunggu Enter
    adrPeminjam P = L.first;

    doubleMsgBox("          Lihat List Peminjam (Child)         ");
    if (P != nullptr) {
      while (P != nullptr) {
            cout << "ID    : " << P->info.id << endl;
            cout << "Nama  : " << P->info.nama << endl;
            cout << "Umur  : " << P->info.umur << endl;
            cout << "───────────────────────────────────────────────" << endl;

            P = P->next;
        }
    } else {
        cout << endl; msgBox("                  ⃠  Kosong :(                 ");
    }
    getOUT();
}

void showBukuWithPeminjam(ListBuku LB, ListPeminjam LP) {
    // I.S. : LB dan LP terdefinisi, mungkin kosong
    // F.S. : User diminta input id peminjam; jika peminjam ditemukan, ditampilkan semua buku yang dipinjam oleh peminjam tersebut (dengan menelusuri semua
    //        relasi); jika tidak ditemukan atau tidak meminjam, pesan yang sesuai ditampilkan; program menunggu Enter
    string idPeminjam;

    doubleMsgBox("       Lihat Buku dari Peminjam (Child)       ");
    cout << "Masukkan ID Peminjam: ";
    cin >> idPeminjam;

    adrPeminjam P = findPeminjam(LP, idPeminjam);

    if (P != nullptr) {
        cout << "\nBuku yang dipinjam oleh " << P->info.nama << ":" << endl;
        cout << "───────────────────────────────────────────────" << endl;
        bool ada = false;

        adrBuku B = LB.first;
        while (B != nullptr) {
            adrRelasi R = B->relasi;
            while (R != nullptr) {
                if (R->child == P) {
                    cout << "- [" << B->info.id << "] " << B->info.judul << endl;
                    ada = true;
                }
                R = R->next;
            }
            B = B->next;
        }
        if (!ada) {
            cout << "  (Tidak ada buku yang dipinjam)" << endl;
        }
        cout << "───────────────────────────────────────────────" << endl;
    } else {
        cout << endl; msgBox("   ⃠  Tidak ditemukan peminjam dengan ID tsb.  ");
    }
    getOUT();
}

void showPeminjamWithBuku(ListBuku LB, ListPeminjam LP) {
    // I.S. : LB dan LP terdefinisi, mungkin kosong
    // F.S. : User diminta input id buku; jika buku ditemukan, ditampilkan semua peminjam yang meminjam buku tersebut (dari list relasi buku); jika tidak
    //        ditemukan atau belum dipinjam, pesan yang sesuai ditampilkan; program menunggu Enter
    string idBuku;

    doubleMsgBox("       Lihat Peminjam dari Buku (Parent)      ");
    cout << "Masukkan ID Buku: ";
    cin >> idBuku;

    adrBuku B = findBuku(LB, idBuku);
    if (B != nullptr) {
        cout << "\nPeminjam buku '" << B->info.judul << "':" << endl;
        cout << "───────────────────────────────────────────────" << endl;

        adrRelasi R = B->relasi;
        if (R == nullptr) {
            cout << "  (Belum ada yang meminjam)" << endl;
        } else {
            while (R != nullptr) {
                cout << "- [" << R->child->info.id << "] " << R->child->info.nama << endl;
                R = R->next;
            }
        }
        cout << "───────────────────────────────────────────────" << endl;
    } else {
        cout << endl; msgBox("   ⃠  Tidak ditemukan buku dengan ID tersebut  ");
    }
    getOUT();
}

void showAllBukuWithPeminjam(ListBuku LB, ListPeminjam LP) {
    // I.S. : LB dan LP terdefinisi, mungkin kosong
    // F.S. : Header ditampilkan; jika LB tidak kosong, ditampilkan semua buku beserta nama-nama peminjamnya (dari list relasi tiap buku), jika buku belum
    //        dipinjam ditampilkan "(Kosong/Tersedia)"; jika LB kosong, pesan "List Buku Kosong" ditampilkan; program menunggu Enter
    adrBuku B = LB.first;

    doubleMsgBox("        List Buku Beserta Peminjamnya         ");

    if (B == nullptr) {
        msgBox("          ⃠  List Buku Kosong!             ");
    } else {
        while (B != nullptr) {
            cout << "Buku: [" << B->info.id << "] " << B->info.judul << endl;

            adrRelasi R = B->relasi;
            if (R == nullptr) {
                cout << "   -> (Kosong)" << endl;
            } else {
                while (R != nullptr) {
                    cout << "   -> Dipinjam: [" << R->child->info.id << "] " << R->child->info.nama << endl;
                    R = R->next;
                }
            }
            cout << "───────────────────────────────────────────────" << endl;
            B = B->next;
        }
    }
    getOUT();
}

void showAllPeminjamWithBuku(ListBuku LB, ListPeminjam LP) {
    // I.S. : LB dan LP terdefinisi, mungkin kosong
    // F.S. : Header ditampilkan; jika LP tidak kosong, ditampilkan semua peminjam beserta judul-judul buku yang dipinjam (dengan menelusuri semua relasi
    //        di LB), jika peminjam tidak meminjam buku ditampilkan "(Tidak ada pinjaman)"; jika LP kosong, pesan "List Peminjam Kosong" ditampilkan;
    //        program menunggu Enter
    adrPeminjam P = LP.first;

    doubleMsgBox("        List Peminjam Beserta Bukunya         ");

    if (P != nullptr) {
        while (P != nullptr) {
            cout << "Peminjam: [" << P->info.id << "] " << P->info.nama << endl;
            bool isPinjam = false;

            adrBuku B = LB.first;
            while (B != nullptr) {
                adrRelasi R = B->relasi;
                if (R != nullptr) {
                    while (R != nullptr) {
                        if (R->child == P) {
                            cout << "   -> Buku: [" <<  B->info.id << "] " << B->info.judul << endl;
                            isPinjam = true;
                        }
                        R = R->next;
                    }
                }
                B = B->next;
            }
            if (isPinjam == false) {
                cout << "   -> (Tidak ada pinjaman)" << endl;
            }
            cout << "───────────────────────────────────────────────" << endl;
            P = P->next;
        }
    } else {
        cout << endl; msgBox("        ⃠  List Peminjam Kosong!           ");
    }
    getOUT();
}

// Delete books, borrower, and returning books.
void deleteBuku(ListBuku &L) {
    // I.S. : L terdefinisi, mungkin kosong
    // F.S. : User diminta input id buku; jika buku ditemukan, buku dihapus dari list L (deleteFirst/deleteLast/deleteAfter sesuai posisi); pesan sukses/gagal ditampilkan; program menunggu Enter
    string idHapus;
    adrBuku B;

    doubleMsgBox("             Hapus Buku (Parent)              ");
    cout << "Masukkan ID buku yang akan dihapus: "; cin >> idHapus;

    B = findBuku(L, idHapus);

    cout << endl;
    if (B != nullptr) {
        adrRelasi R = B->relasi;
        while (B->relasi != nullptr) {
            deleteFirstRelasi(B, R);
        }
        if (B == L.first) {
            deleteFirstBuku(L, B);
        } else if (B == L.last) {
            deleteLastBuku(L, B);
        } else {
            deleteAfterBuku(L, B->prev, B);
        }
        msgBox("            ✓ Buku sudah dihapus!             ");
    } else {
        msgBox("   ⃠  Tidak ditemukan buku dengan ID tersebut  ");
    }
    getOUT();
}

void deletePeminjam(ListBuku LB, ListPeminjam &LP) {
    // I.S. : LB dan LP terdefinisi, mungkin kosong
    // F.S. : User diminta input id peminjam; jika peminjam ditemukan, semua relasi yang terkait dengan peminjam di semua buku dihapus terlebih dahulu,
    //        kemudian peminjam dihapus dari list LP (deleteFirst/deleteLast/deleteAfter sesuai posisi); pesan sukses/gagal ditampilkan; program menunggu Enter
    string idHapus;
    adrPeminjam P = LP.first;
    adrPeminjam precP = nullptr;

    doubleMsgBox("           Hapus Peminjam (Child)             ");
    cout << "Masukkan ID peminjam yang akan dihapus: ";
    cin >> idHapus;
    cout << endl;

    while (P != nullptr && P->info.id != idHapus) {
        precP = P;
        P = P->next;
    }
    if (P == nullptr) {
        msgBox("   ⃠  Tidak ditemukan peminjam dengan ID tsb.  ");
    } else {
        adrBuku B = LB.first;
        while (B != nullptr) {
            adrRelasi R = B->relasi;
            adrRelasi PrecR = nullptr;

            while (R != nullptr) {
                if (R->child == P) {
                    adrRelasi tempR = nullptr;

                    if (R == B->relasi) {
                        deleteFirstRelasi(B, tempR);
                        R = B->relasi;
                    } else if (R->next == nullptr) {
                        deleteLastRelasi(B, tempR);
                        R = PrecR->next;
                    } else {
                        deleteAfterRelasi(PrecR, tempR);
                        R = PrecR->next;
                    }
                }else {
                    PrecR = R;
                    R = R->next;
                }
            }
            B = B->next;
        }
        adrPeminjam tempP = nullptr;
        if (P == LP.first) {
            deleteFirstPeminjam(LP, tempP);
        } else if (P->next == nullptr) {
            deleteLastPeminjam(LP, tempP);
        } else {
            deleteAfterPeminjam(LP, precP, tempP);
        }
        msgBox("          ✓ Peminjam sudah dihapus!           ");
    }
    getOUT();
}

void deleteRelasi(ListBuku &LB, ListPeminjam &LP){
    // I.S. : LB dan LP terdefinisi, mungkin kosong
    // F.S. : User diminta input id buku dan id peminjam; jika keduanya ditemukan dan relasi ditemukan, relasi dihapus dari list relasi buku (deleteFirst/
    //        deleteLast/deleteAfter sesuai posisi); pesan sukses/gagal ditampilkan; program menunggu Enter (CATATAN: stok buku TIDAK bertambah kembali)
    string idBuku, idPeminjam;
    adrRelasi R = nullptr;
    adrRelasi temp = nullptr;

    doubleMsgBox("      Pengembalian Buku (Delete Relation)     ");
    cout << "ID Buku    : "; cin >> idBuku;
    cout << "ID Peminjam: "; cin >> idPeminjam;

    adrBuku B = findBuku(LB, idBuku);
    adrPeminjam P = findPeminjam(LP, idPeminjam);

    cout << endl;
    if (B == nullptr) {
        msgBox("   ⃠  Tidak ditemukan buku dengan ID tersebut  ");
    } else if (P == nullptr) {
        msgBox("   ⃠  Tidak ditemukan peminjam dengan ID tsb.  ");
    } else {
        R = findRelasi(B, idPeminjam);

        if (R == nullptr) {
            msgBox("     ⃠  Orang ini tidak meminjam buku tsb.     ");
        } else {
            if (R == B->relasi) {
                deleteFirstRelasi(B, temp);
            } else if (R->next == nullptr) {
                deleteLastRelasi(B, temp);
            } else {
                adrRelasi Prec = B->relasi;
                while (Prec->next != R) {
                    Prec = Prec->next;
                }
                deleteAfterRelasi(Prec, temp);
            }

            msgBox("         ✓ Buku berhasil dikembalikan!        ");
        }
    }
    getOUT();
}

// Find books, borrower, and borrow status.
void findMenuBuku(ListBuku L) {
    // I.S. : L terdefinisi, mungkin kosong
    // F.S. : User diminta input id buku; pesan "ditemukan" atau "tidak ditemukan" ditampilkan sesuai hasil pencarian; program menunggu Enter
    string idCari;

    doubleMsgBox("              Cari Buku (Parent)              ");
    cout << "Masukkan ID buku: "; cin >> idCari;

    cout << endl;
    if (findBuku(L, idCari) != nullptr) {
        msgBox("        ✓ Buku ditemukan dalam list!          ");
    } else {
        msgBox("   ⃠  Tidak ditemukan buku dengan ID tersebut  ");
    }
    getOUT();
}

void findMenuPeminjam(ListPeminjam L) {
    // I.S. : L terdefinisi, mungkin kosong
    // F.S. : User diminta input id peminjam; pesan "ditemukan" atau "tidak ditemukan" ditampilkan sesuai hasil pencarian; program menunggu Enter
    string idCari;

    doubleMsgBox("             Cari Peminjam (Child)            ");
    cout << "Masukkan ID peminjam: "; cin >> idCari;

    cout << endl;
    if (findPeminjam(L, idCari) != nullptr) {
        msgBox("      ✓ Peminjam ditemukan dalam list!        ");
    } else {
        msgBox("   ⃠  Tidak ditemukan peminjam dengan ID tsb.  ");
    }
    getOUT();
}

void findMenuRelasi(ListBuku LB, ListPeminjam LP) {
    // I.S. : LB dan LP terdefinisi, mungkin kosong
    // F.S. : User diminta input id buku dan id peminjam; ditampilkan status apakah peminjam tersebut sedang meminjam buku tersebut ("SEDANG MEMINJAM" atau
    //        "TIDAK MEMINJAM") atau pesan error jika id tidak ditemukan; program menunggu Enter
    string idCariBuku, idCariPeminjam;

    doubleMsgBox("     Cek Status Pinjaman (Find Relation)      ");
    cout << "Masukkan ID Buku    : "; cin >> idCariBuku;
    cout << "Masukkan ID Peminjam: "; cin >> idCariPeminjam;
    cout << endl;

    adrBuku B = findBuku(LB, idCariBuku);
    adrPeminjam P = findPeminjam(LP, idCariPeminjam);


    if (B == nullptr) {
        msgBox("   ⃠  Tidak ditemukan buku dengan ID tersebut  ");
    } else if (P == nullptr) {
        msgBox("   ⃠  Tidak ditemukan peminjam dengan ID tsb.  ");
    } else {
        adrRelasi R = findRelasi(B, idCariPeminjam);

        cout << "───────────────────────────────────────────────" << endl;
        if (R != nullptr) {
            cout << "Status: SEDANG MEMINJAM" << endl;
            cout << "Detail: " << P->info.nama << " sedang meminjam buku " << B->info.judul << endl;
        } else {
            cout << "Status: TIDAK MEMINJAM" << endl;
        }
        cout << "───────────────────────────────────────────────" << endl;
    }

    getOUT();
}

// Count
int countRelationBuku(ListBuku L, adrBuku B){
    // I.S. : L terdefinisi; B mungkin nullptr atau menunjuk buku yang valid
    // F.S. : Mengembalikan jumlah peminjam yang meminjam buku B (jumlah elemen di list relasi B), atau 0 jika B = nullptr
    int hasil = 0;

    if (B == nullptr) {
        return hasil;
    }

    adrRelasi R = B->relasi;

    while (R != nullptr) {
        hasil++;
        R = R->next;
    }
    return hasil;
}

int countRelationPeminjam(ListBuku L, adrPeminjam P){
    // I.S. : L terdefinisi; P mungkin nullptr atau menunjuk peminjam yang valid
    // F.S. : Mengembalikan jumlah buku yang dipinjam oleh peminjam P (dengan menelusuri semua relasi di semua buku dalam L), atau 0 jika P = nullptr
    int hasil = 0;

    if (P == nullptr) {
        return 0;
    }

    adrBuku B = L.first;

    while (B != nullptr) {
        adrRelasi R = B->relasi;
        while (R != nullptr) {
            if (R->child == P) {
                hasil++;
            }
            R = R->next;
        }
        B = B->next;
    }
    return hasil;
}

int countPeminjamTidakMeminjam(ListPeminjam LP, ListBuku LB) {
    // I.S. : LP dan LB terdefinisi, mungkin kosong
    // F.S. : Mengembalikan jumlah peminjam dalam LP yang tidak meminjam buku apapun (tidak memiliki relasi dengan buku manapun di LB)
    int total = 0;
    adrPeminjam P = LP.first;

    while (P != nullptr) {
        bool meminjam = false;
        adrBuku B = LB.first;

        while (B != nullptr) {
            adrRelasi R = B->relasi;

            while (R != nullptr) {
                if (R->child == P) {
                    meminjam = true;   // tandai saja
                }
                R = R->next;
            }
            B = B->next;
        }

        if (!meminjam) {
            total++;
        }
        P = P->next;
    }
    return total;
}

void countMenuRelationBuku(ListBuku L) {
    // I.S. : L terdefinisi, mungkin kosong
    // F.S. : User diminta input id buku; jika buku ditemukan, ditampilkan jumlah peminjam yang meminjam buku tersebut; jika tidak ditemukan, pesan error ditampilkan; program menunggu Enter
    string idCari;

    doubleMsgBox("   Hitung Jumlah Peminjam dari Buku tertentu  ");
    cout << "Masukkan ID Buku: "; cin >> idCari;

    adrBuku B = findBuku(L, idCari);

    cout << endl;
    if (B == nullptr) {
        msgBox("   ⃠  Tidak ditemukan buku dengan ID tersebut  ");
    } else {
        cout << "───────────────────────────────────────────────" << endl;
        cout << "Jumlah peminjam buku ini: " << countRelationBuku(L, B) << endl;
        cout << "───────────────────────────────────────────────" << endl;
    }
    getOUT();
}

void countMenuRelationPeminjam(ListBuku LB, ListPeminjam LP) {
    // I.S. : LB dan LP terdefinisi, mungkin kosong
    // F.S. : User diminta input id peminjam; jika peminjam ditemukan, ditampilkan jumlah buku yang dipinjam oleh peminjam tersebut; jika tidak ditemukan, pesan error ditampilkan; program menunggu Enter
    string idCari;

    doubleMsgBox("   Hitung Jumlah Buku dari Peminjam tertentu  ");
    cout << "Masukkan ID Peminjam: "; cin >> idCari;

    adrPeminjam P = findPeminjam(LP, idCari);

    cout << endl;
    if (P == nullptr) {
        msgBox("   ⃠  Tidak ditemukan peminjam dengan ID tsb.  ");
    } else {
        cout << "───────────────────────────────────────────────" << endl;
        cout << "Jumlah buku yang dipinjam: " << countRelationPeminjam(LB, P) << endl;
        cout << "───────────────────────────────────────────────" << endl;
    }
    getOUT();
}

void countMenuPeminjamTidakMeminjam(ListPeminjam LP, ListBuku LB) {
    // I.S. : LP dan LB terdefinisi, mungkin kosong
    // F.S. : Header ditampilkan; ditampilkan jumlah total peminjam yang tidak meminjam buku apapun; program menunggu Enter
    int hasil = countPeminjamTidakMeminjam(LP, LB);

    doubleMsgBox("     Hitung Jumlah yang tidak meminjam Buku   ");
    cout << endl;
    cout << "───────────────────────────────────────────────" << endl;
    cout << "Jumlah peminjam yang tidak meminjam buku: "<< hasil << endl;
    cout << "───────────────────────────────────────────────" << endl;
    getOUT();
}

// Edit buku atau peminjam
void updateStokBuku(adrBuku B, int stokBaru) {
    // I.S. : B menunjuk buku yang valid
    // F.S. : Nilai B->info.stok diubah menjadi stokBaru
    if (stokBaru < 0) {
        B->info.stok = 0;
    } else {
        B->info.stok = stokBaru;
    }
}

void updateNamaPeminjam(adrPeminjam P, string namaBaru){
    // I.S. : P menunjuk peminjam yang valid
    // F.S. : Nilai P->info.nama diubah menjadi namaBaru
    P->info.nama = namaBaru;
}

void menuEditRelasi(ListBuku &LB, ListPeminjam LP) {
    // I.S. : LB dan LP terdefinisi, mungkin kosong
    // F.S. : User diminta input id buku, id peminjam lama, dan id peminjam baru; jika buku ditemukan, peminjam lama dan baru ditemukan, dan relasi lama ada, maka relasi lama dihapus (deleteFirst/deleteLast/deleteAfter sesuai posisi)
    //        dan relasi baru dibuat dengan peminjam baru sebagai relasi pertama dari buku; pesan sukses/gagal ditampilkan; program menunggu Enter
    string idBuku, idPeminjam, idPeminjamBaru;
    adrBuku B;
    adrPeminjam pLama, pBaru;

    doubleMsgBox("       Ganti Peminjam Buku (Edit Relation)    ");
    cout << "Masukkan ID Buku          : "; cin >> idBuku;
    cout << "Masukkan ID Peminjam Lama : "; cin >> idPeminjam;
    cout << "Masukkan ID Peminjam Baru : "; cin >> idPeminjamBaru;

    B = findBuku(LB, idBuku);
    pLama = findPeminjam(LP, idPeminjam);
    pBaru = findPeminjam(LP, idPeminjamBaru);

    if (B == nullptr) {
        msgBox("   ⃠  Tidak ditemukan buku dengan ID tersebut  ");
    } else if (pLama == nullptr) {
        msgBox("   ⃠  Tidak ditemukan peminjam dengan ID tsb.  ");
    } else if (pBaru == nullptr) {
        msgBox("   ⃠  Tidak ditemukan peminjam dengan ID tsb.  ");
    } else {
        if (findRelasi(B, idPeminjam) == nullptr) {
            msgBox("            ⃠  Relasi tidak ditemukan          ");
        } else {
            adrRelasi prev = nullptr;
            adrRelasi curr = B->relasi;

            while (curr != nullptr && curr->child != pLama) {
                prev = curr;
                curr = curr->next;
            }

            if (prev == nullptr) {
                deleteFirstRelasi(B, curr);
            } else if (curr->next == nullptr) {
                deleteLastRelasi(B, curr);
            } else {
                deleteAfterRelasi(prev, curr);
            }

            adrRelasi newR = new elmRelasi;
            newR->child = pBaru;
            newR->next = nullptr;

            insertFirstRelasi(B, newR);

            msgBox("           ✓ Relasi sudah di edit!            ");
        }
    }
    getOUT();
}

void menuUpdateStokBuku(ListBuku &LB) {
    // I.S. : LB terdefinisi, mungkin kosong
    // F.S. : User diminta input id buku dan stok baru; jika buku ditemukan maka stok buku diupdate menggunakan updateStokBuku(); pesan sukses/gagal ditampilkan; program menunggu Enter
    string id;
    int stokBaru;

    doubleMsgBox("               Update Stok Buku               ");
    cout << "Masukkan ID Buku: "; cin >> id;

    adrBuku B = findBuku(LB, id);
    if (B == nullptr) {
        msgBox("   ⃠  Tidak ditemukan buku dengan ID tersebut  ");
    } else {
        cout << "Masukkan stok baru: ";
        cin >> stokBaru;
        updateStokBuku(B, stokBaru);
        msgBox("       ✓ Stok buku berhasil diupdate!         ");
    }
    getOUT();
}

void menuUpdateNamaPeminjam(ListPeminjam &LP) {
    // I.S. : LP terdefinisi, mungkin kosong
    // F.S. : User diminta input id peminjam dan nama baru; jika peminjam ditemukan maka nama peminjam diupdate menggunakan updateNamaPeminjam(); pesan sukses/gagal ditampilkan; program menunggu Enter
    string id, namaBaru;

    doubleMsgBox("            Update Nama Peminjam              ");
    cout << "Masukkan ID Peminjam: "; cin >> id;

    adrPeminjam P = findPeminjam(LP, id);
    if (P == nullptr) {
        msgBox("   ⃠  Tidak ditemukan peminjam dengan ID tsb.  ");
    } else {
        cout << "Masukkan nama baru: ";
        cin >> namaBaru;
        updateNamaPeminjam(P, namaBaru);
        msgBox("     ✓ Nama peminjam berhasil diupdate!       ");
    }
    getOUT();
}

