#ifndef HELPDESK_PROSEDUR_H
#define HELPDESK_PROSEDUR_H

#include <iostream>
#include <string>
#include "helpdesk_fungsi.h"

using namespace std;

/*
 * JUDUL     : HELPDESKKU - Kumpulan Prosedur
 * KAMUS     : inisialisasiData, sinkronkanRekapanStatus, inputTiket, tampilTiket, ubahStatusTiket, hapusTiket, urutkanTiket, simulasiAktivitas, tampilStatistik
 * DESKRIPSI : Inisialisasi, CRUD tiket, pengurutan, simulasi, dan statistik
 */

void sinkronkanRekapanStatus() {
    int baris = 0;
    int kolom = 0;

    while (baris < JML_KATEGORI) {
        kolom = 0;
        while (kolom < JML_STATUS) {
            rekapanstatus[baris][kolom] = 0;
            kolom = kolom + 1;
        }
        baris = baris + 1;
    }

    x = 0;
    while (x < jumlahTiket) {
        int kat = daftarTiket[x].kategori;
        int st = daftarTiket[x].status;
        if (cekRentangValid(kat, 0, JML_KATEGORI - 1) && cekRentangValid(st, 0, JML_STATUS - 1)) {
            rekapanstatus[kat][st] = rekapanstatus[kat][st] + 1;
        }
        x = x + 1;
    }
}

void inisialisasiData() {
    jumlahTiket = 0;
    waktuSimulasi = 0;
    pilihanMenu = 0;
    x = 0;
    sinkronkanRekapanStatus();
}

void inputTiket() {
    if (jumlahTiket >= MAKS_TIKET) {
        cout << "Kapasitas tiket penuh (" << MAKS_TIKET << ")." << endl;
        return;
    }

    TIKET baru;
    baru.kodeTiket = bacaBarisAman("Masukkan kode tiket: ");

    while (baru.kodeTiket == "" || cariIndeksTiket(baru.kodeTiket) != -1) {
        if (baru.kodeTiket == "") {
            cout << "Kode tiket tidak boleh kosong." << endl;
        } else {
            cout << "Kode tiket sudah dipakai. Masukkan kode lain." << endl;
        }
        baru.kodeTiket = bacaBarisAman("Masukkan kode tiket: ");
    }

    cout << "Kategori (0=Akun, 1=Jaringan, 2=Hardware, 3=Lainnya)" << endl;
    baru.kategori = bacaAngkaRentang("Pilih kategori (0-3): ", 0, JML_KATEGORI - 1);

    baru.urgensi = bacaAngkaRentang("Masukkan urgensi (1-5): ", 1, 5);
    baru.waktuMasuk = bacaAngkaRentang("Masukkan waktu masuk (>=0): ", 0, 100000);
    baru.waktuSelesai = -1;
    baru.status = 0;
    baru.prioritasSkor = hitungPrioritas(baru.urgensi, waktuSimulasi - baru.waktuMasuk);

    daftarTiket[jumlahTiket] = baru;
    jumlahTiket = jumlahTiket + 1;
    sinkronkanRekapanStatus();

    cout << "Tiket berhasil ditambahkan." << endl;
}

void tampilTiket() {
    if (jumlahTiket == 0) {
        cout << "Belum ada data tiket." << endl;
        return;
    }

    cout << endl << "--- DAFTAR TIKET ---" << endl;
    x = 0;
    while (x < jumlahTiket) {
        cout << (x + 1) << ". Kode: " << daftarTiket[x].kodeTiket
             << " | kategori: " << daftarTiket[x].kategori
             << " | Urgensi: " << daftarTiket[x].urgensi
             << " | Masuk: " << daftarTiket[x].waktuMasuk
             << " | Selesai: " << daftarTiket[x].waktuSelesai
             << " | Prioritas: " << daftarTiket[x].prioritasSkor
             << " | status: " << daftarTiket[x].status << endl;
        x = x + 1;
    }
}

void ubahStatusTiket() {
    if (jumlahTiket == 0) {
        cout << "Belum ada data tiket." << endl;
        return;
    }

    string kodeCari = bacaBarisAman("Masukkan kode tiket yang diubah statusnya: ");
    int idx = cariIndeksTiket(kodeCari);
    if (idx == -1) {
        cout << "Tiket tidak ditemukan." << endl;
        return;
    }

    cout << "Status (0=Menunggu, 1=Diproses, 2=Selesai)" << endl;
    int statusBaru = bacaAngkaRentang("Pilih status baru (0-2): ", 0, JML_STATUS - 1);

    daftarTiket[idx].status = statusBaru;
    if (statusBaru == 2) {
        int waktuSelesaiInput = bacaAngkaRentang("Masukkan waktu selesai (>= waktu masuk): ", daftarTiket[idx].waktuMasuk, 100000);
        daftarTiket[idx].waktuSelesai = waktuSelesaiInput;
        if (waktuSelesaiInput > waktuSimulasi) {
            waktuSimulasi = waktuSelesaiInput;
        }
    } else {
        daftarTiket[idx].waktuSelesai = -1;
    }

    daftarTiket[idx].prioritasSkor = hitungPrioritas(daftarTiket[idx].urgensi, waktuSimulasi - daftarTiket[idx].waktuMasuk);
    sinkronkanRekapanStatus();

    cout << "Status tiket berhasil diperbarui." << endl;
}

void hapusTiket() {
    if (jumlahTiket == 0) {
        cout << "Belum ada data tiket." << endl;
        return;
    }

    string kodeCari = bacaBarisAman("Masukkan kode tiket yang akan dihapus: ");
    int idx = cariIndeksTiket(kodeCari);
    if (idx == -1) {
        cout << "Tiket tidak ditemukan." << endl;
        return;
    }

    x = idx;
    while (x < jumlahTiket - 1) {
        daftarTiket[x] = daftarTiket[x + 1];
        x = x + 1;
    }
    jumlahTiket = jumlahTiket - 1;
    sinkronkanRekapanStatus();

    cout << "Tiket berhasil dihapus." << endl;
}

void urutkanTiket() {
    if (jumlahTiket <= 1) {
        cout << "Data tiket belum cukup untuk diurutkan." << endl;
        return;
    }

    int luar = 0;
    int dalam = 0;
    TIKET sementara;

    while (luar < jumlahTiket - 1) {
        dalam = 0;
        while (dalam < jumlahTiket - 1 - luar) {
            bool perluTukar = false;
            if (daftarTiket[dalam].prioritasSkor < daftarTiket[dalam + 1].prioritasSkor) {
                perluTukar = true;
            } else if (daftarTiket[dalam].prioritasSkor == daftarTiket[dalam + 1].prioritasSkor &&
                       daftarTiket[dalam].waktuMasuk > daftarTiket[dalam + 1].waktuMasuk) {
                perluTukar = true;
            }

            if (perluTukar) {
                sementara = daftarTiket[dalam];
                daftarTiket[dalam] = daftarTiket[dalam + 1];
                daftarTiket[dalam + 1] = sementara;
            }
            dalam = dalam + 1;
        }
        luar = luar + 1;
    }

    cout << "Daftar tiket berhasil diurutkan berdasarkan prioritas." << endl;
}

void simulasiAktivitas() {
    int langkah = bacaAngkaRentang("Masukkan penambahan waktu simulasi (1-1000): ", 1, 1000);
    waktuSimulasi = waktuSimulasi + langkah;

    x = 0;
    while (x < jumlahTiket) {
        if (daftarTiket[x].status != 2) {
            daftarTiket[x].prioritasSkor = hitungPrioritas(daftarTiket[x].urgensi, waktuSimulasi - daftarTiket[x].waktuMasuk);
        }
        x = x + 1;
    }

    cout << "Waktu simulasi sekarang: " << waktuSimulasi << endl;
}

void tampilStatistik() {
    sinkronkanRekapanStatus();
    cout << endl << "--- STATISTIK REKAPANSTATUS (Kategori x Status) ---" << endl;
    cout << "Kategori | Menunggu(0) | Diproses(1) | Selesai(2)" << endl;

    int baris = 0;
    while (baris < JML_KATEGORI) {
        cout << "   " << baris << "     |      " << rekapanstatus[baris][0]
             << "      |      " << rekapanstatus[baris][1]
             << "      |     " << rekapanstatus[baris][2] << endl;
        baris = baris + 1;
    }

    cout << "Rata-rata durasi tiket selesai: " << hitungRataRataSelesai() << endl;
}

#endif