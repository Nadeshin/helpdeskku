#ifndef HELPDESK_TIPE_DATA_H
#define HELPDESK_TIPE_DATA_H

#include <string>

using namespace std;

/*
 * JUDUL     : HELPDESKKU - Tipe Data & Variabel Global
 * KAMUS     : MAKS_TIKET, JML_KATEGORI, JML_STATUS, struct TIKET, daftarTiket, rekapanstatus, jumlahTiket, waktuSimulasi, pilihanMenu, x
 * DESKRIPSI : Batas array statis, struktur tiket, dan variabel global di luar main()
 */
#define MAKS_TIKET 50
#define JML_KATEGORI 4
#define JML_STATUS 3

struct TIKET {
    string kodeTiket;
    int kategori;
    int urgensi;
    int waktuMasuk;
    int waktuSelesai;
    int prioritasSkor;
    int status;
};

TIKET daftarTiket[MAKS_TIKET];
int rekapanstatus[JML_KATEGORI][JML_STATUS];
int jumlahTiket = 0;
int waktuSimulasi = 0;
int pilihanMenu = 0;
int x = 0;

#endif