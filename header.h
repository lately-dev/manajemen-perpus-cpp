#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED

using namespace std;

// Identification of the elements itself
struct buku {
    string id;
    string judul;
    string genre;
    int tahun;
    int stok;
};

struct peminjam {
    string id;
    string nama;
    bool status; //
    int umur;
};

typedef buku infotype_buku;
typedef peminjam infotype_peminjam;

typedef struct elmBuku *adrBuku;
typedef struct elmPeminjam *adrPeminjam;
typedef struct elmRelasi *adrRelasi;

// Books, borrower and relation element to construct
struct elmPeminjam {
    infotype_peminjam info;
    adrPeminjam next;
};

struct elmRelasi {
    adrRelasi next;
    adrPeminjam child;
};

struct elmBuku {
    infotype_buku info;
    adrRelasi relasi;
    adrBuku prev;
    adrBuku next;
};

// SLL and DLL
struct ListPeminjam {
    adrPeminjam first;
};

struct ListBuku {
    adrBuku first;
    adrBuku last;
};

// Create and Allocation Element
void createListBuku(ListBuku &L);
void createListPeminjam(ListPeminjam &L);
adrBuku alokasiBuku(infotype_buku data);
adrPeminjam alokasiPeminjam(infotype_peminjam data);
adrRelasi alokasiRelasi(adrPeminjam R);

// Insert procedures
void insertLastBuku(ListBuku &L, adrBuku B);
void insertLastPeminjam(ListPeminjam &L, adrPeminjam P);
void insertFirstRelasi(adrBuku B, adrRelasi R);

// Delete procedures
void deleteFirstBuku(ListBuku &L, adrBuku &B);
void deleteLastBuku(ListBuku &L, adrBuku &B);
void deleteAfterBuku(ListBuku &L, adrBuku Prec, adrBuku &B);

void deleteFirstPeminjam(ListPeminjam &L, adrPeminjam &P);
void deleteLastPeminjam(ListPeminjam &L, adrPeminjam &P);
void deleteAfterPeminjam(ListPeminjam &L, adrPeminjam Prec, adrPeminjam &P); // Perbaikan param

void deleteFirstRelasi(adrBuku B, adrRelasi &R);
void deleteLastRelasi(adrBuku B, adrRelasi &R);
void deleteAfterRelasi(adrRelasi Prec, adrRelasi &R);

void deleteBuku(ListBuku &L);
void deletePeminjam(ListBuku LB, ListPeminjam &LP);
void deleteRelasi(ListBuku &LB, ListPeminjam &LP);

// Add procedures
void addBuku(ListBuku &L, infotype_buku buku);
void addPeminjam(ListPeminjam &L, infotype_peminjam peminjam);
void addRelasi(ListBuku &LB, ListPeminjam &LP);

// Edit procedures
void updateStokBuku(adrBuku b, int stokBaru);
void updateNamaPeminjam(adrPeminjam p, string namaBaru);

void menuEditRelasi(ListBuku &LB, ListPeminjam LP);
void menuUpdateStokBuku(ListBuku &LB);
void menuUpdateNamaPeminjam(ListPeminjam &LP);

// Find procedures
adrBuku findBuku(ListBuku L, string id);
adrPeminjam findPeminjam(ListPeminjam L, string id);
adrRelasi findRelasi(adrBuku P, string idPeminjam);

void findMenuBuku(ListBuku L);
void findMenuPeminjam(ListPeminjam L);
void findMenuRelasi(ListBuku LB, ListPeminjam LP);

// Count procedures
int countRelationBuku(ListBuku L, adrBuku P);
int countRelationPeminjam(ListPeminjam L, adrPeminjam P);
int countPeminjamTidakMeminjam(ListPeminjam LP, ListBuku LB);

void countMenuRelationBuku(ListBuku L);
void countMenuRelationPeminjam(ListBuku LB, ListPeminjam LP);
void countMenuPeminjamTidakMeminjam(ListPeminjam LP, ListBuku LB);

// Show procedures
void showAllBuku(ListBuku L);
void showAllPeminjam(ListPeminjam L);
void showBukuWithPeminjam(ListBuku LB, ListPeminjam LP);
void showPeminjamWithBuku(ListBuku LB, ListPeminjam LP);
void showAllBukuWithPeminjam(ListBuku LB, ListPeminjam LP);
void showAllPeminjamWithBuku(ListBuku LB, ListPeminjam LP);

// More UI elements
void showMenu();
void msgBox(string msg);
void doubleMsgBox(string msg);
bool getOUT();

#endif // HEADER_H_INCLUDED
