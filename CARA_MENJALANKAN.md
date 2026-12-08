# Cara Menjalankan Program (Windows / CMD)

Program **Pengingat Prioritas Tugas Mahasiswa** ditulis dalam bahasa C dan
dijalankan dari Command Prompt (CMD) Windows.

## 1. Persiapan: memasang compiler gcc

Butuh compiler `gcc`. Cara termudah di Windows adalah lewat **MinGW-w64**.

1. Unduh MinGW-w64 dari situs resmi (misalnya paket dari
   <https://www.mingw-w64.org/downloads/> atau lewat MSYS2).
2. Pasang, lalu tambahkan folder `bin` MinGW ke **PATH** Windows:
   - Buka menu "Edit the system environment variables".
   - Klik **Environment Variables**.
   - Pada `Path`, klik **Edit** -> **New**, lalu arahkan ke folder `bin`
     MinGW (contoh: `C:\mingw64\bin`).
   - Simpan.
3. Buka CMD baru, lalu cek instalasi:

   ```cmd
   gcc --version
   ```

   Jika muncul versi gcc, berarti sudah siap.

## 2. Kompilasi

Masuk ke folder tempat file program disimpan, lalu kompilasi.

```cmd
cd C:\tenggatin
gcc versi2_final.c -o tugas
```

Penjelasan:
- `versi2_final.c`  = file sumber yang dikompilasi (versi final).
- `-o tugas`        = nama file program hasil (`tugas.exe`).

Untuk versi awal, ganti nama filenya:

```cmd
gcc versi1_awal.c -o tugas_versi1
```

## 3. Menjalankan

```cmd
tugas
```

atau langsung:

```cmd
tugas.exe
```

## 3b. Versi tampilan berwarna + animasi (opsional, untuk presentasi)

Ada file tambahan `versi3_tampilan.c` yang menampilkan warna dan animasi
(banner mengetik, loading bar, spinner, baris muncul berurutan).

> Perhatian: versi ini memakai kode warna ANSI, sehingga **melanggar aturan
> spesifikasi** yang melarang warna ANSI. Pakai `versi2_final.c` untuk
> dikumpulkan, dan `versi3_tampilan.c` hanya untuk presentasi/demo.
> Disarankan dijalankan di **Windows Terminal** atau CMD Windows 10 ke atas
> agar warnanya muncul.

```cmd
gcc versi3_tampilan.c -o tugas_keren
tugas_keren
```

## 4. Catatan file data

- Saat program ditutup (pilihan `0`), data otomatis disimpan ke
  `data_tugas.txt` di folder yang sama saat menjalankan.
- Saat program dibuka, data dari `data_tugas.txt` dimuat kembali.
- Jika `data_tugas.txt` belum ada, program mulai dengan data kosong tanpa
  error.
- Contoh data awal sudah disediakan pada file `data_tugas.txt`. Untuk mencoba
  dari data contoh itu, letakkan `data_tugas.txt` satu folder dengan `tugas`
  sebelum menjalankan.

Isi `data_tugas.txt` (satu tugas per baris, dipisah `;`):

```
id;nama;matakuliah;sisaHari;estJam;selesai
1;Laporan Praktikum Algoritma;Dasar Pemrograman;3;2;0
```

## 5. Alur pemakaian singkat

```
Pilihan: 1        -> Tambah tugas (isi nama, matkul, sisa hari, est jam)
Pilihan: 2        -> Tampilkan semua tugas
Pilihan: 3        -> Urutkan berdasarkan sisa hari (Insertion Sort)
Pilihan: 4        -> Cari berdasarkan ID (Binary Search)
Pilihan: 5        -> Cari berdasarkan mata kuliah (Linear Search)
Pilihan: 6        -> Ringkasan beban kerja
Pilihan: 7        -> Tandai tugas selesai
Pilihan: 8        -> Maju 1 hari
Pilihan: 0        -> Simpan lalu keluar
```

## 6. Jika muncul masalah

- **`gcc` tidak dikenali**: PATH MinGW belum benar. Ulangi langkah 1 dan buka
  CMD baru.
- **Program tampak berhenti**: pastikan mengisi input lalu tekan Enter.
  Pada versi 2, input huruf akan diminta ulang dan tidak membuat program macet.
- **Ikon/simbol aneh**: program sengaja hanya memakai karakter `-` dan `|`
  supaya tampil rapi di CMD.
