// ============================================================
// perpustakaan.h  (HEAD)
// Soal 7 - Data Perpustakaan (Multi Linked List)
// Berisi: konstanta, definisi struct, variabel global, prototype
// ============================================================
#ifndef PERPUSTAKAAN_H
#define PERPUSTAKAAN_H

#include <string>

const int MAX_PINJAM = 5;

struct Buku;
struct Peminjam;

// Node relasi di bawah Peminjam: menunjuk ke Buku
struct RelasiPB {
    Buku* buku;
    RelasiPB* next;
};

// Node relasi di bawah Buku: menunjuk ke Peminjam
struct RelasiBP {
    Peminjam* peminjam;
    RelasiBP* next;
};

struct Buku {
    std::string kode;
    std::string judul;
    int totalCopy;
    int tersedia;
    int jmlPeminjam;          // dipakai untuk menentukan favorit
    RelasiBP* firstPeminjam;  // child list
    Buku* next;
};

struct Peminjam {
    std::string id;
    std::string nama;
    int jmlBuku;
    RelasiPB* firstBuku;      // child list
    Peminjam* next;
};

// Head dari masing-masing list induk
extern Buku* headBuku;
extern Peminjam* headPeminjam;

// ---------------- Helper ----------------
std::string lower(std::string s);
Buku* cariBukuKode(const std::string& kode);
Buku* cariBukuJudul(const std::string& judul);
Peminjam* cariPeminjam(const std::string& id);
bool sudahMeminjam(Peminjam* p, Buku* b);
void hapusRelasiPB(Peminjam* p, Buku* b);
void hapusRelasiBP(Buku* b, Peminjam* p);

// ---------------- Fungsionalitas ----------------
void tambahBuku();            // a
void tambahPeminjam();        // b
void pinjamBuku();            // c
void kembalikanBuku();        // tambahan
void hapusBuku();             // d
void hapusPeminjam();         // e
void tampilSemuaPeminjam();   // f
void tampilBukuDariPeminjam();// g
void tampilPeminjamDariBuku();// h
void tampilFavorit();         // i
void tampilSemuaBuku();       // tambahan

#endif
