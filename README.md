# HELPDESKKU

Sistem antrean tiket bantuan berbasis C++ untuk mencatat laporan, menentukan prioritas pengerjaan, dan memantau status tiket.

**Dywa Rusydi R.**  
NIM A11.2026.16980  
S1 Teknik Informatika, UDINUS Semarang

## Fitur

- Input tiket dengan kode unik
- Kategori Akun, Jaringan, Hardware, dan Lainnya
- Urgensi 1–5
- Pencarian tiket berdasarkan kode
- Perubahan status Menunggu, Diproses, dan Selesai
- Penghapusan tiket
- Pengurutan berdasarkan skor prioritas
- Simulasi waktu untuk melihat perubahan prioritas
- Statistik kategori dan status dalam tabel 4×3
- Rekomendasi urutan pengerjaan
- Peringatan tiket yang menunggu lebih dari 10 satuan waktu simulasi
- Grafik ASCII jumlah tiket per kategori
- Validasi kode, angka, rentang nilai, dan kapasitas maksimum 50 tiket

Skor prioritas dihitung dengan rumus:

```text
skor = urgensi × 2 + lama menunggu
```

## Struktur file

| File | Tugas |
| --- | --- |
| `helpdesk_tipe_data.h` | Struktur data tiket dan variabel global |
| `helpdesk_fungsi.h` | Perhitungan, pencarian, dan validasi |
| `helpdesk_prosedur.h` | Aksi-aksi menu utama |
| `helpdesk_inovasi.h` | Rekomendasi antrean, peringatan SLA, dan grafik ASCII |
| `helpdesk_main.cpp` | Menu utama 0–9 |

## Cara menjalankan

```bash
g++ -std=c++17 -Wall -Wextra -pedantic helpdesk_main.cpp -o helpdeskku
./helpdeskku
```

Data tiket disimpan di array selama program berjalan.
