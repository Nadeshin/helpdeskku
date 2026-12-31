#ifndef HELPDESK_INOVASI_H
#define HELPDESK_INOVASI_H

#include <iostream>
#include <string>
#include "helpdesk_prosedur.h"

using namespace std;

/*
 * JUDUL     : HELPDESKKU - Inovasi (Sederhana, Tanpa \n)
 * KAMUS     : rekomendasiAntrean, peringatanDanGrafikASCII
 * DESKRIPSI : Urutan layanan tiket aktif, peringatan SLA, dan grafik ASCII per kategori memakai endl
 */

void rekomendasiAntrean() {
    TIKET antrean[MAKS_TIKET];
    int totalAktif = 0;

    x = 0;
    while (x < jumlahTiket) {
        if (daftarTiket[x].status != 2) {
            antrean[totalAktif] = daftarTiket[x];
            totalAktif = totalAktif + 1;
        }
        x = x + 1;
    }

    if (totalAktif == 0) {
        cout << endl << "Tidak ada tiket aktif." << endl;
        return;
    }

    int luar = 0;
    int dalam = 0;
    TIKET tukar;

    while (luar < totalAktif - 1) {
        dalam = 0;
        while (dalam < totalAktif - 1 - luar) {
            if (antrean[dalam].prioritasSkor < antrean[dalam + 1].prioritasSkor) {
                tukar = antrean[dalam];
                antrean[dalam] = antrean[dalam + 1];
                antrean[dalam + 1] = tukar;
            }
            dalam = dalam + 1;
        }
        luar = luar + 1;
    }

    cout << endl << "=== URUTAN LAYANAN DISARANKAN ===" << endl;
    x = 0;
    while (x < totalAktif) {
        cout << (x + 1) << ". " << antrean[x].kodeTiket
             << " | kategori: " << antrean[x].kategori
             << " | skor: " << antrean[x].prioritasSkor
             << " | status: " << antrean[x].status << endl;
        x = x + 1;
    }
}

void peringatanDanGrafikASCII() {
    int batasSLA = 10;
    int jumlahPeringatan = 0;

    cout << endl << "=== PERINGATAN SLA (> " << batasSLA << ") ===" << endl;
    x = 0;
    while (x < jumlahTiket) {
        if (daftarTiket[x].status != 2 && (waktuSimulasi - daftarTiket[x].waktuMasuk) > batasSLA) {
            cout << "- " << daftarTiket[x].kodeTiket
                 << " (menunggu " << (waktuSimulasi - daftarTiket[x].waktuMasuk) << ")" << endl;
            jumlahPeringatan = jumlahPeringatan + 1;
        }
        x = x + 1;
    }
    if (jumlahPeringatan == 0) {
        cout << "Aman, belum ada tiket lewat batas SLA." << endl;
    }

    sinkronkanRekapanStatus();
    cout << endl << "=== GRAFIK REKAPANSTATUS PER KATEGORI ===" << endl;

    int kat = 0;
    int total = 0;
    int bar = 0;

    while (kat < JML_KATEGORI) {
        total = rekapanstatus[kat][0] + rekapanstatus[kat][1] + rekapanstatus[kat][2];
        cout << "kategori " << kat << " (" << total << "): ";

        bar = 0;
        while (bar < total) {
            cout << "#";
            bar = bar + 1;
        }
        cout << endl;
        kat = kat + 1;
    }
}

#endif