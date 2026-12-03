// ============================================================
// main.cpp  (MAIN)
// Menu utama program Data Perpustakaan (Multi Linked List)
// Compile: g++ main.cpp perpustakaan.cpp -o perpustakaan
// ============================================================
#include <iostream>
#include "perpustakaan.h"
using namespace std;

int main() {
    int pilih;
    do {
        cout << "\n===== DATA PERPUSTAKAAN (MLL) =====\n"
             << "1. Tambah buku\n"
             << "2. Tambah peminjam\n"
             << "3. Pinjam buku (tentukan relasi)\n"
             << "4. Hapus buku\n"
             << "5. Hapus peminjam\n"
             << "6. Tampil semua peminjam + bukunya\n"
             << "7. Tampil buku dari peminjam tertentu\n"
             << "8. Tampil peminjam dari buku tertentu\n"
             << "9. Tampil buku paling favorit & tidak favorit\n"
             << "10. Tampil semua buku\n"
             << "11. Kembalikan buku\n"
             << "0. Keluar\n"
             << "Pilih: ";
        cin >> pilih;
        switch (pilih) {
            case 1: tambahBuku(); break;
            case 2: tambahPeminjam(); break;
            case 3: pinjamBuku(); break;
            case 4: hapusBuku(); break;
            case 5: hapusPeminjam(); break;
            case 6: tampilSemuaPeminjam(); break;
            case 7: tampilBukuDariPeminjam(); break;
            case 8: tampilPeminjamDariBuku(); break;
            case 9: tampilFavorit(); break;
            case 10: tampilSemuaBuku(); break;
            case 11: kembalikanBuku(); break;
            case 0: cout << "Selesai.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
    return 0;
}
