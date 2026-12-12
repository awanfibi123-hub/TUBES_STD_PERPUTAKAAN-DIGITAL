#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;


typedef struct elemenAnggota *adrAnggota;
typedef struct elemenBuku *adrBuku;

struct Anggota {
    string idAnggota;
    string namaAnggota;
    string prodi;
};

struct Buku {
    string idBuku;
    string judulBuku;
    string penulis;
    string kategori;
    string status;
};

struct elemenAnggota {
    Anggota info;
    adrAnggota next;
    adrAnggota prev;
    adrBuku firstBuku;
};

struct elemenBuku {
    Buku info;
    adrBuku next;
    adrBuku prev;
};

struct ListAnggota {
    adrAnggota first;
    adrAnggota last;
};


void createListAnggota(ListAnggota &L);
bool isEmptyAnggota(ListAnggota L);
bool isEmptyBuku(adrAnggota p);
adrAnggota createElementAnggota(string id, string nama, string prodi);
adrBuku createElementBuku(string id, string judul, string penulis, string kategori, string status);
void clearAll(ListAnggota &L);

void addAnggota(ListAnggota &L, adrAnggota p);
void addBuku(adrAnggota p, adrBuku pBuku);

adrAnggota searchAnggota(ListAnggota L, string idAnggota);
adrBuku searchBuku(adrAnggota p, string idBuku);
bool searchSemuaBuku(ListAnggota L, string keyword);

void updateAnggota(adrAnggota p, string namaBaru, string prodiBaru);
void updateBuku(adrBuku p, string judulBaru, string penulisBaru, string kategoriBaru, string statusBaru);
bool kembalikanBuku(adrAnggota p, string idBuku);

void deleteAnggota(ListAnggota &L, string idAnggota);
bool deleteBuku(adrAnggota p, string idBuku);

int countAnggota(ListAnggota L);
int countTotalBuku(adrAnggota p);
int countBukuDipinjam(adrAnggota p);
string toLowerStr(string s);
string fitStr(string s, int w);
string namaMode(int mode);

void selectionSortAnggota(adrAnggota* arrayAnggota, int n, int mode);

void displayTable(ListAnggota L, int mode);
void showAnggotaDetails(adrAnggota p);
void displayDaftarBuku(adrAnggota p);
void displayAllData(ListAnggota L);
void displayStatistik(ListAnggota L);
void loadSampleData(ListAnggota &L);
void clearScreen();

#endif // TUBES_H_INCLUDED
