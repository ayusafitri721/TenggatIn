# TenggatIn - Pengingat Prioritas Tugas Mahasiswa

Program terminal berbahasa C untuk mencatat tugas kuliah, mengurutkannya
berdasarkan urgensi, mencari tugas tertentu, dan menampilkan ringkasan beban
kerja. Dibuat untuk UAS mata kuliah **Dasar Pemrograman** (Program Studi
Sistem Informasi).

Seluruh kode ditulis dengan gaya mahasiswa semester 1: hanya `struct`, array,
fungsi, `if/else`, `for/while`, `switch`, dan rekursi. Tidak ada pointer tingkat
lanjut, `malloc`, atau linked list. Semua komentar dan tampilan berbahasa
Indonesia.

## Daftar Isi

- [Fitur](#fitur)
- [Struktur File](#struktur-file)
- [Cara Kompilasi dan Menjalankan](#cara-kompilasi-dan-menjalankan)
- [Menu Program](#menu-program)
- [Tiga Versi Program](#tiga-versi-program)
- [Format Data](#format-data)
- [Fungsi Penting](#fungsi-penting)
- [Hasil Uji](#hasil-uji)
- [Catatan](#catatan)

## Fitur

- Tambah tugas lengkap dengan nama, mata kuliah, sisa hari, dan estimasi jam.
- Status urgensi otomatis: `TERLAMBAT`, `MENDESAK`, `SEGERA`, `AMAN`, `SELESAI`.
- Urutkan tugas berdasarkan sisa hari (Insertion Sort).
- Cari tugas berdasarkan ID (Binary Search).
- Cari tugas berdasarkan mata kuliah (Linear Search, tidak peka huruf besar/kecil).
- Ringkasan beban kerja (jumlah belum selesai, jumlah terlambat, total jam).
- Tandai tugas selesai dan maju 1 hari.
- Simpan/muat data ke `data_tugas.txt` secara otomatis.
- Input aman: mengetik huruf pada kolom angka tidak membuat program macet.

## Struktur File

| File | Keterangan |
|------|------------|
| `versi1_awal.c` | Versi awal, sederhana (ada bug yang memang ditemukan saat uji). |
| `versi2_final.c` | **Versi final & utama**, sesuai seluruh aturan spesifikasi. |
| `versi3_tampilan.c` | Versi presentasi: ASCII art, warna ANSI, dan animasi. |
| `data_tugas.txt` | File kerja program: otomatis dimuat saat mulai, ditimpa saat keluar. |
| `data_contoh.txt` | Salinan bersih 7 tugas, untuk dilampirkan sebagai "contoh data". |
| `data_uji.txt` | Data untuk skenario test log (mencakup semua status urgensi). |
| `CATATAN_PERBEDAAN.md` | Daftar perbedaan versi 1 vs versi 2 beserta buktinya. |
| `HASIL_UJI.md` | Laporan hasil uji 7 skenario (Expected vs Actual). |
| `CARA_MENJALANKAN.md` | Panduan kompilasi dan menjalankan di CMD Windows. |
| `spesifikasi-agent-pengingat-tugas.md` | Spesifikasi tugas. |

## Cara Kompilasi dan Menjalankan

Butuh compiler `gcc` (Windows: MinGW-w64 dimasukkan ke PATH).

### CMD Windows

```cmd
gcc versi2_final.c -o tugas
tugas
```

### Linux / WSL

```bash
gcc versi2_final.c -o tugas
./tugas
```

### Versi presentasi (warna + animasi)

```cmd
gcc versi3_tampilan.c -o tugas_keren
tugas_keren
```

> Jalankan `versi3` di Windows Terminal / CMD Windows 10 ke atas agar warnanya
> muncul.

## Menu Program

```
===== PENGINGAT PRIORITAS TUGAS MAHASISWA =====
1. Tambah tugas
2. Tampilkan semua tugas
3. Urutkan tugas berdasarkan sisa hari (Insertion Sort)
4. Cari tugas berdasarkan ID (Binary Search)
5. Cari tugas berdasarkan mata kuliah (Linear Search)
6. Ringkasan beban kerja
7. Tandai tugas selesai
8. Maju 1 hari (kurangi sisaHari semua tugas)
0. Keluar
```

## Tiga Versi Program

- **`versi1_awal.c`** - Ditulis dengan cara paling lazim pemula (memakai
  `scanf` langsung, tanpa validasi). Dipakai sebagai bahan laporan debugging.
  Gagal pada skenario estJam negatif, input huruf, dan pencarian ID setelah
  sorting.
- **`versi2_final.c`** - Versi akhir dengan semua validasi dan perbaikan.
  **Ini yang dipakai/dikumpulkan.**
- **`versi3_tampilan.c`** - Sama seperti versi 2, ditambah warna, ASCII art,
  dan animasi. Untuk presentasi; melanggar larangan warna ANSI pada spesifikasi
  sehingga tidak untuk dikumpulkan.

## Format Data

`data_tugas.txt` menyimpan satu tugas per baris, dipisahkan tanda `;`:

```
id;nama;matakuliah;sisaHari;estJam;selesai
```

Contoh:

```
1;Laporan Praktikum Algoritma;Dasar Pemrograman;3;2;0
```

- `selesai` = `0` (belum) atau `1` (sudah).
- Jika file belum ada, program mulai dengan data kosong tanpa error.

Catatan penting: `data_tugas.txt` **ditimpa setiap kali program keluar**, jadi
isinya berubah setelah dijalankan. Untuk laporan, lampirkan salinan bersih
`data_contoh.txt`, dan gunakan `data_uji.txt` (berisi semua tingkat urgensi)
saat menguji.

## Fungsi Penting

**Input dan validasi**
- `bacaAngka(int *hasil)` - membaca angka dengan `fgets` + `sscanf` supaya input
  huruf tidak membuat program macet.

**Penyimpanan dan tampilan**
- `statusUrgensi`, `warnaStatus` - menentukan status/label urgensi.
- `tampilkanHeader`, `tampilkanSatuTugas`, `tampilkanSemua` - mencetak tabel.

**Sorting**
- `insertionSortSisaHari` - Insertion Sort berdasarkan sisa hari.
- `insertionSortId` - Insertion Sort pada salinan berdasarkan ID (untuk Binary
  Search).

**Searching**
- `binarySearchId` - Binary Search berdasarkan ID.
- `matkulSama`, `linearSearchMatkul` - Linear Search mata kuliah (tidak peka
  huruf besar/kecil).

**Rekursif (tiga buah, pola base case `n == 0`)**
- `hitungBelumSelesai`
- `totalJamBelumSelesai`
- `hitungTerlambat`

**Simpan/muat**
- `simpanData`, `muatData` - menulis/membaca `data_tugas.txt`.

## Hasil Uji

| No | Skenario | Expected | Versi 1 | Versi 2 |
|----|----------|----------|---------|---------|
| 1 | Tambah normal (sisaHari=3, estJam=2) | Tersimpan, SEGERA | Lolos | Lolos |
| 2 | estJam negatif (-1) | Ditolak, minta ulang | Gagal | Lolos |
| 3 | Input huruf "abc" di kolom angka | Ditolak, tidak macet | Gagal | Lolos |
| 4 | Sorting saat data kosong | Pesan data kosong | Lolos | Lolos |
| 5 | Cari ID tidak ada (999) | Tidak ditemukan | Lolos | Lolos |
| 6 | Cari ID pertama & terakhir | Ditemukan | Gagal (setelah sorting) | Lolos |
| 7 | sisaHari negatif (-2) | TERLAMBAT | Lolos | Lolos |

Rincian lengkap ada di [`HASIL_UJI.md`](HASIL_UJI.md).

## Catatan

- Program hanya memakai pustaka `stdio.h`, `string.h`, `stdlib.h`, `ctype.h`
  (versi 3 menambah `unistd.h`/`windows.h` untuk animasi).
- Tampilan versi 2 memakai tabel sederhana dari karakter `-` dan `|`, sesuai
  spesifikasi (tanpa Unicode dan tanpa warna ANSI).
- Gaya ASCII art pada `versi3_tampilan.c` diadaptasi dari
  [asciiart.eu](https://www.asciiart.eu).
- Mata kuliah: Dasar Pemrograman - Semester 1 - Sistem Informasi.
