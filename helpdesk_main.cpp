#include <iostream>
#include <string>
#include "helpdesk_tipe_data.h"
#include "helpdesk_fungsi.h"
#include "helpdesk_prosedur.h"
#include "helpdesk_inovasi.h"

using namespace std;

/*
 * JUDUL     : HELPDESKKU - Program Utama
 * KAMUS     : pilihanMenu, kodeCari, posisi, tiketDitemukan
 * DESKRIPSI : Menu utama 0-9 memakai do-while
 */

int main() {
    inisialisasiData();

    do {
        cout << endl << "=== HELPDESKKU ===" << endl;
        cout << "Jumlah Tiket : " << jumlahTiket << " | Waktu Simulasi : " << waktuSimulasi << endl;
        cout << "1. Input Tiket" << endl;
        cout << "2. Tampil Semua Tiket" << endl;
        cout << "3. Cari Tiket berdasarkan Kode" << endl;
        cout << "4. Ubah Status Tiket" << endl;
        cout << "5. Hapus Tiket" << endl;
        cout << "6. Urutkan Tiket" << endl;
        cout << "7. Simulasi Aktivitas" << endl;
        cout << "8. Tampil Statistik" << endl;
        cout << "9. Rekomendasi Antrean, Peringatan SLA & Grafik ASCII" << endl;
        cout << "0. Keluar" << endl;

        pilihanMenu = bacaAngkaRentang("Pilih menu (0-9): ", 0, 9);

        if (pilihanMenu == 1) {
            inputTiket();
        } else if (pilihanMenu == 2) {
            tampilTiket();
        } else if (pilihanMenu == 3) {
            string kodeCari = bacaBarisAman("Masukkan kode tiket: ");
            int posisi = cariIndeksTiket(kodeCari);
            if (posisi >= 0) {
                TIKET tiketDitemukan = ambilTiketByKode(kodeCari);
                cout << "Ditemukan -> Kode: " << tiketDitemukan.kodeTiket
                     << " | Kategori: " << tiketDitemukan.kategori
                     << " | Status: " << tiketDitemukan.status
                     << " | Prioritas: " << tiketDitemukan.prioritasSkor << endl;
            } else {
                cout << "Tiket tidak ditemukan." << endl;
            }
        } else if (pilihanMenu == 4) {
            ubahStatusTiket();
        } else if (pilihanMenu == 5) {
            hapusTiket();
        } else if (pilihanMenu == 6) {
            urutkanTiket();
        } else if (pilihanMenu == 7) {
            simulasiAktivitas();
        } else if (pilihanMenu == 8) {
            tampilStatistik();
        } else if (pilihanMenu == 9) {
            rekomendasiAntrean();
            peringatanDanGrafikASCII();
        } else {
            cout << "Keluar dari HELPDESKKU." << endl;
        }
    } while (pilihanMenu != 0);

    return 0;
}