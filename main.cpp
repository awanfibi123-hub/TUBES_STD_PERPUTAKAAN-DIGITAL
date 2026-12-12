#include <iostream>
#include "tubes.h"

using namespace std;

string trimInput(string s) {
    int a = 0;
    int b = (int)s.length();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) a++;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) b--;
    return s.substr(a, b - a);
}

void pauseScreen() {
    cout << "\nTekan Enter untuk melanjutkan...";
    string dummy;
    getline(cin, dummy);
}

int main() {
    ListAnggota L;
    createListAnggota(L);

    string pilihanMenu;
    string idAnggota, namaAnggota, prodiAnggota, targetId;
    string idBuku, judulBuku, penulisBuku, kategoriBuku;
    int modeUrutan = 1;
    adrAnggota p;
    adrBuku b;

    bool berjalan = true;

    while (berjalan == true) {
        clearScreen();

        displayTable(L, modeUrutan);

        cout << "\nMENU UTAMA:" << endl;
        cout << "[1]  Tambah Anggota" << endl;
        cout << "[2]  Tambah Buku Pinjaman" << endl;
        cout << "[3]  Lihat Detail Anggota & Buku" << endl;
        cout << "[4]  Update Data Anggota" << endl;
        cout << "[5]  Update Data Buku" << endl;
        cout << "[6]  Hapus Anggota" << endl;
        cout << "[7]  Hapus Buku" << endl;
        cout << "[8]  Ubah Urutan Tabel" << endl;
        cout << "[9]  Search Buku" << endl;
        cout << "[10] Kembalikan Buku" << endl;
        cout << "[11] Tampilkan Semua Data (printAll)" << endl;
        cout << "[12] Statistik Perpustakaan" << endl;
        cout << "[13] Muat Data Contoh" << endl;
        cout << "[0]  Keluar" << endl;
        cout << "Pilihan: ";
        getline(cin, pilihanMenu);
        pilihanMenu = trimInput(pilihanMenu);

        if (pilihanMenu == "1") {
            cout << "\n--- TAMBAH ANGGOTA ---" << endl;
            cout << "Ketik 'x' untuk batal." << endl;

            bool valid = false;
            do {
                cout << "ID Anggota     : ";
                getline(cin, idAnggota);
                idAnggota = trimInput(idAnggota);

                if (idAnggota == "x" || idAnggota == "X") {
                    cout << "Dibatalkan." << endl;
                    valid = true;
                } else if (idAnggota == "") {
                    cout << "Input tidak boleh kosong." << endl;
                } else if (searchAnggota(L, idAnggota) != NULL) {
                    cout << "Gagal: ID anggota sudah terdaftar." << endl;
                } else {
                    do {
                        cout << "Nama Anggota   : ";
                        getline(cin, namaAnggota);
                        namaAnggota = trimInput(namaAnggota);
                        if (namaAnggota == "") cout << "Input tidak boleh kosong." << endl;
                    } while (namaAnggota == "");

                    if (namaAnggota == "x" || namaAnggota == "X") {
                        cout << "Dibatalkan." << endl;
                        valid = true;
                    } else {
                        do {
                            cout << "Program Studi  : ";
                            getline(cin, prodiAnggota);
                            prodiAnggota = trimInput(prodiAnggota);
                            if (prodiAnggota == "") cout << "Input tidak boleh kosong." << endl;
                        } while (prodiAnggota == "");

                        if (prodiAnggota == "x" || prodiAnggota == "X") {
                            cout << "Dibatalkan." << endl;
                        } else {
                            addAnggota(L, createElementAnggota(idAnggota, namaAnggota, prodiAnggota));
                            cout << "Anggota berhasil ditambahkan." << endl;
                        }
                        valid = true;
                    }
                }
            } while (valid == false);
            pauseScreen();

        } else if (pilihanMenu == "2") {
            cout << "\n--- TAMBAH BUKU PINJAMAN ---" << endl;
            cout << "Ketik 'x' untuk batal." << endl;

            if (isEmptyAnggota(L)) {
                cout << "Data anggota kosong. Tambah anggota terlebih dahulu." << endl;
            } else {
                bool valid = false;
                do {
                    cout << "ID Anggota: ";
                    getline(cin, targetId);
                    targetId = trimInput(targetId);

                    if (targetId == "x" || targetId == "X") {
                        cout << "Dibatalkan." << endl;
                        valid = true;
                    } else if (targetId == "") {
                        cout << "Input tidak boleh kosong." << endl;
                    } else {
                        p = searchAnggota(L, targetId);
                        if (p == NULL) {
                            cout << "Anggota dengan ID \"" << targetId << "\" tidak ditemukan." << endl;
                        } else {
                            valid = true;
                            bool validBuku = false;
                            do {
                                cout << "ID Buku   : ";
                                getline(cin, idBuku);
                                idBuku = trimInput(idBuku);

                                if (idBuku == "x" || idBuku == "X") {
                                    cout << "Dibatalkan." << endl;
                                    validBuku = true;
                                } else if (idBuku == "") {
                                    cout << "Input tidak boleh kosong." << endl;
                                } else if (searchBuku(p, idBuku) != NULL) {
                                    cout << "Gagal: ID buku sudah ada pada anggota ini." << endl;
                                } else {
                                    do {
                                        cout << "Judul     : ";
                                        getline(cin, judulBuku);
                                        judulBuku = trimInput(judulBuku);
                                        if (judulBuku == "") cout << "Input tidak boleh kosong." << endl;
                                    } while (judulBuku == "");

                                    if (judulBuku == "x" || judulBuku == "X") {
                                        cout << "Dibatalkan." << endl;
                                        validBuku = true;
                                    } else {
                                        do {
                                            cout << "Penulis   : ";
                                            getline(cin, penulisBuku);
                                            penulisBuku = trimInput(penulisBuku);
                                            if (penulisBuku == "") cout << "Input tidak boleh kosong." << endl;
                                        } while (penulisBuku == "");

                                        if (penulisBuku == "x" || penulisBuku == "X") {
                                            cout << "Dibatalkan." << endl;
                                            validBuku = true;
                                        } else {
                                            do {
                                                cout << "Kategori  : ";
                                                getline(cin, kategoriBuku);
                                                kategoriBuku = trimInput(kategoriBuku);
                                                if (kategoriBuku == "") cout << "Input tidak boleh kosong." << endl;
                                            } while (kategoriBuku == "");

                                            if (kategoriBuku == "x" || kategoriBuku == "X") {
                                                cout << "Dibatalkan." << endl;
                                            } else {
                                                addBuku(p, createElementBuku(idBuku, judulBuku, penulisBuku, kategoriBuku, "Dipinjam"));
                                                cout << "Buku berhasil dipinjamkan kepada " << p->info.namaAnggota << "." << endl;
                                            }
                                            validBuku = true;
                                        }
                                    }
                                }
                            } while (validBuku == false);
                        }
                    }
                } while (valid == false);
            }
            pauseScreen();

        } else if (pilihanMenu == "3") {
            cout << "\n--- LIHAT DETAIL ANGGOTA ---" << endl;
            cout << "Ketik 'x' untuk batal." << endl;

            if (isEmptyAnggota(L)) {
                cout << "Data anggota kosong." << endl;
            } else {
                bool valid = false;
                do {
                    cout << "ID Anggota: ";
                    getline(cin, targetId);
                    targetId = trimInput(targetId);

                    if (targetId == "x" || targetId == "X") {
                        cout << "Dibatalkan." << endl;
                        valid = true;
                    } else if (targetId == "") {
                        cout << "Input tidak boleh kosong." << endl;
                    } else {
                        p = searchAnggota(L, targetId);
                        if (p == NULL) {
                            cout << "Anggota dengan ID \"" << targetId << "\" tidak ditemukan." << endl;
                        } else {
                            valid = true;
                            showAnggotaDetails(p);
                        }
                    }
                } while (valid == false);
            }
            pauseScreen();

        } else if (pilihanMenu == "4") {
            cout << "\n--- UPDATE DATA ANGGOTA ---" << endl;
            cout << "Ketik 'x' untuk batal. Enter = tidak diubah." << endl;

            if (isEmptyAnggota(L)) {
                cout << "Data anggota kosong." << endl;
            } else {
                bool valid = false;
                do {
                    cout << "ID Anggota: ";
                    getline(cin, targetId);
                    targetId = trimInput(targetId);

                    if (targetId == "x" || targetId == "X") {
                        cout << "Dibatalkan." << endl;
                        valid = true;
                    } else if (targetId == "") {
                        cout << "Input tidak boleh kosong." << endl;
                    } else {
                        p = searchAnggota(L, targetId);
                        if (p == NULL) {
                            cout << "Anggota dengan ID \"" << targetId << "\" tidak ditemukan." << endl;
                        } else {
                            valid = true;
                            string namaBaru = p->info.namaAnggota;
                            string prodiBaru = p->info.prodi;
                            string inTemp;

                            cout << "Nama Anggota  [" << namaBaru << "]: ";
                            getline(cin, inTemp);
                            inTemp = trimInput(inTemp);
                            if (inTemp == "x" || inTemp == "X") {
                                cout << "Dibatalkan." << endl;
                            } else {
                                if (inTemp != "") namaBaru = inTemp;

                                cout << "Program Studi [" << prodiBaru << "]: ";
                                getline(cin, inTemp);
                                inTemp = trimInput(inTemp);
                                if (inTemp == "x" || inTemp == "X") {
                                    cout << "Dibatalkan." << endl;
                                } else {
                                    if (inTemp != "") prodiBaru = inTemp;
                                    updateAnggota(p, namaBaru, prodiBaru);
                                    cout << "Data anggota berhasil diperbarui." << endl;
                                }
                            }
                        }
                    }
                } while (valid == false);
            }
            pauseScreen();

        } else if (pilihanMenu == "5") {
            cout << "\n--- UPDATE DATA BUKU ---" << endl;
            cout << "Ketik 'x' untuk batal. Enter = tidak diubah." << endl;

            if (isEmptyAnggota(L)) {
                cout << "Data anggota kosong." << endl;
            } else {
                bool valid = false;
                do {
                    cout << "ID Anggota: ";
                    getline(cin, targetId);
                    targetId = trimInput(targetId);

                    if (targetId == "x" || targetId == "X") {
                        cout << "Dibatalkan." << endl;
                        valid = true;
                    } else if (targetId == "") {
                        cout << "Input tidak boleh kosong." << endl;
                    } else {
                        p = searchAnggota(L, targetId);
                        if (p == NULL) {
                            cout << "Anggota dengan ID \"" << targetId << "\" tidak ditemukan." << endl;
                        } else {
                            valid = true;
                            if (isEmptyBuku(p)) {
                                cout << "Anggota ini belum memiliki buku." << endl;
                            } else {
                                displayDaftarBuku(p);
                                cout << "ID Buku yang diubah: ";
                                getline(cin, idBuku);
                                idBuku = trimInput(idBuku);

                                if (idBuku == "x" || idBuku == "X") {
                                    cout << "Dibatalkan." << endl;
                                } else {
                                    b = searchBuku(p, idBuku);
                                    if (b == NULL) {
                                        cout << "Buku tidak ditemukan pada anggota ini." << endl;
                                    } else {
                                        string jBaru = b->info.judulBuku;
                                        string penBaru = b->info.penulis;
                                        string katBaru = b->info.kategori;
                                        string statBaru = b->info.status;
                                        string inTemp;

                                        cout << "Judul    [" << jBaru << "]: ";
                                        getline(cin, inTemp);
                                        inTemp = trimInput(inTemp);
                                        if (inTemp == "x" || inTemp == "X") {
                                            cout << "Dibatalkan." << endl;
                                        } else {
                                            if (inTemp != "") jBaru = inTemp;

                                            cout << "Penulis  [" << penBaru << "]: ";
                                            getline(cin, inTemp);
                                            inTemp = trimInput(inTemp);
                                            if (inTemp == "x" || inTemp == "X") {
                                                cout << "Dibatalkan." << endl;
                                            } else {
                                                if (inTemp != "") penBaru = inTemp;

                                                cout << "Kategori [" << katBaru << "]: ";
                                                getline(cin, inTemp);
                                                inTemp = trimInput(inTemp);
                                                if (inTemp == "x" || inTemp == "X") {
                                                    cout << "Dibatalkan." << endl;
                                                } else {
                                                    if (inTemp != "") katBaru = inTemp;

                                                    cout << "Status   [" << statBaru << "] (1=Dipinjam, 2=Dikembalikan, Enter=tetap): ";
                                                    getline(cin, inTemp);
                                                    inTemp = trimInput(inTemp);
                                                    if (inTemp == "x" || inTemp == "X") {
                                                        cout << "Dibatalkan." << endl;
                                                    } else {
                                                        if (inTemp == "1") statBaru = "Dipinjam";
                                                        else if (inTemp == "2") statBaru = "Dikembalikan";

                                                        updateBuku(b, jBaru, penBaru, katBaru, statBaru);
                                                        cout << "Data buku berhasil diperbarui." << endl;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                } while (valid == false);
            }
            pauseScreen();

        } else if (pilihanMenu == "6") {
            cout << "\n--- HAPUS ANGGOTA ---" << endl;
            cout << "Ketik 'x' untuk batal." << endl;

            if (isEmptyAnggota(L)) {
                cout << "Data anggota kosong." << endl;
            } else {
                bool valid = false;
                do {
                    cout << "ID Anggota: ";
                    getline(cin, targetId);
                    targetId = trimInput(targetId);

                    if (targetId == "x" || targetId == "X") {
                        cout << "Dibatalkan." << endl;
                        valid = true;
                    } else if (targetId == "") {
                        cout << "Input tidak boleh kosong." << endl;
                    } else {
                        p = searchAnggota(L, targetId);
                        if (p == NULL) {
                            cout << "Anggota dengan ID \"" << targetId << "\" tidak ditemukan." << endl;
                        } else {
                            valid = true;
                            cout << "Anggota \"" << p->info.namaAnggota << "\" beserta " << countTotalBuku(p)
                                 << " data pinjamannya akan dihapus. Lanjutkan? (y/n): ";
                            string yn;
                            getline(cin, yn);
                            yn = trimInput(yn);
                            if (yn == "y" || yn == "Y") {
                                deleteAnggota(L, p->info.idAnggota);
                                cout << "Anggota berhasil dihapus." << endl;
                            } else {
                                cout << "Dibatalkan." << endl;
                            }
                        }
                    }
                } while (valid == false);
            }
            pauseScreen();

        } else if (pilihanMenu == "7") {
            cout << "\n--- HAPUS BUKU ---" << endl;
            cout << "Ketik 'x' untuk batal." << endl;

            if (isEmptyAnggota(L)) {
                cout << "Data anggota kosong." << endl;
            } else {
                bool valid = false;
                do {
                    cout << "ID Anggota: ";
                    getline(cin, targetId);
                    targetId = trimInput(targetId);

                    if (targetId == "x" || targetId == "X") {
                        cout << "Dibatalkan." << endl;
                        valid = true;
                    } else if (targetId == "") {
                        cout << "Input tidak boleh kosong." << endl;
                    } else {
                        p = searchAnggota(L, targetId);
                        if (p == NULL) {
                            cout << "Anggota dengan ID \"" << targetId << "\" tidak ditemukan." << endl;
                        } else {
                            valid = true;
                            if (isEmptyBuku(p)) {
                                cout << "Anggota ini belum memiliki buku." << endl;
                            } else {
                                displayDaftarBuku(p);
                                cout << "ID Buku yang dihapus: ";
                                getline(cin, idBuku);
                                idBuku = trimInput(idBuku);

                                if (idBuku == "x" || idBuku == "X") {
                                    cout << "Dibatalkan." << endl;
                                } else if (deleteBuku(p, idBuku)) {
                                    cout << "Buku berhasil dihapus dari " << p->info.namaAnggota << "." << endl;
                                } else {
                                    cout << "Buku tidak ditemukan pada anggota ini." << endl;
                                }
                            }
                        }
                    }
                } while (valid == false);
            }
            pauseScreen();

        } else if (pilihanMenu == "8") {
            cout << "\n--- UBAH URUTAN TABEL ---" << endl;
            cout << "[1] Berdasarkan ID Anggota" << endl;
            cout << "[2] Berdasarkan Nama (A-Z)" << endl;
            cout << "[3] Berdasarkan Jumlah Pinjaman Terbanyak" << endl;
            cout << "Pilih mode (x = batal): ";
            string modeStr;
            getline(cin, modeStr);
            modeStr = trimInput(modeStr);

            if (modeStr == "x" || modeStr == "X") {
                cout << "Dibatalkan." << endl;
            } else if (modeStr == "1" || modeStr == "2" || modeStr == "3") {
                modeUrutan = modeStr[0] - '0';
                cout << "Urutan tabel diubah ke mode " << modeUrutan << " (" << namaMode(modeUrutan) << ")." << endl;
            } else {
                cout << "Mode tidak valid." << endl;
            }
            pauseScreen();

        } else if (pilihanMenu == "9") {
            cout << "\n--- SEARCH BUKU ---" << endl;
            cout << "Ketik 'x' untuk batal." << endl;

            if (isEmptyAnggota(L)) {
                cout << "Data anggota kosong." << endl;
            } else {
                bool valid = false;
                do {
                    string key;
                    cout << "Kata kunci judul: ";
                    getline(cin, key);
                    key = trimInput(key);

                    if (key == "x" || key == "X") {
                        cout << "Dibatalkan." << endl;
                        valid = true;
                    } else if (key == "") {
                        cout << "Input tidak boleh kosong." << endl;
                    } else {
                        valid = true;
                        cout << endl;
                        searchSemuaBuku(L, key);
                    }
                } while (valid == false);
            }
            pauseScreen();

        } else if (pilihanMenu == "10") {
            cout << "\n--- KEMBALIKAN BUKU ---" << endl;
            cout << "Ketik 'x' untuk batal." << endl;

            if (isEmptyAnggota(L)) {
                cout << "Data anggota kosong." << endl;
            } else {
                bool valid = false;
                do {
                    cout << "ID Anggota: ";
                    getline(cin, targetId);
                    targetId = trimInput(targetId);

                    if (targetId == "x" || targetId == "X") {
                        cout << "Dibatalkan." << endl;
                        valid = true;
                    } else if (targetId == "") {
                        cout << "Input tidak boleh kosong." << endl;
                    } else {
                        p = searchAnggota(L, targetId);
                        if (p == NULL) {
                            cout << "Anggota dengan ID \"" << targetId << "\" tidak ditemukan." << endl;
                        } else {
                            valid = true;
                            if (isEmptyBuku(p)) {
                                cout << "Anggota ini belum memiliki buku." << endl;
                            } else {
                                displayDaftarBuku(p);
                                cout << "ID Buku yang dikembalikan: ";
                                getline(cin, idBuku);
                                idBuku = trimInput(idBuku);

                                if (idBuku == "x" || idBuku == "X") {
                                    cout << "Dibatalkan." << endl;
                                } else {
                                    b = searchBuku(p, idBuku);
                                    if (b == NULL) {
                                        cout << "Buku tidak ditemukan pada anggota ini." << endl;
                                    } else if (b->info.status == "Dikembalikan") {
                                        cout << "Buku ini sudah berstatus Dikembalikan." << endl;
                                    } else {
                                        kembalikanBuku(p, idBuku);
                                        cout << "Buku berhasil dikembalikan." << endl;
                                    }
                                }
                            }
                        }
                    }
                } while (valid == false);
            }
            pauseScreen();

        } else if (pilihanMenu == "11") {
            displayAllData(L);
            pauseScreen();

        } else if (pilihanMenu == "12") {
            displayStatistik(L);
            pauseScreen();

        } else if (pilihanMenu == "13") {
            loadSampleData(L);
            cout << "\nData contoh dimuat (10 anggota, 15 buku)." << endl;
            pauseScreen();

        } else if (pilihanMenu == "0") {
            berjalan = false;

        } else {
            cout << "\nPilihan tidak valid." << endl;
            pauseScreen();
        }
    }

    clearAll(L);
    cout << "\nData di memori dibersihkan. Terima kasih!" << endl;
    return 0;
}
