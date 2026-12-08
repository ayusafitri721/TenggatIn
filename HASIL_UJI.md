# Hasil Uji 7 Skenario

Pengujian dilakukan dengan `gcc` (versi 13, ekosistem MinGW/GCC) di baris
perintah, input diberikan otomatis lewat pipe. Kolom **Actual** adalah keluaran
nyata yang diamati.

- Versi 1 = `versi1_awal.c` (dikompilasi ke `tugas`)
- Versi 2 = `versi2_final.c` (dikompilasi ke `tugas`)

## Ringkasan

| No | Skenario | Expected | Actual versi 1 | Actual versi 2 |
|----|----------|----------|----------------|----------------|
| 1 | Tambah tugas normal (sisaHari=3, estJam=2) | Tersimpan, status SEGERA | Sesuai (SEGERA) | Sesuai (SEGERA) |
| 2 | estJam negatif (estJam=-1) | Ditolak, minta input ulang | **GAGAL**: -1 diterima & tersimpan | Sesuai (ditolak, minta ulang) |
| 3 | Input huruf di kolom angka (sisaHari="abc") | Ditolak, program tidak macet | **GAGAL**: program macet (loop tak berhenti) | Sesuai (ditolak, lanjut) |
| 4 | Sorting saat data kosong | Pesan data kosong | Sesuai | Sesuai |
| 5 | Cari ID yang tidak ada (999) | Pesan tidak ditemukan | Sesuai | Sesuai |
| 6 | Cari ID pertama & terakhir | Ditemukan | Sebagian: benar saat belum diurutkan, **GAGAL** setelah sorting | Sesuai (selalu benar) |
| 7 | sisaHari negatif (sisaHari=-2) | Status TERLAMBAT | Sesuai (TERLAMBAT) | Sesuai (TERLAMBAT) |

## Detail Bukti

### Skenario 1 - Tambah tugas normal

- Input: `1` (tambah), nama `Belajar UAS`, matkul `Dasar Pemrograman`,
  sisaHari `3`, estJam `2`, lalu `2` (tampilkan).
- Expected: tersimpan dengan status SEGERA.
- Actual versi 2: baris tabel
  `| 1 | Belajar UAS | Dasar Pemrograman | 3 | 2 | Tidak | SEGERA |` -> **Sesuai**.
- Actual versi 1: hasil sama -> **Sesuai**.

### Skenario 2 - estJam negatif

- Input: estJam `-1`.
- Expected: ditolak lalu minta input ulang.
- Actual versi 2: muncul `Input tidak valid. Masukkan angka lebih dari 0:` lalu
  melanjutkan setelah input benar -> **Sesuai**.
- Actual versi 1: langsung `Tugas berhasil ditambahkan` dengan
  `Est.Jam = -1` -> **GAGAL** (lihat CATATAN_PERBEDAAN item 2).

### Skenario 3 - Input huruf di kolom angka

- Input: sisaHari `abc`.
- Expected: ditolak, program tidak macet.
- Actual versi 2: muncul `Input tidak valid. Masukkan angka:` lalu melanjutkan
  setelah input benar -> **Sesuai**.
- Actual versi 1: setelah `abc`, program menambah tugas berulang-ulang tanpa
  henti (id naik terus sampai proses dihentikan paksa) -> **GAGAL**
  (lihat CATATAN_PERBEDAAN item 1).

### Skenario 4 - Sorting saat data kosong

- Input: `3` (urutkan) dengan data kosong.
- Actual versi 2: `Data kosong, tidak ada yang diurutkan.` -> **Sesuai**.
- Actual versi 1: pesan sama -> **Sesuai**.

### Skenario 5 - Cari ID yang tidak ada

- Input: `4` (cari ID) lalu `999`.
- Actual versi 2: `Tugas dengan ID tersebut tidak ditemukan.` -> **Sesuai**.
- Actual versi 1: pesan sama -> **Sesuai**.

### Skenario 6 - Cari ID pertama dan terakhir

- Input: cari `1` lalu cari `7` (id terakhir dari data contoh).
- Actual versi 2: `Tugas ditemukan` untuk id 1 dan id 7 -> **Sesuai**,
  termasuk setelah data diurutkan (karena salinan diurutkan by id lebih dulu).
- Actual versi 1: benar saat data belum diurutkan. Namun setelah menu 3
  (sorting), pencarian id 1 pada data yang berisi id 1,2,3 menghasilkan
  `Tugas dengan ID tersebut tidak ditemukan` -> **GAGAL**
  (lihat CATATAN_PERBEDAAN item 3).

### Skenario 7 - sisaHari negatif

- Input: sisaHari `-2`.
- Actual versi 2: baris tabel berstatus `TERLAMBAT` -> **Sesuai**.
- Actual versi 1: status sama `TERLAMBAT` -> **Sesuai**.

## Kesimpulan

- **Versi 2 lolos seluruh 7 skenario.**
- **Versi 1 gagal pada skenario 2, 3, dan 6 (bagian setelah sorting).**
  Kegagalan ini nyata dan terdokumentasi di `CATATAN_PERBEDAAN.md`.
