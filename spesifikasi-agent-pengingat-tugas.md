# Spesifikasi Program untuk AI Agent: Pengingat Prioritas Tugas Mahasiswa

## 1. Konteks

Ini adalah program untuk UAS mata kuliah **Dasar Pemrograman** (mahasiswa semester 1, program studi Sistem Informasi). Program harus ditulis dalam **bahasa C standar**, dijalankan di **terminal/CMD Windows**, dan harus bisa dimengerti serta dijelaskan oleh mahasiswa pemula.

**Batasan gaya kode (penting):**
- Pakai fitur dasar saja: `struct`, array, fungsi, `if/else`, `for/while`, `switch`, rekursi.
- **Jangan** pakai pointer tingkat lanjut, `malloc`/alokasi dinamis, linked list, `typedef` rumit, macro rumit, atau library selain `stdio.h`, `string.h`, `stdlib.h`, `ctype.h`.
- Semua komentar dan teks tampilan program memakai **Bahasa Indonesia**.
- Kode rapi, nama variabel jelas, setiap fungsi diberi komentar singkat tentang tujuannya.
- Harus bisa dikompilasi dengan: `gcc tugas.c -o tugas` tanpa error dan tanpa warning berarti.
- Tampilan sederhana: tabel dari karakter `-` dan `|`. Jangan pakai karakter Unicode khusus atau kode warna ANSI.

## 2. Masalah yang Diselesaikan

Mahasiswa menerima tugas dari banyak mata kuliah dengan deadline berbeda-beda. Tanpa pencatatan yang jelas, tugas yang mendesak sering terlewat. Program ini mencatat tugas, mengurutkannya berdasarkan urgensi, mencari tugas tertentu, dan menampilkan ringkasan beban kerja.

## 3. Struktur Data

```c
#define MAX 100

struct Tugas {
    int  id;            // kunci unik, otomatis naik mulai dari 1
    char nama[50];      // nama tugas, boleh mengandung spasi
    char matkul[30];    // nama mata kuliah, boleh mengandung spasi
    int  sisaHari;      // sisa hari sampai deadline (negatif = terlambat)
    int  estJam;        // estimasi jam pengerjaan, harus > 0
    int  selesai;       // 0 = belum selesai, 1 = selesai
};

struct Tugas data[MAX];
int jumlah = 0;
```

## 4. Menu Program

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
Pilihan:
```

Menu berulang sampai pengguna memilih 0.

## 5. Fitur dan Aturan

### 5.1 Tambah tugas
- ID dibuat otomatis (id terakhir + 1).
- Input `nama` dan `matkul` memakai `fgets` agar spasi terbaca. Hilangkan karakter newline di akhir.
- Validasi: `sisaHari` harus angka (boleh negatif), `estJam` harus angka > 0.
- Jika input bukan angka atau tidak valid, tampilkan pesan error dan **minta input ulang**. Program tidak boleh macet atau looping tanpa henti.
- Jika `jumlah == MAX`, tampilkan pesan "Data penuh" dan tolak penambahan.

### 5.2 Tampilkan semua tugas
Tampilkan dalam tabel: ID, Nama, Mata Kuliah, Sisa Hari, Est. Jam, Selesai, Status Urgensi.
Jika data kosong, tampilkan "Data masih kosong."

**Status urgensi otomatis** (untuk tugas yang belum selesai):
- `TERLAMBAT`: sisaHari < 0
- `MENDESAK`: sisaHari 0 sampai 1
- `SEGERA`: sisaHari 2 sampai 3
- `AMAN`: sisaHari > 3
- Tugas yang sudah selesai ditampilkan dengan status `SELESAI`.

### 5.3 Sorting: Insertion Sort
- Urutkan array `data` berdasarkan `sisaHari` **naik** (yang paling mendesak di atas).
- Implementasi **Insertion Sort** manual (jangan pakai `qsort`).
- Jika data kosong, tampilkan "Data kosong, tidak ada yang diurutkan."
- Setelah sorting, tampilkan hasilnya.

### 5.4 Searching 1: Binary Search berdasarkan ID
- Binary Search hanya valid jika array terurut berdasarkan `id`.
- Karena sorting mengubah urutan, sebelum Binary Search **urutkan dulu berdasarkan id** (pakai fungsi sorting kecil terpisah, misalnya Insertion Sort by id pada salinan array agar urutan tampilan tidak berubah, atau pada array asli beserta pemberitahuan).
- Input ID harus divalidasi sebagai angka.
- Tampilkan detail tugas jika ditemukan, atau "Tugas dengan ID tersebut tidak ditemukan."

### 5.5 Searching 2: Linear Search berdasarkan mata kuliah
- Cari semua tugas yang `matkul`-nya sama (tidak peka huruf besar/kecil, misalnya "dasar pemrograman" cocok dengan "Dasar Pemrograman").
- Tampilkan semua hasil yang cocok dan jumlahnya. Jika tidak ada, tampilkan "Tidak ada tugas untuk mata kuliah tersebut."

### 5.6 Fungsi rekursif (wajib minimal satu, buat tiga)
Semua memakai pola **base case `n == 0`** dan **recursive case memproses elemen `n-1` lalu memanggil `n-1`**:

```c
int hitungBelumSelesai(struct Tugas d[], int n);   // jumlah tugas selesai == 0
int totalJamBelumSelesai(struct Tugas d[], int n); // jumlah estJam untuk tugas belum selesai
int hitungTerlambat(struct Tugas d[], int n);      // jumlah tugas belum selesai dengan sisaHari < 0
```

Beri komentar yang menjelaskan base case dan recursive case di tiap fungsi.

### 5.7 Ringkasan beban kerja
Tampilkan: jumlah tugas belum selesai, jumlah tugas terlambat, total jam kerja tersisa.
Jika total jam kerja tersisa > 20, tampilkan peringatan: "PERINGATAN: Beban kerja tinggi!"

### 5.8 Tandai selesai
Input ID, ubah `selesai` menjadi 1. Tangani kasus ID tidak ditemukan dan tugas yang sudah selesai.

### 5.9 Maju 1 hari
Kurangi `sisaHari` semua tugas yang belum selesai sebanyak 1.

### 5.10 Input yang aman
Buat fungsi pembantu, misalnya `bacaAngka()`, yang membaca input dengan `fgets` lalu mengonversi memakai `sscanf` atau `strtol`, dan mengembalikan status valid/tidak valid. Hindari `scanf("%d")` langsung agar tidak macet saat pengguna mengetik huruf.

## 6. Penyimpanan Data (opsional, nilai tambah)

- Simpan data ke `data_tugas.txt` saat keluar dan muat saat program mulai.
- Format satu baris per tugas, dipisahkan tanda `;`, contoh:
  `1;Laporan Praktikum;Dasar Pemrograman;3;2;0`
- Jika file belum ada, mulai dengan data kosong tanpa error.

## 7. Skenario Uji yang Harus Berjalan Benar

| No | Skenario | Jenis | Input | Expected |
|----|----------|-------|-------|----------|
| 1 | Tambah tugas normal | Valid | sisaHari=3, estJam=2 | Tersimpan, status SEGERA |
| 2 | estJam negatif | Invalid | estJam=-1 | Ditolak, minta input ulang |
| 3 | Input huruf di kolom angka | Invalid | sisaHari="abc" | Ditolak, program tidak macet |
| 4 | Sorting saat data kosong | Boundary | jumlah=0 | Pesan data kosong |
| 5 | Cari ID yang tidak ada | Boundary | id=999 | Pesan tidak ditemukan |
| 6 | Cari ID pertama dan terakhir | Boundary | id=1 dan id terakhir | Ditemukan |
| 7 | sisaHari negatif | Boundary | sisaHari=-2 | Status TERLAMBAT |

## 8. File yang Harus Dihasilkan Agent

Hasilkan **dua versi** kode agar mahasiswa bisa mendokumentasikan debugging secara jujur (soal UAS meminta temuan bug yang benar-benar ditemukan saat pengujian):

1. `versi1_awal.c`: versi sederhana yang fungsional, ditulis dengan cara yang paling lazim dilakukan pemula (misalnya memakai `scanf` langsung untuk input). Versi ini **tidak perlu** sengaja diberi bug, tetapi boleh memakai pendekatan sederhana yang wajar.
2. `versi2_final.c`: versi akhir dengan semua validasi dan perbaikan sesuai bagian 5.
3. `CATATAN_PERBEDAAN.md`: daftar perbedaan versi 1 dan versi 2, tiap item berisi: masalah yang muncul di versi 1, akar penyebab (sebutkan baris atau fungsi), potongan kode sebelum, potongan kode sesudah, dan dampak perbaikan. Hanya cantumkan perbedaan yang **benar-benar ada** di kedua file, jangan mengarang.
4. `data_tugas.txt`: contoh data awal (5 sampai 8 tugas realistis dari berbagai mata kuliah).
5. `CARA_MENJALANKAN.md`: langkah kompilasi dan menjalankan di CMD Windows dengan `gcc`.

## 9. Kriteria Selesai

- [ ] Kedua versi dikompilasi tanpa error dengan `gcc`
- [ ] Semua 7 skenario uji di bagian 7 menghasilkan output sesuai Expected pada versi 2
- [ ] Ada Insertion Sort, Binary Search, Linear Search, dan 3 fungsi rekursif
- [ ] Input huruf tidak membuat program macet pada versi 2
- [ ] Semua komentar dan tampilan dalam Bahasa Indonesia
- [ ] Kode cukup sederhana untuk dijelaskan oleh mahasiswa semester 1
