// ============================================================
// perpustakaan.cpp  (SOURCE)
// Implementasi semua fungsi Multi Linked List perpustakaan
// ============================================================
#include <iostream>
#include <string>
#include "perpustakaan.h"
using namespace std;

Buku* headBuku = nullptr;
Peminjam* headPeminjam = nullptr;

// ---------------- Helper ----------------
string lower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower(s[i]);
    return s;
}

Buku* cariBukuKode(const string& kode) {
    for (Buku* b = headBuku; b; b = b->next)
        if (b->kode == kode) return b;
    return nullptr;
}

Buku* cariBukuJudul(const string& judul) {
    for (Buku* b = headBuku; b; b = b->next)
        if (lower(b->judul) == lower(judul)) return b;
    return nullptr;
}

Peminjam* cariPeminjam(const string& id) {
    for (Peminjam* p = headPeminjam; p; p = p->next)
        if (p->id == id) return p;
    return nullptr;
}

bool sudahMeminjam(Peminjam* p, Buku* b) {
    for (RelasiPB* r = p->firstBuku; r; r = r->next)
        if (r->buku == b) return true;
    return false;
}

// Hapus relasi p -> b dari list milik peminjam
void hapusRelasiPB(Peminjam* p, Buku* b) {
    RelasiPB *prev = nullptr, *r = p->firstBuku;
    while (r && r->buku != b) { prev = r; r = r->next; }
    if (!r) return;
    if (prev) prev->next = r->next; else p->firstBuku = r->next;
    delete r;
    p->jmlBuku--;
}

// Hapus relasi b -> p dari list milik buku
void hapusRelasiBP(Buku* b, Peminjam* p) {
    RelasiBP *prev = nullptr, *r = b->firstPeminjam;
    while (r && r->peminjam != p) { prev = r; r = r->next; }
    if (!r) return;
    if (prev) prev->next = r->next; else b->firstPeminjam = r->next;
    delete r;
    b->jmlPeminjam--;
}

// ---------------- a. Penambahan buku ----------------
void tambahBuku() {
    string kode, judul; int copy;
    cout << "Kode buku  : "; cin >> kode; cin.ignore();
    if (cariBukuKode(kode)) { cout << "Kode sudah ada!\n"; return; }
    cout << "Judul buku : "; getline(cin, judul);
    if (cariBukuJudul(judul)) { cout << "Judul sudah ada!\n"; return; }
    cout << "Jumlah copy: "; cin >> copy;
    if (copy <= 0) { cout << "Jumlah copy harus > 0\n"; return; }

    Buku* b = new Buku{kode, judul, copy, copy, 0, nullptr, nullptr};
    if (!headBuku) headBuku = b;
    else { Buku* t = headBuku; while (t->next) t = t->next; t->next = b; }
    cout << "Buku berhasil ditambahkan.\n";
}

// ---------------- b. Penambahan peminjam ----------------
void tambahPeminjam() {
    string id, nama;
    cout << "ID peminjam   : "; cin >> id; cin.ignore();
    if (cariPeminjam(id)) { cout << "ID sudah ada!\n"; return; }
    cout << "Nama peminjam : "; getline(cin, nama);

    Peminjam* p = new Peminjam{id, nama, 0, nullptr, nullptr};
    if (!headPeminjam) headPeminjam = p;
    else { Peminjam* t = headPeminjam; while (t->next) t = t->next; t->next = p; }
    cout << "Peminjam berhasil ditambahkan.\n";
}

// ---------------- c. Penentuan relasi (pinjam buku) ----------------
void pinjamBuku() {
    string id, kode;
    cout << "ID peminjam : "; cin >> id;
    cout << "Kode buku   : "; cin >> kode;

    Peminjam* p = cariPeminjam(id);
    Buku* b = cariBukuKode(kode);
    if (!p) { cout << "Peminjam tidak ditemukan.\n"; return; }
    if (!b) { cout << "Buku tidak ditemukan.\n"; return; }
    if (p->jmlBuku >= MAX_PINJAM) { cout << "Maksimal " << MAX_PINJAM << " buku per peminjam.\n"; return; }
    if (sudahMeminjam(p, b)) { cout << "Peminjam sudah meminjam judul ini.\n"; return; }
    if (b->tersedia <= 0) { cout << "Semua copy buku sedang dipinjam.\n"; return; }

    // relasi sisi peminjam
    RelasiPB* rp = new RelasiPB{b, nullptr};
    if (!p->firstBuku) p->firstBuku = rp;
    else { RelasiPB* t = p->firstBuku; while (t->next) t = t->next; t->next = rp; }
    p->jmlBuku++;

    // relasi sisi buku (dan sebaliknya)
    RelasiBP* rb = new RelasiBP{p, nullptr};
    if (!b->firstPeminjam) b->firstPeminjam = rb;
    else { RelasiBP* t = b->firstPeminjam; while (t->next) t = t->next; t->next = rb; }
    b->jmlPeminjam++;
    b->tersedia--;
    cout << p->nama << " berhasil meminjam \"" << b->judul << "\".\n";
}

// (tambahan) pengembalian buku = memutus relasi
void kembalikanBuku() {
    string id, kode;
    cout << "ID peminjam : "; cin >> id;
    cout << "Kode buku   : "; cin >> kode;
    Peminjam* p = cariPeminjam(id);
    Buku* b = cariBukuKode(kode);
    if (!p || !b || !sudahMeminjam(p, b)) { cout << "Data relasi tidak ditemukan.\n"; return; }
    hapusRelasiPB(p, b);
    hapusRelasiBP(b, p);
    b->tersedia++;
    cout << "Buku dikembalikan.\n";
}

// ---------------- d. Hapus buku tertentu ----------------
void hapusBuku() {
    string kode;
    cout << "Kode buku yang dihapus: "; cin >> kode;
    Buku *prev = nullptr, *b = headBuku;
    while (b && b->kode != kode) { prev = b; b = b->next; }
    if (!b) { cout << "Buku tidak ditemukan.\n"; return; }

    // putus relasi dari sisi peminjam, lalu hapus child list buku
    RelasiBP* r = b->firstPeminjam;
    while (r) {
        hapusRelasiPB(r->peminjam, b);
        RelasiBP* del = r; r = r->next; delete del;
    }
    if (prev) prev->next = b->next; else headBuku = b->next;
    delete b;
    cout << "Buku beserta relasinya dihapus.\n";
}

// ---------------- e. Hapus peminjam tertentu ----------------
void hapusPeminjam() {
    string id;
    cout << "ID peminjam yang dihapus: "; cin >> id;
    Peminjam *prev = nullptr, *p = headPeminjam;
    while (p && p->id != id) { prev = p; p = p->next; }
    if (!p) { cout << "Peminjam tidak ditemukan.\n"; return; }

    // buku yang dipinjam otomatis dikembalikan
    RelasiPB* r = p->firstBuku;
    while (r) {
        hapusRelasiBP(r->buku, p);
        r->buku->tersedia++;
        RelasiPB* del = r; r = r->next; delete del;
    }
    if (prev) prev->next = p->next; else headPeminjam = p->next;
    delete p;
    cout << "Peminjam beserta relasinya dihapus.\n";
}

// ---------------- f. Tampilkan semua peminjam + bukunya ----------------
void tampilSemuaPeminjam() {
    if (!headPeminjam) { cout << "Belum ada peminjam.\n"; return; }
    for (Peminjam* p = headPeminjam; p; p = p->next) {
        cout << "[" << p->id << "] " << p->nama << " (" << p->jmlBuku << " buku)\n";
        if (!p->firstBuku) cout << "    - (tidak meminjam buku)\n";
        for (RelasiPB* r = p->firstBuku; r; r = r->next)
            cout << "    - " << r->buku->kode << " | " << r->buku->judul << "\n";
    }
}

// ---------------- g. Buku yang dipinjam peminjam tertentu ----------------
void tampilBukuDariPeminjam() {
    string id;
    cout << "ID peminjam : "; cin >> id;
    Peminjam* p = cariPeminjam(id);
    if (!p) { cout << "Peminjam tidak ditemukan.\n"; return; }
    cout << "Buku yang dipinjam " << p->nama << ":\n";
    if (!p->firstBuku) cout << "  (tidak ada)\n";
    for (RelasiPB* r = p->firstBuku; r; r = r->next)
        cout << "  - " << r->buku->kode << " | " << r->buku->judul << "\n";
}

// ---------------- h. Peminjam yang meminjam buku tertentu ----------------
void tampilPeminjamDariBuku() {
    string kode;
    cout << "Kode buku : "; cin >> kode;
    Buku* b = cariBukuKode(kode);
    if (!b) { cout << "Buku tidak ditemukan.\n"; return; }
    cout << "Peminjam buku \"" << b->judul << "\":\n";
    if (!b->firstPeminjam) cout << "  (tidak ada)\n";
    for (RelasiBP* r = b->firstPeminjam; r; r = r->next)
        cout << "  - " << r->peminjam->id << " | " << r->peminjam->nama << "\n";
}

// ---------------- i. Buku paling favorit & tidak favorit ----------------
void tampilFavorit() {
    if (!headBuku) { cout << "Belum ada buku.\n"; return; }
    int mx = 0;
    for (Buku* b = headBuku; b; b = b->next)
        if (b->jmlPeminjam > mx) mx = b->jmlPeminjam;

    cout << "Buku PALING FAVORIT:\n";
    if (mx == 0) cout << "  (belum ada buku yang dipinjam)\n";
    else for (Buku* b = headBuku; b; b = b->next)
        if (b->jmlPeminjam == mx)
            cout << "  - " << b->judul << " (" << mx << " peminjam)\n";

    cout << "Buku TIDAK FAVORIT (tidak pernah dipinjam):\n";
    bool ada = false;
    for (Buku* b = headBuku; b; b = b->next)
        if (b->jmlPeminjam == 0) { cout << "  - " << b->judul << "\n"; ada = true; }
    if (!ada) cout << "  (tidak ada)\n";
}

void tampilSemuaBuku() {
    if (!headBuku) { cout << "Belum ada buku.\n"; return; }
    for (Buku* b = headBuku; b; b = b->next)
        cout << b->kode << " | " << b->judul << " | copy tersedia "
             << b->tersedia << "/" << b->totalCopy << "\n";
}
