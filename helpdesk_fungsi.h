#ifndef HELPDESK_FUNGSI_H
#define HELPDESK_FUNGSI_H

#include <iostream>
#include <string>
#include "helpdesk_tipe_data.h"

using namespace std;

/*
 * JUDUL     : HELPDESKKU - Kumpulan Fungsi
 * KAMUS     : cekRentangValid, parseAngkaAman, bacaBarisAman, bacaAngkaRentang, hitungPrioritas, cariIndeksTiket, ambilTiketByKode, hitungDurasi, hitungRataRataSelesai
 * DESKRIPSI : Fungsi validasi input, pencarian, prioritas, durasi, dan rata-rata
 */

bool cekRentangValid(int nilai, int batasBawah, int batasAtas) {
    if (nilai >= batasBawah && nilai <= batasAtas) {
        return true;
    }
    return false;
}

bool parseAngkaAman(string teks, int &hasil) {
    int idx = 0;
    int tanda = 1;
    long nilaiSementara = 0;
    int panjang = (int)teks.length();

    while (idx < panjang && (teks[idx] == ' ' || teks[idx] == '\t' || teks[idx] == '\r')) {
        idx = idx + 1;
    }

    if (idx >= panjang) {
        return false;
    }

    if (teks[idx] == '-') {
        tanda = -1;
        idx = idx + 1;
    } else if (teks[idx] == '+') {
        idx = idx + 1;
    }

    if (idx >= panjang) {
        return false;
    }

    while (idx < panjang) {
        char c = teks[idx];
        if (c < '0' || c > '9') {
            return false;
        }
        nilaiSementara = nilaiSementara * 10 + (c - '0');
        idx = idx + 1;
    }

    hasil = (int)(nilaiSementara * tanda);
    return true;
}

string bacaBarisAman(string label) {
    string baris = "";
    cout << label;
    getline(cin, baris);
    return baris;
}

int bacaAngkaRentang(string label, int batasBawah, int batasAtas) {
    int nilai = 0;
    bool valid = false;

    while (!valid) {
        string inputTeks = bacaBarisAman(label);
        if (parseAngkaAman(inputTeks, nilai) && cekRentangValid(nilai, batasBawah, batasAtas)) {
            valid = true;
        } else {
            cout << "Input tidak valid. Masukkan angka antara " << batasBawah << " sampai " << batasAtas << "." << endl;
        }
    }

    return nilai;
}

int hitungPrioritas(int urgensi, int lamaTunggu) {
    int tungguAman = lamaTunggu;
    if (tungguAman < 0) {
        tungguAman = 0;
    }
    return (urgensi * 2) + tungguAman;
}

int cariIndeksTiket(string kodeCari) {
    int ketemu = -1;
    x = 0;

    while (x < jumlahTiket && ketemu == -1) {
        if (daftarTiket[x].kodeTiket == kodeCari) {
            ketemu = x;
        }
        x = x + 1;
    }

    return ketemu;
}

TIKET ambilTiketByKode(string kodeCari) {
    TIKET kosong;
    kosong.kodeTiket = "";
    kosong.kategori = -1;
    kosong.urgensi = 0;
    kosong.waktuMasuk = 0;
    kosong.waktuSelesai = -1;
    kosong.prioritasSkor = 0;
    kosong.status = -1;

    int posisi = cariIndeksTiket(kodeCari);
    if (posisi >= 0 && posisi < jumlahTiket) {
        return daftarTiket[posisi];
    }

    return kosong;
}

int hitungDurasi(TIKET itemTiket) {
    if (itemTiket.status != 2 || itemTiket.waktuSelesai < 0) {
        return -1;
    }
    return itemTiket.waktuSelesai - itemTiket.waktuMasuk;
}

double hitungRataRataSelesai() {
    int totalDurasi = 0;
    int jumlahSelesai = 0;
    int durasi = 0;

    x = 0;
    while (x < jumlahTiket) {
        durasi = hitungDurasi(daftarTiket[x]);
        if (durasi >= 0) {
            totalDurasi = totalDurasi + durasi;
            jumlahSelesai = jumlahSelesai + 1;
        }
        x = x + 1;
    }

    if (jumlahSelesai == 0) {
        return 0.0;
    }

    return (double)totalDurasi / (double)jumlahSelesai;
}

#endif