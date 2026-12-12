#include "tubes.h"

void clearScreen() {
#ifdef _WIN32
    system("cl1s");
#else
    system("clear");
#endif
}


string toLowerStr(string s) {
    string hasil = s;
    int i = 0;
    while (i < (int)hasil.length()) {
        if (hasil[i] >= 'A' && hasil[i] <= 'Z') {
            hasil[i] = hasil[i] + ('a' - 'A');
        }
        i = i + 1;
    }
    return hasil;
}

string fitStr(string s, int w) {
    if ((int)s.length() <= w) {
        return s;
    }
    return s.substr(0, w - 2) + "..";
}

string namaMode(int mode) {
    if (mode == 2) return "Nama A-Z";
    if (mode == 3) return "Pinjaman Terbanyak";
    return "ID Anggota";
}


void createListAnggota(ListAnggota &L) {
    L.first = NULL;
    L.last = NULL;
}

bool isEmptyAnggota(ListAnggota L) {
    return (L.first == NULL);
}

bool isEmptyBuku(adrAnggota p) {
    return (p->firstBuku == NULL);
}

adrAnggota createElementAnggota(string id, string nama, string prodi) {
    adrAnggota p = new elemenAnggota;
    p->info.idAnggota = id;
    p->info.namaAnggota = nama;
    p->info.prodi = prodi;
    p->next = NULL;
    p->prev = NULL;
    p->firstBuku = NULL;
    return p;
}

adrBuku createElementBuku(string id, string judul, string penulis, string kategori, string status) {
    adrBuku p = new elemenBuku;
    p->info.idBuku = id;
    p->info.judulBuku = judul;
    p->info.penulis = penulis;
    p->info.kategori = kategori;
    p->info.status = status;
    p->next = NULL;
    p->prev = NULL;
    return p;
}

void clearAll(ListAnggota &L) {
    while (L.first != NULL) {
        adrAnggota p = L.first;
        L.first = p->next;
        while (p->firstBuku != NULL) {
            adrBuku b = p->firstBuku;
            p->firstBuku = b->next;
            delete b;
        }
        delete p;
    }
    L.last = NULL;
}


void addAnggota(ListAnggota &L, adrAnggota p) {
    if (searchAnggota(L, p->info.idAnggota) == NULL) {
        if (isEmptyAnggota(L)) {
            L.first = p;
            L.last = p;
        } else {
            // Insert Sorted berdasarkan ID Anggota
            if (toLowerStr(p->info.idAnggota) < toLowerStr(L.first->info.idAnggota)) {
                p->next = L.first;
                L.first->prev = p;
                L.first = p;
            } else if (toLowerStr(p->info.idAnggota) > toLowerStr(L.last->info.idAnggota)) {
                p->prev = L.last;
                L.last->next = p;
                L.last = p;
            } else {
                adrAnggota q = L.first;
                bool inserted = false;
                while (q != NULL && inserted == false) {
                    if (toLowerStr(p->info.idAnggota) < toLowerStr(q->info.idAnggota)) {
                        p->next = q;
                        p->prev = q->prev;
                        q->prev->next = p;
                        q->prev = p;
                        inserted = true;
                    }
                    q = q->next;
                }
            }
        }
    }
}

void addBuku(adrAnggota p, adrBuku pBuku) {
    if (p != NULL && pBuku != NULL) {
        if (p->firstBuku == NULL) {
            p->firstBuku = pBuku;
        } else {
            adrBuku q = p->firstBuku;
            while (q->next != NULL) {
                q = q->next;
            }
            q->next = pBuku;
            pBuku->prev = q;
        }
    }
}


adrAnggota searchAnggota(ListAnggota L, string idAnggota) {
    string key = toLowerStr(idAnggota);
    adrAnggota p = L.first;
    while (p != NULL) {
        if (toLowerStr(p->info.idAnggota) == key) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

adrBuku searchBuku(adrAnggota p, string idBuku) {
    if (p == NULL) {
        return NULL;
    }
    string key = toLowerStr(idBuku);
    adrBuku q = p->firstBuku;
    while (q != NULL) {
        if (toLowerStr(q->info.idBuku) == key) {
            return q;
        }
        q = q->next;
    }
    return NULL;
}

bool searchSemuaBuku(ListAnggota L, string keyword) {
    if (isEmptyAnggota(L)) {
        cout << "Data kosong. Belum ada anggota yang terdaftar." << endl;
        return false;
    }

    string key = toLowerStr(keyword);
    int found = 0;

    cout << "HASIL PENCARIAN BUKU: \"" << keyword << "\"" << endl;
    cout << "====================================================================================================" << endl;
    cout << "| ID BUKU  | JUDUL BUKU                   | KATEGORI       | STATUS         | PEMINJAM           |" << endl;
    cout << "====================================================================================================" << endl;

    adrAnggota p = L.first;
    while (p != NULL) {
        adrBuku q = p->firstBuku;
        while (q != NULL) {
            if (toLowerStr(q->info.judulBuku).find(key) != string::npos) {
                string idStr = fitStr(q->info.idBuku, 8);
                string judulStr = fitStr(q->info.judulBuku, 28);
                string katStr = fitStr(q->info.kategori, 14);
                string statStr = fitStr(q->info.status, 14);
                string pemStr = fitStr(p->info.namaAnggota, 18);

                cout << "| " << idStr;
                int sp = 0;
                while (sp < 9 - (int)idStr.length()) { cout << " "; sp++; }

                cout << "| " << judulStr;
                sp = 0;
                while (sp < 29 - (int)judulStr.length()) { cout << " "; sp++; }

                cout << "| " << katStr;
                sp = 0;
                while (sp < 15 - (int)katStr.length()) { cout << " "; sp++; }

                cout << "| " << statStr;
                sp = 0;
                while (sp < 15 - (int)statStr.length()) { cout << " "; sp++; }

                cout << "| " << pemStr;
                sp = 0;
                while (sp < 19 - (int)pemStr.length()) { cout << " "; sp++; }

                cout << "|" << endl;
                found = found + 1;
            }
            q = q->next;
        }
        p = p->next;
    }

    if (found == 0) {
        cout << "| Buku tidak ditemukan.                                                                            |" << endl;
    }
    cout << "====================================================================================================" << endl;
    if (found > 0) {
        cout << "Ditemukan " << found << " data." << endl;
    }

    return (found > 0);
}


void updateAnggota(adrAnggota p, string namaBaru, string prodiBaru) {
    if (p != NULL) {
        p->info.namaAnggota = namaBaru;
        p->info.prodi = prodiBaru;
    }
}

void updateBuku(adrBuku p, string judulBaru, string penulisBaru, string kategoriBaru, string statusBaru) {
    if (p != NULL) {
        p->info.judulBuku = judulBaru;
        p->info.penulis = penulisBaru;
        p->info.kategori = kategoriBaru;
        p->info.status = statusBaru;
    }
}

bool kembalikanBuku(adrAnggota p, string idBuku) {
    adrBuku b = searchBuku(p, idBuku);
    if (b == NULL) {
        return false;
    }
    b->info.status = "Dikembalikan";
    return true;
}


void deleteAnggota(ListAnggota &L, string idAnggota) {
    adrAnggota p = searchAnggota(L, idAnggota);
    if (p != NULL) {
        // Hapus seluruh buku milik anggota terlebih dahulu
        while (p->firstBuku != NULL) {
            adrBuku b = p->firstBuku;
            p->firstBuku = b->next;
            delete b;
        }

        if (p == L.first && p == L.last) {
            L.first = NULL;
            L.last = NULL;
        } else if (p == L.first) {
            L.first = p->next;
            L.first->prev = NULL;
        } else if (p == L.last) {
            L.last = p->prev;
            L.last->next = NULL;
        } else {
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }
        delete p;
    }
}

bool deleteBuku(adrAnggota p, string idBuku) {
    if (p != NULL && !isEmptyBuku(p)) {
        string key = toLowerStr(idBuku);
        adrBuku q = p->firstBuku;
        bool found = false;

        while (q != NULL && found == false) {
            if (toLowerStr(q->info.idBuku) == key) {
                found = true;
            } else {
                q = q->next;
            }
        }

        if (found == true) {
            if (q == p->firstBuku) {
                p->firstBuku = q->next;
                if (p->firstBuku != NULL) p->firstBuku->prev = NULL;
            } else {
                q->prev->next = q->next;
                if (q->next != NULL) q->next->prev = q->prev;
            }
            delete q;
            return true;
        }
    }
    return false;
}


int countAnggota(ListAnggota L) {
    int hasil = 0;
    adrAnggota q = L.first;
    while (q != NULL) {
        hasil = hasil + 1;
        q = q->next;
    }
    return hasil;
}

int countTotalBuku(adrAnggota p) {
    if (p == NULL) return 0;
    int hasil = 0;
    adrBuku q = p->firstBuku;
    while (q != NULL) {
        hasil = hasil + 1;
        q = q->next;
    }
    return hasil;
}

int countBukuDipinjam(adrAnggota p) {
    if (p == NULL) return 0;
    int hasil = 0;
    adrBuku q = p->firstBuku;
    while (q != NULL) {
        if (q->info.status == "Dipinjam") {
            hasil = hasil + 1;
        }
        q = q->next;
    }
    return hasil;
}


void selectionSortAnggota(adrAnggota* arrayAnggota, int n, int mode) {
    int i = 0;
    while (i < n - 1) {
        int indexTerpilih = i;
        int j = i + 1;

        while (j < n) {
            bool harusTukar = false;
            adrAnggota a = arrayAnggota[j];
            adrAnggota b = arrayAnggota[indexTerpilih];

            if (mode == 2) {
                string namaA = toLowerStr(a->info.namaAnggota);
                string namaB = toLowerStr(b->info.namaAnggota);
                if (namaA < namaB) {
                    harusTukar = true;
                } else if (namaA == namaB) {
                    if (toLowerStr(a->info.idAnggota) < toLowerStr(b->info.idAnggota)) harusTukar = true;
                }
            } else if (mode == 3) {
                int jmlA = countTotalBuku(a);
                int jmlB = countTotalBuku(b);
                if (jmlA > jmlB) {
                    harusTukar = true;
                } else if (jmlA == jmlB) {
                    if (toLowerStr(a->info.idAnggota) < toLowerStr(b->info.idAnggota)) harusTukar = true;
                }
            } else {
                if (toLowerStr(a->info.idAnggota) < toLowerStr(b->info.idAnggota)) {
                    harusTukar = true;
                }
            }

            if (harusTukar == true) {
                indexTerpilih = j;
            }
            j = j + 1;
        }

        adrAnggota temp = arrayAnggota[i];
        arrayAnggota[i] = arrayAnggota[indexTerpilih];
        arrayAnggota[indexTerpilih] = temp;

        i = i + 1;
    }
}


void displayTable(ListAnggota L, int mode) {
    cout << "DAFTAR ANGGOTA (Mode: " << mode << " - " << namaMode(mode) << ")" << endl;
    cout << "===============================================================================================" << endl;
    cout << "| ID       | NAMA ANGGOTA           | PRODI              | JUMLAH PINJAMAN  | MASIH DIPINJAM  |" << endl;
    cout << "===============================================================================================" << endl;

    if (isEmptyAnggota(L)) {
        cout << "| (Belum ada data anggota)                                                                    |" << endl;
    } else {
        int n = countAnggota(L);
        adrAnggota *arrayAnggota = new adrAnggota[n];
        adrAnggota q = L.first;
        int idx = 0;
        while (q != NULL) {
            arrayAnggota[idx] = q;
            q = q->next;
            idx = idx + 1;
        }

        selectionSortAnggota(arrayAnggota, n, mode);

        int k = 0;
        while (k < n) {
            adrAnggota cur = arrayAnggota[k];

            string idStr = fitStr(cur->info.idAnggota, 8);
            string namaStr = fitStr(cur->info.namaAnggota, 22);
            string prodiStr = fitStr(cur->info.prodi, 18);
            string jmlStr = to_string(countTotalBuku(cur));
            string dipStr = to_string(countBukuDipinjam(cur));

            cout << "| " << idStr;
            int sp = 0;
            while (sp < 9 - (int)idStr.length()) { cout << " "; sp++; }

            cout << "| " << namaStr;
            sp = 0;
            while (sp < 23 - (int)namaStr.length()) { cout << " "; sp++; }

            cout << "| " << prodiStr;
            sp = 0;
            while (sp < 19 - (int)prodiStr.length()) { cout << " "; sp++; }

            cout << "| " << jmlStr;
            sp = 0;
            while (sp < 17 - (int)jmlStr.length()) { cout << " "; sp++; }

            cout << "| " << dipStr;
            sp = 0;
            while (sp < 16 - (int)dipStr.length()) { cout << " "; sp++; }

            cout << "|" << endl;
            k = k + 1;
        }
        delete[] arrayAnggota;
    }
    cout << "===============================================================================================" << endl;
}

void displayDaftarBuku(adrAnggota p) {
    if (p == NULL) {
        cout << "Anggota tidak valid." << endl;
        return;
    }
    cout << "DAFTAR BUKU DIPINJAM - " << p->info.namaAnggota << " (" << p->info.idAnggota << ")" << endl;
    cout << "==================================================================================================" << endl;
    cout << "| ID BUKU  | JUDUL BUKU                   | PENULIS              | KATEGORI       | STATUS       |" << endl;
    cout << "==================================================================================================" << endl;

    adrBuku q = p->firstBuku;
    if (q == NULL) {
        cout << "| Belum ada buku yang dipinjam.                                                                  |" << endl;
    } else {
        while (q != NULL) {
            string idStr = fitStr(q->info.idBuku, 8);
            string judulStr = fitStr(q->info.judulBuku, 28);
            string penStr = fitStr(q->info.penulis, 20);
            string katStr = fitStr(q->info.kategori, 14);
            string statStr = fitStr(q->info.status, 12);

            cout << "| " << idStr;
            int sp = 0;
            while (sp < 9 - (int)idStr.length()) { cout << " "; sp++; }

            cout << "| " << judulStr;
            sp = 0;
            while (sp < 29 - (int)judulStr.length()) { cout << " "; sp++; }

            cout << "| " << penStr;
            sp = 0;
            while (sp < 21 - (int)penStr.length()) { cout << " "; sp++; }

            cout << "| " << katStr;
            sp = 0;
            while (sp < 15 - (int)katStr.length()) { cout << " "; sp++; }

            cout << "| " << statStr;
            sp = 0;
            while (sp < 13 - (int)statStr.length()) { cout << " "; sp++; }

            cout << "|" << endl;
            q = q->next;
        }
    }
    cout << "==================================================================================================" << endl;
}

void showAnggotaDetails(adrAnggota p) {
    if (p != NULL) {
        cout << "\n=====================================" << endl;
        cout << "          DETAIL ANGGOTA" << endl;
        cout << "=====================================" << endl;
        cout << "ID Anggota      : " << p->info.idAnggota << endl;
        cout << "Nama            : " << p->info.namaAnggota << endl;
        cout << "Program Studi   : " << p->info.prodi << endl;
        cout << "Jumlah Pinjaman : " << countTotalBuku(p) << endl;
        cout << "Masih Dipinjam  : " << countBukuDipinjam(p) << endl;
        cout << "=====================================\n" << endl;
        displayDaftarBuku(p);
    }
}

void displayAllData(ListAnggota L) {
    cout << "\n==================== SEMUA DATA PERPUSTAKAAN DIGITAL ====================" << endl;
    if (isEmptyAnggota(L)) {
        cout << "Data kosong. Belum ada anggota yang terdaftar." << endl;
        return;
    }

    int no = 1;
    adrAnggota p = L.first;
    while (p != NULL) {
        cout << no << ". [" << p->info.idAnggota << "] " << p->info.namaAnggota
             << " - " << p->info.prodi
             << " (" << countTotalBuku(p) << " pinjaman)" << endl;

        adrBuku b = p->firstBuku;
        if (b == NULL) {
            cout << "     (Belum ada buku yang dipinjam)" << endl;
        } else {
            while (b != NULL) {
                cout << "     -> [" << b->info.idBuku << "] " << b->info.judulBuku
                     << " | " << b->info.penulis
                     << " | " << b->info.kategori
                     << " | " << b->info.status << endl;
                b = b->next;
            }
        }
        p = p->next;
        no = no + 1;
    }
    cout << "=========================================================================" << endl;
}

void displayStatistik(ListAnggota L) {
    cout << "\n============== STATISTIK PERPUSTAKAAN DIGITAL ==============" << endl;
    if (isEmptyAnggota(L)) {
        cout << "Data kosong. Belum ada anggota yang terdaftar." << endl;
        return;
    }

    int totalAnggota = 0;
    int totalPinjaman = 0;
    int totalDipinjam = 0;
    int tanpaPinjaman = 0;
    int maxPinjam = -1;
    adrAnggota top = NULL;

    adrAnggota p = L.first;
    while (p != NULL) {
        int n = countTotalBuku(p);
        totalAnggota = totalAnggota + 1;
        totalPinjaman = totalPinjaman + n;
        totalDipinjam = totalDipinjam + countBukuDipinjam(p);
        if (n == 0) tanpaPinjaman = tanpaPinjaman + 1;
        if (n > maxPinjam) {
            maxPinjam = n;
            top = p;
        }
        p = p->next;
    }

    cout << "Total anggota                 : " << totalAnggota << endl;
    cout << "Total data peminjaman         : " << totalPinjaman << endl;
    cout << "Buku berstatus Dipinjam       : " << totalDipinjam << endl;
    cout << "Buku berstatus Dikembalikan   : " << (totalPinjaman - totalDipinjam) << endl;
    cout << "Anggota tanpa pinjaman        : " << tanpaPinjaman << endl;
    if (top != NULL && maxPinjam > 0) {
        cout << "Anggota pinjaman terbanyak    : " << top->info.namaAnggota
             << " (" << maxPinjam << " buku)" << endl;
    } else {
        cout << "Anggota pinjaman terbanyak    : -" << endl;
    }
    cout << "============================================================" << endl;
}

void loadSampleData(ListAnggota &L) {
    string idA[10] = {
        "A001", "A002", "A003", "A004", "A005",
        "A006", "A007", "A008", "A009", "A010"
    };
    string namaA[10] = {
        "Budi Santoso", "Sari Lestari", "Dita Anggraini", "Rizky Pratama", "Nadia Putri",
        "Fajar Nugroho", "Aulia Rahma", "Dimas Saputra", "Citra Kirana", "Hendra Wijaya"
    };
    string prodiA[10] = {
        "Teknologi Informasi", "Sistem Informasi", "Informatika", "Rekayasa Perangkat Lunak", "Sains Data",
        "Teknologi Informasi", "Sistem Informasi", "Informatika", "Teknologi Informasi", "Sains Data"
    };

    string idB[15] = {
        "B01", "B02", "B03", "B04", "B05",
        "B06", "B07", "B08", "B09", "B10",
        "B11", "B12", "B13", "B14", "B15"
    };
    string judulB[15] = {
        "Algoritma dan Pemrograman",
        "Struktur Data dengan C++",
        "Basis Data Lanjut",
        "Jaringan Komputer",
        "Kecerdasan Buatan",
        "Rekayasa Perangkat Lunak",
        "Sistem Operasi Modern",
        "Pemrograman Web Fullstack",
        "Keamanan Siber Dasar",
        "Machine Learning Praktis",
        "Arsitektur Komputer",
        "Interaksi Manusia Komputer",
        "Cloud Computing",
        "Analisis Big Data",
        "Mobile App Development"
    };
    string penulisB[15] = {
        "Rinaldi Munir", "Adam Drozdek", "Abdul Kadir", "Andrew Tanenbaum", "Stuart Russell",
        "Ian Sommerville", "Abraham Silberschatz", "Eko Kurniawan", "Bruce Schneier", "Aurelien Geron",
        "David Patterson", "Ben Shneiderman", "Thomas Erl", "Viktor Mayer", "Reto Meier"
    };
    string katB[15] = {
        "Pemrograman", "Pemrograman", "Database", "Jaringan", "AI",
        "RPL", "Sistem Operasi", "Web", "Keamanan", "AI",
        "Hardware", "UI/UX", "Cloud", "Data", "Mobile"
    };
    string statusB[15] = {
        "Dipinjam", "Dipinjam", "Dikembalikan", "Dipinjam", "Dipinjam",
        "Dipinjam", "Dikembalikan", "Dipinjam", "Dipinjam", "Dikembalikan",
        "Dipinjam", "Dipinjam", "Dikembalikan", "Dipinjam", "Dipinjam"
    };
   
    int owner[15] = {0, 0, 0, 1, 1, 2, 3, 3, 4, 5, 6, 7, 7, 8, 9};

    int i = 0;
    while (i < 10) {
        if (searchAnggota(L, idA[i]) == NULL) {
            addAnggota(L, createElementAnggota(idA[i], namaA[i], prodiA[i]));
        }
        i = i + 1;
    }

    int j = 0;
    while (j < 15) {
        adrAnggota p = searchAnggota(L, idA[owner[j]]);
        if (p != NULL && searchBuku(p, idB[j]) == NULL) {
            addBuku(p, createElementBuku(idB[j], judulB[j], penulisB[j], katB[j], statusB[j]));
        }
        j = j + 1;
    }
}

