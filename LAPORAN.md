<div style="text-align:center">
<img src="aset/image1.png" width="160">
<h1 style="border:none; margin-bottom:0">LAPORAN UAS</h1>
<h2 style="color:#333; margin-top:0">PENGINGAT PRIORITAS TUGAS MAHASISWA</h2>
<p><strong>Mata Kuliah:</strong> Dasar Pemrograman (SIM024101)<br>
<strong>Program Studi:</strong> Sistem Informasi</p>
<p style="margin-top:30px">Disusun oleh <strong>Kelompok 4</strong>:</p>
<p>Abdurrahman Mashum Syafii — 2610501134<br>
Ayu Safitri — 2610501106<br>
Aufa Radhitya Haafidz Z — 2610501117<br>
Elang Putra Leisya — 2610501126<br>
Muhammad Alif Nadhir F — 2610501123</p>
<p style="margin-top:30px"><strong>UNIVERSITAS PEMBANGUNAN NASIONAL "VETERAN" JAKARTA</strong></p>
<p><strong>2026</strong></p>
</div>

<div style="page-break-after: always;"></div>

# ABSTRAK

Mahasiswa sering menerima banyak tugas dari berbagai mata kuliah dengan
deadline yang saling berdekatan. Tanpa pencatatan yang teratur, tugas yang
paling mendesak berisiko terlewat. Laporan ini membahas perancangan dan
implementasi **Pengingat Prioritas Tugas Mahasiswa**, sebuah program berbasis
terminal yang ditulis dengan bahasa pemrograman C. Program ini menyimpan data
tugas dalam sebuah array of struct, menampilkan status urgensi secara otomatis,
mengurutkan tugas berdasarkan sisa hari menggunakan **Insertion Sort**,
melakukan pencarian berdasarkan ID dengan **Binary Search** dan berdasarkan
mata kuliah dengan **Linear Search**, serta menghitung ringkasan beban kerja
menggunakan **tiga fungsi rekursif**. Program juga dilengkapi validasi input
yang aman sehingga kesalahan pengetikan tidak menyebabkan program berhenti
atau berulang tanpa henti, serta fitur penyimpanan data ke berkas teks. Hasil
pengujian menunjukkan bahwa seluruh skenario uji yang mencakup kasus valid,
invalid, dan batas (boundary) berjalan sesuai harapan.

**Kata kunci:** *bahasa C, struct, insertion sort, binary search, linear search,
rekursi*.

<div style="page-break-after: always;"></div>

# DAFTAR ISI

- BAB I PENDAHULUAN
- BAB II LANDASAN TEORI
- BAB III ANALISIS DAN PERANCANGAN
- BAB IV IMPLEMENTASI
- BAB V PENGUJIAN
- BAB VI DOKUMENTASI DEBUGGING
- BAB VII KESIMPULAN DAN SARAN
- BUKTI KONTRIBUSI
- DAFTAR PUSTAKA
- LAMPIRAN

<div style="page-break-after: always;"></div>

# KATA PENGANTAR

Puji syukur kami panjatkan kepada Tuhan Yang Maha Esa karena atas rahmat dan
karunia-Nya laporan UAS mata kuliah Dasar Pemrograman ini dapat disusun dan
diselesaikan dengan baik. Laporan ini berisi hasil perancangan, implementasi,
dan pengujian program **Pengingat Prioritas Tugas Mahasiswa** yang ditulis
dengan bahasa C dan dijalankan pada terminal/console.

Laporan ini disusun sebagai salah satu syarat penilaian UAS pada mata kuliah
Dasar Pemrograman, Program Studi Sistem Informasi, Universitas Pembangunan
Nasional "Veteran" Jakarta. Di dalamnya diuraikan mulai dari latar belakang
masalah, landasan teori yang mendasari, analisis kebutuhan, perancangan
algoritma, implementasi program, hingga pengujian dan dokumentasi debugging.

Kami mengucapkan terima kasih kepada dosen pengampu mata kuliah Dasar
Pemrograman atas bimbingan yang diberikan, serta kepada seluruh anggota
kelompok yang telah bekerja sama menyelesaikan laporan dan program ini. Kami
menyadari laporan ini masih jauh dari sempurna. Oleh karena itu, kritik dan
saran yang membangun sangat kami harapkan demi perbaikan di masa mendatang.
Semoga laporan ini dapat bermanfaat bagi pembaca.

Jakarta, 2026

Kelompok 4

<div style="page-break-after: always;"></div>

# BAB I PENDAHULUAN

## 1.1 Latar Belakang

Setiap mahasiswa, terutama pada awal perkuliahan, dihadapkan pada banyak tugas
yang berasal dari berbagai mata kuliah dengan tenggat waktu (deadline) yang
berbeda-beda. Dalam satu minggu, seorang mahasiswa bisa saja menerima laporan
praktikum, makalah, kuis, presentasi, dan tugas latihan sekaligus. Setiap tugas
memiliki tingkat kepentingan dan sisa waktu yang berbeda. Kondisi tersebut
menuntut mahasiswa untuk dapat menentukan tugas mana yang harus dikerjakan
lebih dahulu dan seberapa besar beban kerja yang masih tersisa.

Pada kenyataannya, banyak mahasiswa masih mencatat tugas secara manual pada
buku catatan, pada aplikasi pesan, atau bahkan hanya mengandalkan ingatan.
Cara seperti ini memiliki beberapa kelemahan. Pertama, daftar tugas tidak
tersusun berdasarkan tingkat urgensi, sehingga tugas yang mendesak dapat
tercampur dengan tugas yang masih lama. Kedua, sulit untuk mencari kembali
tugas tertentu ketika jumlah tugas sudah banyak. Ketiga, mahasiswa tidak
memiliki gambaran yang jelas mengenai total beban kerja yang masih harus
diselesaikan.

Berdasarkan permasalahan tersebut, diperlukan sebuah alat bantu sederhana yang
dapat mencatat tugas, mengurutkannya berdasarkan urgensi, mencari tugas
tertentu dengan cepat, dan menampilkan ringkasan beban kerja. Sebagai bagian
dari pembelajaran mata kuliah Dasar Pemrograman, permasalahan tersebut
diwujudkan dalam bentuk program berbasis terminal yang ditulis dengan bahasa
C. Program ini sekaligus menjadi sarana untuk menerapkan konsep-konsep dasar
pemrograman, yaitu struct, array, fungsi, algoritma pengurutan (sorting),
algoritma pencarian (searching), rekursi, serta operasi berkas (file).

## 1.2 Rumusan Masalah

Berdasarkan latar belakang di atas, rumusan masalah dalam laporan ini adalah
sebagai berikut.

1. Bagaimana merancang struktur data yang tepat untuk menyimpan informasi tugas
   (nama, mata kuliah, sisa hari, estimasi jam, dan status selesai)?
2. Bagaimana mengurutkan daftar tugas berdasarkan tingkat urgensi sehingga
   tugas yang paling mendesak berada di urutan teratas?
3. Bagaimana mencari tugas tertentu dengan efisien, baik berdasarkan ID maupun
   berdasarkan mata kuliah?
4. Bagaimana memastikan program tetap berjalan dengan baik ketika pengguna
   memasukkan data yang tidak valid?

## 1.3 Tujuan

Tujuan dari pembuatan program dan penyusunan laporan ini adalah:

1. Membuat program terminal berbahasa C untuk mencatat dan mengelola tugas
   mahasiswa.
2. Menerapkan algoritma **Insertion Sort** untuk mengurutkan tugas berdasarkan
   sisa hari.
3. Menerapkan algoritma **Binary Search** untuk pencarian berdasarkan ID dan
   **Linear Search** untuk pencarian berdasarkan mata kuliah.
4. Menerapkan konsep **rekursi** dalam perhitungan ringkasan beban kerja.
5. Menerapkan **validasi input** dan operasi **berkas** agar program aman dan
   data dapat disimpan.

## 1.4 Manfaat

**Bagi mahasiswa (pengguna):**

- Membantu memprioritaskan tugas yang mendesak.
- Memberikan gambaran total beban kerja yang tersisa.

**Bagi penulis:**

- Melatih kemampuan merancang dan menulis program C.
- Menerapkan konsep struct, array, sorting, searching, rekursi, dan file.

**Bagi pembaca:**

- Menjadi contoh penerapan algoritma dasar dalam sebuah program nyata.

## 1.5 Batasan Masalah

Agar pembahasan lebih terarah, ditetapkan batasan berikut.

1. Program berjalan pada mode **terminal/console** (tanpa antarmuka grafis).
2. Data tugas ditampung dalam **array** dengan kapasitas maksimal **100** tugas.
3. Seluruh input berasal dari **keyboard**, dan data disimpan dalam berkas
   teks bernama `data_tugas.txt`.
4. Tampilan hanya menggunakan karakter teks sederhana (tanpa warna khusus).
5. Program tidak menangani multi-pengguna atau kata sandi.

## 1.6 Metode Pengembangan

Program dikembangkan melalui tahapan berikut:

1. **Analisis** kebutuhan berdasarkan masalah nyata.
2. **Perancangan** struktur data, menu, algoritma, dan tampilan.
3. **Implementasi** dalam bahasa C.
4. **Pengujian** menggunakan beberapa skenario (valid, invalid, boundary).
5. **Perbaikan (debugging)** terhadap kesalahan yang ditemukan saat pengujian.

<div style="page-break-after: always;"></div>

# BAB II LANDASAN TEORI

## 2.1 Bahasa Pemrograman C

Bahasa C adalah bahasa pemrograman prosedural yang dikembangkan oleh Dennis
Ritchie pada awal tahun 1970-an. Bahasa C banyak digunakan untuk mempelajari
dasar-dasar pemrograman karena sintaksnya sederhana dan dekat dengan cara kerja
komputer. Sebuah program C tersusun atas satu atau lebih fungsi, dan eksekusi
program dimulai dari fungsi `main`. Bahasa C menyediakan tipe data dasar
seperti `int`, `char`, `float`, serta tipe turunan seperti array dan struct.

## 2.2 Struktur Data: Struct dan Array

**Struct** adalah tipe data bentukan yang mampu menyimpan beberapa nilai
dengan tipe berbeda di dalam satu kesatuan. Contohnya, sebuah struct `Tugas`
dapat menyimpan `id` (bilangan bulat), `nama` (teks), dan `sisaHari`
(bilangan bulat) sekaligus.

**Array** adalah kumpulan elemen bertipe sama yang disimpan secara berurutan
dan diakses melalui indeks. Pada program ini, array `data[100]` bertipe
`struct Tugas` digunakan untuk menyimpan seluruh tugas.

Kombinasi **array of struct** memungkinkan penyimpanan banyak catatan tugas
yang masing-masing memiliki beberapa atribut.

## 2.3 Algoritma Pengurutan (Sorting)

### 2.3.1 Pengertian

Sorting adalah proses menyusun kembali sekumpulan data ke dalam urutan
tertentu, misalnya dari kecil ke besar (menaik/ascending) atau sebaliknya.
Pengurutan bertujuan mempermudah pencarian dan pembacaan data.

### 2.3.2 Insertion Sort

Insertion Sort bekerja dengan cara mengambil satu per satu elemen, lalu
menyisipkannya ke posisi yang tepat di antara elemen-elemen yang sudah
terurut. Secara garis besar, algoritma ini meniru cara orang mengurutkan kartu
di tangan.

**Contoh langkah** mengurutkan `[3, 1, 2]` menaik:

- Mulai dari elemen kedua (`1`): sisipkan sebelum `3` menjadi `[1, 3, 2]`.
- Ambil elemen ketiga (`2`): sisipkan di antara `1` dan `3` menjadi
  `[1, 2, 3]`.

Kompleksitas rata-rata dan terburuk Insertion Sort adalah **O(n²)**, namun
untuk data yang berukuran kecil atau hampir terurut algoritma ini cukup
efisien dan mudah dipahami.

### 2.3.3 Perbandingan dengan Algoritma Lain

| Algoritma | Kompleksitas rata-rata | Sifat |
|-----------|------------------------|-------|
| Bubble Sort | O(n²) | Sederhana, banyak pertukaran. |
| Selection Sort | O(n²) | Sederhana, mencari nilai minimum. |
| **Insertion Sort** | **O(n²)** | Sederhana, **efisien untuk data kecil/hampir terurut**. |
| Quick Sort | O(n log n) | Cepat, tetapi lebih kompleks. |

Insertion Sort dipilih karena jumlah data dibatasi 100 dan alur algoritmanya
paling mudah dijelaskan.

## 2.4 Algoritma Pencarian (Searching)

### 2.4.1 Linear Search

Linear Search memeriksa elemen **satu per satu** dari awal hingga akhir.
Kompleksitasnya **O(n)**. Kelebihannya, data tidak perlu terurut dan seluruh
data dapat diperiksa sehingga hasil yang cocok bisa lebih dari satu.

### 2.4.2 Binary Search

Binary Search bekerja pada data yang **sudah terurut**. Algoritma ini memeriksa
elemen tengah, lalu memilih separuh kiri atau separuh kanan untuk diperiksa
berikutnya. Kompleksitasnya **O(log n)**, jauh lebih cepat daripada Linear
Search untuk data besar. Syarat utama: data harus terurut berdasarkan kunci
yang dicari.

### 2.4.3 Penerapan pada Program

- Pencarian **berdasarkan ID** memakai Binary Search karena ID bersifat unik
  dan dapat diurutkan. Sebelum pencarian, data disalin lalu diurutkan
  berdasarkan ID agar syarat Binary Search terpenuhi.
- Pencarian **berdasarkan mata kuliah** memakai Linear Search karena kolom mata
  kuliah tidak terurut dan hasil yang dicari dapat berupa beberapa tugas
  sekaligus.

## 2.5 Rekursi

Rekursi adalah teknik ketika sebuah fungsi memanggil dirinya sendiri untuk
menyelesaikan masalah yang lebih kecil. Setiap fungsi rekursif harus memiliki:

- **Base case**, yaitu kondisi yang menghentikan rekursi (misalnya ketika
  jumlah data tersisa `n == 0`).
- **Recursive case**, yaitu pemanggilan fungsi terhadap masalah yang lebih
  kecil (misalnya `n - 1`).

Contoh sederhana: faktorial `n! = n × (n-1)!` dengan base case `0! = 1`.

## 2.6 Operasi Berkas (File)

Bahasa C dapat menyimpan dan membaca data dari berkas melalui pustaka
`stdio.h`. Fungsi yang dipakai antara lain:

- `fopen` untuk membuka berkas (mode `"r"` membaca, `"w"` menulis).
- `fprintf` untuk menulis data ke berkas.
- `fgets` untuk membaca satu baris dari berkas.
- `sscanf` untuk mengurai isi baris menjadi beberapa nilai.
- `fclose` untuk menutup berkas.

Format penyimpanan pada program ini adalah satu tugas per baris dengan pemisah
tanda titik koma (`;`).

<div style="page-break-after: always;"></div>

# BAB III ANALISIS DAN PERANCANGAN

## 3.1 Analisis Kebutuhan

### 3.1.1 Kebutuhan Fungsional

| Kode | Kebutuhan | Keterangan |
|------|-----------|------------|
| FR-01 | Menambah tugas | Menyimpan nama, mata kuliah, sisa hari, dan estimasi jam. |
| FR-02 | Menampilkan tugas | Menampilkan tabel beserta status urgensi. |
| FR-03 | Mengurutkan tugas | Mengurutkan berdasarkan sisa hari (Insertion Sort). |
| FR-04 | Mencari tugas (ID) | Pencarian berdasarkan ID (Binary Search). |
| FR-05 | Mencari tugas (matkul) | Pencarian berdasarkan mata kuliah (Linear Search). |
| FR-06 | Ringkasan beban kerja | Jumlah belum selesai, terlambat, dan total jam. |
| FR-07 | Menandai selesai | Mengubah status tugas menjadi selesai. |
| FR-08 | Maju 1 hari | Mengurangi sisa hari tugas yang belum selesai. |
| FR-09 | Simpan & muat data | Menyimpan ke dan memuat dari berkas teks. |

### 3.1.2 Kebutuhan Non-Fungsional

1. **Keamanan input:** memasukkan huruf pada kolom angka tidak boleh membuat
   program macet.
2. **Kecepatan:** pencarian ID dengan Binary Search harus efisien.
3. **Kemudahan:** menu dan pesan menggunakan bahasa Indonesia yang jelas.
4. **Kapasitas:** mampu menampung hingga 100 tugas.

## 3.2 Entitas dan Struktur Data

Entitas utama program adalah **Tugas**. Atribut dan tipe datanya ditunjukkan
pada kode dan tabel berikut.

```c
struct Tugas {
    int  id;            /* kunci unik, otomatis naik mulai dari 1 */
    char nama[50];      /* nama tugas, boleh mengandung spasi */
    char matkul[30];    /* nama mata kuliah, boleh mengandung spasi */
    int  sisaHari;      /* sisa hari sampai deadline (negatif = terlambat) */
    int  estJam;        /* estimasi jam pengerjaan, harus > 0 */
    int  selesai;       /* 0 = belum selesai, 1 = selesai */
};
```

| Atribut | Tipe | Keterangan |
|---------|------|------------|
| `id` | `int` | Kunci unik, otomatis naik mulai dari 1. |
| `nama` | `char[50]` | Nama tugas, boleh mengandung spasi. |
| `matkul` | `char[30]` | Nama mata kuliah, boleh mengandung spasi. |
| `sisaHari` | `int` | Sisa hari sampai deadline; negatif berarti terlambat. |
| `estJam` | `int` | Estimasi jam pengerjaan, harus lebih dari 0. |
| `selesai` | `int` | 0 = belum selesai, 1 = selesai. |

**Aturan status urgensi** ditentukan dari `sisaHari`:

| Status | Kondisi |
|--------|---------|
| `TERLAMBAT` | `sisaHari < 0` |
| `MENDESAK` | `sisaHari` 0 sampai 1 |
| `SEGERA` | `sisaHari` 2 sampai 3 |
| `AMAN` | `sisaHari > 3` |
| `SELESAI` | `selesai == 1` |

## 3.3 Rancangan Menu

Program menampilkan menu berulang sampai pengguna memilih keluar.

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

Keterangan tiap pilihan:

| Pilihan | Fungsi |
|---------|--------|
| 1 | Menambah tugas baru (id dibuat otomatis). |
| 2 | Menampilkan semua tugas dalam tabel + status. |
| 3 | Mengurutkan data berdasarkan sisa hari. |
| 4 | Mencari tugas berdasarkan ID. |
| 5 | Mencari tugas berdasarkan mata kuliah. |
| 6 | Menampilkan ringkasan beban kerja. |
| 7 | Menandai tugas sebagai selesai. |
| 8 | Mengurangi sisa hari semua tugas belum selesai. |
| 0 | Menyimpan data lalu keluar. |

## 3.4 Rancangan Algoritma (Pseudocode)

**Insertion Sort (berdasarkan sisa hari):**

```
untuk i dari 1 sampai jumlah-1:
    kunci = data[i]
    j = i - 1
    selama j >= 0 dan data[j].sisaHari > kunci.sisaHari:
        data[j+1] = data[j]
        j = j - 1
    data[j+1] = kunci
```

**Binary Search (berdasarkan ID):**

```
kiri = 0, kanan = n - 1
selama kiri <= kanan:
    tengah = (kiri + kanan) / 2
    jika data[tengah].id == idCari: kembalikan tengah
    selain jika data[tengah].id < idCari: kiri = tengah + 1
    selain: kanan = tengah - 1
kembalikan -1 (tidak ditemukan)
```

**Rekursif (hitung belum selesai):**

```
fungsi hitungBelumSelesai(d, n):
    jika n == 0: kembalikan 0            (base case)
    jika d[n-1] belum selesai:
        kembalikan 1 + hitungBelumSelesai(d, n-1)
    selain: kembalikan hitungBelumSelesai(d, n-1)
```

## 3.5 Flowchart

Alur program utama digambarkan pada flowchart berikut. Proses mencakup masukan (input), pengurutan (sorting), pencarian (searching), dan perhitungan rekursif yang dijalankan melalui menu.

<div style="text-align:center">
<img src="aset/flowchart.png" style="width:80%">

*Gambar 3.1. Flowchart alur program utama.*
</div>

## 3.6 Rancangan Tampilan

**Rancangan tampilan tabel tugas:**

```
+------+------------------+------------------+-----------+---------+---------+-----------+
| ID   | Nama             | Mata Kuliah      | Sisa Hari | Est.Jam | Selesai | Status    |
+------+------------------+------------------+-----------+---------+---------+-----------+
| 1    | Laporan ...      | Dasar Pemrograman| 3         | 2       | Tidak   | SEGERA    |
+------+------------------+------------------+-----------+---------+---------+-----------+
```

**Rancangan tampilan ringkasan beban kerja:**

```
===== RINGKASAN BEBAN KERJA =====
Jumlah tugas belum selesai : 6
Jumlah tugas terlambat     : 1
Total jam kerja tersisa    : 15 jam
PERINGATAN: Beban kerja tinggi!   (muncul bila total > 20)
```

<div style="page-break-after: always;"></div>

# BAB IV IMPLEMENTASI

## 4.1 Gambaran Umum Program

Program terdiri atas satu berkas sumber, `versi2_final.c`, dan dikompilasi
menggunakan perintah `gcc versi2_final.c -o tugas`. Program menyimpan data
dalam array of struct `data[100]` dengan variabel `jumlah` sebagai pencatat
banyak data yang terisi. Saat dijalankan, program terlebih dahulu memuat data
dari berkas, menampilkan menu, lalu mengeksekusi pilihan pengguna sampai
pengguna memilih keluar.

## 4.2 Struktur Program

| Fungsi | Tugas |
|--------|-------|
| `hapusNewline` | Menghapus karakter newline hasil `fgets`. |
| `bacaAngka` | Membaca angka dengan aman (fgets + sscanf). |
| `bacaBaris` | Membaca satu baris teks (nama/matkul). |
| `statusUrgensi` | Menentukan status urgensi sebuah tugas. |
| `garisTabel`, `tampilkanHeader`, `tampilkanSatuTugas`, `tampilkanSemua` | Menampilkan tabel. |
| `insertionSortSisaHari` | Mengurutkan data berdasarkan sisa hari. |
| `insertionSortId` | Mengurutkan salinan berdasarkan ID. |
| `binarySearchId` | Mencari ID dengan Binary Search. |
| `matkulSama` | Membandingkan mata kuliah tanpa peduli huruf besar/kecil. |
| `linearSearchMatkul` | Mencari mata kuliah dengan Linear Search. |
| `hitungBelumSelesai`, `totalJamBelumSelesai`, `hitungTerlambat` | Fungsi rekursif. |
| `tambahTugas` | Menambah tugas baru. |
| `menuUrutkan`, `menuCariId`, `menuCariMatkul` | Fitur menu sorting/pencarian. |
| `ringkasanBeban` | Menampilkan ringkasan beban kerja. |
| `tandaiSelesai`, `majuSatuHari` | Mengubah status dan memajukan hari. |
| `simpanData`, `muatData` | Menyimpan dan memuat berkas. |
| `tampilkanMenu`, `main` | Menu utama dan program utama. |

## 4.3 Input dan Validasi

Fungsi `bacaAngka` membaca satu baris penuh dengan `fgets`, lalu mengubahnya
menjadi bilangan dengan `sscanf`. Pola format `"%d %c"` menghasilkan nilai `1`
apabila baris hanya berisi sebuah bilangan (tanpa karakter tambahan), sehingga
input seperti `abc` atau `3abc` dianggap tidak valid.

```c
int bacaAngka(int *hasil) {
    char baris[100];
    char sisa;

    if (fgets(baris, sizeof(baris), stdin) == NULL) {
        printf("\nInput berakhir. Program dihentikan.\n");
        exit(0);
    }
    if (sscanf(baris, "%d %c", hasil, &sisa) == 1) {
        return 1;
    }
    return 0;
}
```

Pemakaiannya untuk meminta ulang sampai input benar:

```c
printf("Sisa hari sampai deadline (boleh negatif): ");
while (!bacaAngka(&baru.sisaHari)) {
    printf("Input tidak valid. Masukkan angka: ");
}
```

Untuk nama dan mata kuliah, dipakai `bacaBaris` yang membaca satu baris
sehingga spasi ikut terbaca, kemudian newline dihapus oleh `hapusNewline`.

## 4.4 Status Urgensi

Status urgensi ditentukan fungsi `statusUrgensi` berdasarkan aturan pada Bab
III.

```c
char *statusUrgensi(struct Tugas t) {
    if (t.selesai == 1) {
        return "SELESAI";
    }
    if (t.sisaHari < 0) {
        return "TERLAMBAT";
    }
    if (t.sisaHari <= 1) {
        return "MENDESAK";
    }
    if (t.sisaHari <= 3) {
        return "SEGERA";
    }
    return "AMAN";
}
```

## 4.5 Insertion Sort

```c
void insertionSortSisaHari(void) {
    int i, j;
    struct Tugas kunci;

    for (i = 1; i < jumlah; i++) {
        kunci = data[i];
        j = i - 1;
        while (j >= 0 && data[j].sisaHari > kunci.sisaHari) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = kunci;
    }
}
```

Elemen yang sedang diproses disimpan pada variabel `kunci`. Elemen-elemen di
sebelah kirinya yang nilainya lebih besar digeser satu langkah ke kanan,
kemudian `kunci` diletakkan pada posisi yang tepat. Hasilnya data terurut
menaik sehingga tugas paling mendesak berada di atas.

## 4.6 Pencarian Berdasarkan ID (Binary Search)

Binary Search hanya sah bila data terurut berdasarkan ID. Karena menu sorting
mengubah urutan berdasarkan sisa hari, data disalin terlebih dahulu lalu
diurutkan berdasarkan ID, agar urutan tampilan tidak berubah.

```c
int binarySearchId(struct Tugas salinan[], int n, int idCari) {
    int kiri = 0;
    int kanan = n - 1;
    int tengah;

    while (kiri <= kanan) {
        tengah = (kiri + kanan) / 2;
        if (salinan[tengah].id == idCari) {
            return tengah;
        } else if (salinan[tengah].id < idCari) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }
    return -1;
}
```

Pemakaian di `menuCariId`:

```c
struct Tugas salinan[MAX];
for (i = 0; i < jumlah; i++) {
    salinan[i] = data[i];
}
insertionSortId(salinan, jumlah);
posisi = binarySearchId(salinan, jumlah, idCari);
```

## 4.7 Pencarian Berdasarkan Mata Kuliah (Linear Search)

Agar pencarian tidak peka huruf besar/kecil, dipakai fungsi `matkulSama` yang
membandingkan setiap karakter dengan `tolower`.

```c
int matkulSama(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}
```

Fungsi `linearSearchMatkul` memeriksa semua elemen dan menampilkan setiap
tugas yang cocok.

```c
int linearSearchMatkul(struct Tugas d[], int n, char kunci[]) {
    int i;
    int ketemu = 0;

    for (i = 0; i < n; i++) {
        if (matkulSama(d[i].matkul, kunci)) {
            if (ketemu == 0) {
                printf("Hasil pencarian:\n");
                tampilkanHeader();
            }
            tampilkanSatuTugas(d[i]);
            ketemu++;
        }
    }
    if (ketemu > 0) {
        garisTabel();
    }
    return ketemu;
}
```

## 4.8 Fungsi Rekursif

Tiga fungsi rekursif dipakai untuk menghitung ringkasan beban kerja. Semuanya
memakai pola base case `n == 0`.

```c
int hitungBelumSelesai(struct Tugas d[], int n) {
    if (n == 0) {
        return 0;
    }
    if (d[n - 1].selesai == 0) {
        return 1 + hitungBelumSelesai(d, n - 1);
    } else {
        return hitungBelumSelesai(d, n - 1);
    }
}

int totalJamBelumSelesai(struct Tugas d[], int n) {
    if (n == 0) {
        return 0;
    }
    if (d[n - 1].selesai == 0) {
        return d[n - 1].estJam + totalJamBelumSelesai(d, n - 1);
    } else {
        return totalJamBelumSelesai(d, n - 1);
    }
}

int hitungTerlambat(struct Tugas d[], int n) {
    if (n == 0) {
        return 0;
    }
    if (d[n - 1].selesai == 0 && d[n - 1].sisaHari < 0) {
        return 1 + hitungTerlambat(d, n - 1);
    } else {
        return hitungTerlambat(d, n - 1);
    }
}
```

**Penjelasan base case dan recursive case:** base case terjadi saat `n == 0`
(tidak ada elemen tersisa) dan mengembalikan `0`. Recursive case memeriksa
elemen terakhir `d[n-1]`, menambahkan kontribusinya bila memenuhi syarat, lalu
memanggil fungsi yang sama dengan `n - 1` sampai `n` bernilai 0.

## 4.9 Ringkasan Beban Kerja

```c
void ringkasanBeban(void) {
    int belum = hitungBelumSelesai(data, jumlah);
    int terlambat = hitungTerlambat(data, jumlah);
    int totalJam = totalJamBelumSelesai(data, jumlah);

    printf("===== RINGKASAN BEBAN KERJA =====\n");
    printf("Jumlah tugas belum selesai : %d\n", belum);
    printf("Jumlah tugas terlambat     : %d\n", terlambat);
    printf("Total jam kerja tersisa    : %d jam\n", totalJam);
    if (totalJam > 20) {
        printf("PERINGATAN: Beban kerja tinggi!\n");
    }
}
```

## 4.10 Simpan dan Muat Berkas

```c
void simpanData(void) {
    FILE *fp;
    int i;

    fp = fopen(FILE_DATA, "w");
    if (fp == NULL) {
        printf("Gagal menyimpan data ke file.\n");
        return;
    }
    for (i = 0; i < jumlah; i++) {
        fprintf(fp, "%d;%s;%s;%d;%d;%d\n",
                data[i].id, data[i].nama, data[i].matkul,
                data[i].sisaHari, data[i].estJam, data[i].selesai);
    }
    fclose(fp);
}
```

Contoh isi berkas `data_tugas.txt`:

```
1;Laporan Praktikum Algoritma;Dasar Pemrograman;3;2;0
2;Makalah Sistem Informasi;Pengantar Sistem Informasi;5;4;0
```

## 4.11 Menu Utama

Fungsi `main` memuat data, menampilkan menu, membaca pilihan secara aman, lalu
menjalankan fungsi sesuai pilihan memakai `switch`.

```c
int main(void) {
    int pilihan;

    muatData();

    do {
        tampilkanMenu();
        printf("Pilihan: ");
        while (!bacaAngka(&pilihan)) {
            printf("Pilihan tidak valid. Masukkan angka: ");
        }

        switch (pilihan) {
            case 1: tambahTugas(); break;
            case 2: tampilkanSemua(); break;
            case 3: menuUrutkan(); break;
            case 4: menuCariId(); break;
            case 5: menuCariMatkul(); break;
            case 6: ringkasanBeban(); break;
            case 7: tandaiSelesai(); break;
            case 8: majuSatuHari(); break;
            case 0: simpanData();
                    printf("Data disimpan. Terima kasih!\n"); break;
            default: printf("Pilihan tidak tersedia.\n");
        }
        printf("\n");
    } while (pilihan != 0);

    return 0;
}
```

<div style="page-break-after: always;"></div>

# BAB V PENGUJIAN

## 5.1 Tujuan dan Metode Pengujian

Pengujian bertujuan memastikan program berjalan sesuai rancangan pada kondisi
normal maupun kondisi tidak normal. Metode yang dipakai adalah **pengujian
kotak hitam (black box)**, yaitu menguji program melalui input dan mengamati
outputnya tanpa memperhatikan isi kode. Jenis kasus uji meliputi:

- **Valid**, yaitu input normal yang seharusnya diterima.
- **Invalid**, yaitu input salah yang seharusnya ditolak.
- **Boundary**, yaitu kondisi batas (data kosong, nilai negatif, ID ekstrem).

## 5.2 Lingkungan Pengujian

| Komponen | Keterangan |
|----------|------------|
| Bahasa | C |
| Compiler | GCC (MinGW-w64) |
| Sistem operasi | Windows (CMD) |
| Perintah kompilasi | `gcc versi2_final.c -o tugas` |
| Program diuji | `versi2_final.c` |

## 5.3 Rancangan Kasus Uji

| No | Skenario | Jenis | Input | Expected Output |
|----|----------|-------|-------|-----------------|
| 1 | Tambah tugas normal | Valid | sisaHari=3, estJam=2 | Tersimpan, status SEGERA |
| 2 | estJam negatif | Invalid | estJam=-1 | Ditolak, minta input ulang |
| 3 | Input huruf di kolom angka | Invalid | sisaHari="abc" | Ditolak, tidak macet |
| 4 | Sorting saat data kosong | Boundary | jumlah=0 | Pesan data kosong |
| 5 | Cari ID yang tidak ada | Boundary | id=999 | Pesan tidak ditemukan |
| 6 | Cari ID pertama & terakhir | Boundary | id=1, id terakhir | Ditemukan |
| 7 | sisaHari negatif | Boundary | sisaHari=-2 | Status TERLAMBAT |

## 5.4 Hasil Pengujian per Skenario

### 5.4.1 Skenario 1 — Tambah Tugas Normal

**Langkah:** pilih menu `1`, isi nama, mata kuliah, sisa hari `3`, dan estJam
`2`; lalu pilih menu `2` untuk melihat hasil.

**Hasil yang diharapkan:** tugas tersimpan dan berstatus **SEGERA**.

**Hasil aktual:** tugas tersimpan dengan baris tabel
`| 1 | Belajar UAS | Dasar Pemrograman | 3 | 2 | Tidak | SEGERA |`.

**Kesimpulan:** sesuai.

```
[SISIPKAN SCREENSHOT 1 DI SINI]
```

### 5.4.2 Skenario 2 — estJam Negatif

**Langkah:** pilih menu `1`, lalu isi estJam `-1`.

**Hasil yang diharapkan:** nilai ditolak dan program meminta input ulang.

**Hasil aktual:** muncul pesan
`Input tidak valid. Masukkan angka lebih dari 0:` dan program menerima input
berikutnya.

**Kesimpulan:** sesuai.

```
[SISIPKAN SCREENSHOT 2 DI SINI]
```

### 5.4.3 Skenario 3 — Input Huruf pada Kolom Angka

**Langkah:** pilih menu `1`, lalu isi sisa hari dengan `abc`.

**Hasil yang diharapkan:** input ditolak dan program **tidak macet**.

**Hasil aktual:** muncul pesan
`Input tidak valid. Masukkan angka:` dan program melanjutkan setelah input
benar. Program tidak berulang tanpa henti.

**Kesimpulan:** sesuai.

```
[SISIPKAN SCREENSHOT 3 DI SINI]
```

### 5.4.4 Skenario 4 — Sorting saat Data Kosong

**Langkah:** pastikan data kosong, lalu pilih menu `3`.

**Hasil yang diharapkan:** muncul pesan bahwa data kosong.

**Hasil aktual:** `Data kosong, tidak ada yang diurutkan.`

**Kesimpulan:** sesuai.

```
[SISIPKAN SCREENSHOT 4 DI SINI]
```

### 5.4.5 Skenario 5 — Mencari ID yang Tidak Ada

**Langkah:** pilih menu `4`, lalu masukkan ID `999`.

**Hasil yang diharapkan:** muncul pesan tugas tidak ditemukan.

**Hasil aktual:** `Tugas dengan ID tersebut tidak ditemukan.`

**Kesimpulan:** sesuai.

```
[SISIPKAN SCREENSHOT 5 DI SINI]
```

### 5.4.6 Skenario 6 — Mencari ID Pertama dan Terakhir

**Langkah:** pilih menu `4`, cari ID `1`, lalu cari ID terakhir (misalnya `7`).

**Hasil yang diharapkan:** kedua tugas ditemukan.

**Hasil aktual:** keduanya menampilkan `Tugas ditemukan:` beserta detailnya.
Pencarian tetap benar walaupun data sudah pernah diurutkan berdasarkan sisa
hari, karena pencarian dilakukan pada salinan yang diurutkan ID lebih dulu.

**Kesimpulan:** sesuai.

```
[SISIPKAN SCREENSHOT 6 DI SINI]
```

### 5.4.7 Skenario 7 — Sisa Hari Negatif

**Langkah:** pilih menu `1`, isi sisa hari `-2`, lalu tampilkan data.

**Hasil yang diharapkan:** tugas berstatus **TERLAMBAT**.

**Hasil aktual:** baris tabel menampilkan status `TERLAMBAT`.

**Kesimpulan:** sesuai.

```
[SISIPKAN SCREENSHOT 7 DI SINI]
```

## 5.5 Rekapitulasi Hasil Pengujian

| No | Skenario | Jenis | Expected | Actual | Kesesuaian |
|----|----------|-------|----------|--------|------------|
| 1 | Tambah normal | Valid | SEGERA | SEGERA | Sesuai |
| 2 | estJam negatif | Invalid | Ditolak | Ditolak | Sesuai |
| 3 | Input huruf | Invalid | Ditolak, tidak macet | Ditolak, tidak macet | Sesuai |
| 4 | Sorting data kosong | Boundary | Pesan kosong | Pesan kosong | Sesuai |
| 5 | ID tidak ada | Boundary | Tidak ditemukan | Tidak ditemukan | Sesuai |
| 6 | ID pertama & terakhir | Boundary | Ditemukan | Ditemukan | Sesuai |
| 7 | sisaHari negatif | Boundary | TERLAMBAT | TERLAMBAT | Sesuai |

## 5.6 Analisis Hasil Pengujian

Dari tujuh skenario, seluruhnya menghasilkan output sesuai harapan. Program
terbukti mampu menangani input valid, menolak input tidak valid tanpa macet,
serta menangani kondisi batas dengan tepat. Dengan demikian, program
`versi2_final.c` dinyatakan **lulus** pada seluruh pengujian yang dilakukan.

<div style="page-break-after: always;"></div>

# BAB VI DOKUMENTASI DEBUGGING

Pada tahap awal, program ditulis dalam versi sederhana (`versi1_awal.c`) yang
masih memiliki beberapa kesalahan. Kesalahan tersebut ditemukan saat pengujian
dan diperbaiki pada versi final (`versi2_final.c`). Berikut dokumentasinya.

## 6.1 Temuan 1 — Program Macet saat Kolom Angka Diisi Huruf

**Jenis kesalahan:** logic error berkaitan dengan penanganan input.

**Deskripsi:** ketika `sisaHari` diisi huruf (misalnya `abc`), program
mengulang menu terus-menerus dan tidak dapat keluar.

**Akar penyebab:** fungsi `main` dan `tambahTugas` memakai `scanf("%d", ...)`
secara langsung. Ketika gagal membaca angka, karakter huruf tetap tertinggal di
buffer sehingga dibaca berulang tanpa henti.

**Kode SEBELUM diperbaiki:**

```c
printf("Sisa hari sampai deadline (boleh negatif): ");
scanf("%d", &baru.sisaHari);
```

**Kode SESUDAH diperbaiki:**

```c
printf("Sisa hari sampai deadline (boleh negatif): ");
while (!bacaAngka(&baru.sisaHari)) {
    printf("Input tidak valid. Masukkan angka: ");
}
```

**Dampak perbaikan:** input salah ditolak dan diminta ulang; program tidak
macet.

## 6.2 Temuan 2 — Nilai estJam Negatif Diterima

**Jenis kesalahan:** validasi input.

**Deskripsi:** nilai `estJam = -1` tetap tersimpan, padahal aturan menyatakan
estimasi jam harus lebih dari 0.

**Akar penyebab:** `tambahTugas` langsung menyimpan `estJam` tanpa memeriksa
nilainya.

**Kode SEBELUM diperbaiki:**

```c
printf("Estimasi jam pengerjaan: ");
scanf("%d", &baru.estJam);
```

**Kode SESUDAH diperbaiki:**

```c
printf("Estimasi jam pengerjaan (harus > 0): ");
while (1) {
    if (bacaAngka(&baru.estJam) && baru.estJam > 0) {
        break;
    }
    printf("Input tidak valid. Masukkan angka lebih dari 0: ");
}
```

**Dampak perbaikan:** `estJam` yang tersimpan selalu berupa angka lebih dari 0.

## 6.3 Temuan 3 — Pencarian ID Gagal Setelah Data Diurutkan

**Jenis kesalahan:** kesalahan berkaitan dengan urutan array.

**Deskripsi:** setelah menu sorting (berdasarkan sisa hari), pencarian ID
dengan Binary Search bisa gagal menemukan tugas yang sebenarnya ada.

**Akar penyebab:** `binarySearchId` versi 1 bekerja langsung pada array `data`
yang urutannya sudah berubah, sedangkan Binary Search mensyaratkan data terurut
berdasarkan ID.

**Kode SEBELUM diperbaiki:**

```c
posisi = binarySearchId(idCari);   /* langsung pada data */
```

**Kode SESUDAH diperbaiki:**

```c
struct Tugas salinan[MAX];
for (i = 0; i < jumlah; i++) {
    salinan[i] = data[i];
}
insertionSortId(salinan, jumlah);
posisi = binarySearchId(salinan, jumlah, idCari);
```

**Dampak perbaikan:** pencarian ID selalu benar dan urutan data yang tampil
tidak berubah.

## 6.4 Ringkasan Perbaikan

| Temuan | Jenis | Perbaikan | Dampak |
|--------|-------|-----------|--------|
| 1 | Logic error | `scanf` -> `bacaAngka` | Tidak macet saat input salah |
| 2 | Validasi | Tambah syarat `estJam > 0` | Data estimasi selalu valid |
| 3 | Urutan array | Salin lalu urutkan ID | Pencarian ID selalu benar |

<div style="page-break-after: always;"></div>

# BAB VII KESIMPULAN DAN SARAN

## 7.1 Kesimpulan

Berdasarkan hasil perancangan, implementasi, dan pengujian, dapat disimpulkan:

1. Program **Pengingat Prioritas Tugas Mahasiswa** berhasil dibuat dengan
   bahasa C dan dapat dijalankan pada terminal.
2. Program menerapkan **struct** dan **array** untuk menyimpan data tugas,
   **Insertion Sort** untuk mengurutkan berdasarkan sisa hari, **Binary
   Search** untuk pencarian ID, dan **Linear Search** untuk pencarian mata
   kuliah.
3. Tiga **fungsi rekursif** berhasil diterapkan untuk menghitung ringkasan
   beban kerja dengan pola base case `n == 0`.
4. **Validasi input** membuat program tidak macet ketika pengguna salah
   memasukkan data.
5. Seluruh **tujuh skenario pengujian** menghasilkan output sesuai harapan.
6. Fitur **simpan/muat berkas** membuat data tetap tersimpan saat program
   ditutup.

## 7.2 Saran

1. Menambahkan fitur prioritas berbobot, misalnya berdasarkan jumlah tugas pada
   setiap mata kuliah.
2. Menambahkan pencarian berdasarkan kata kunci nama tugas.
3. Menambahkan ekspor laporan (misalnya ke berkas teks atau PDF).
4. Mengembangkan tampilan agar lebih rapi atau menambahkan warna.

<div style="page-break-after: always;"></div>

# BUKTI KONTRIBUSI

| No | Nama | NIM | Bagian yang Dikerjakan |
|----|------|-----|------------------------|
| 1 | Abdurrahman Mashum Syafii | 2610501134 | BAB I & BAB III (pendahuluan, analisis, perancangan, flowchart) |
| 2 | Ayu Safitri | 2610501106 | BAB II & BAB IV (landasan teori, kode sorting & searching) |
| 3 | Aufa Radhitya Haafidz Z | 2610501117 | BAB IV (fungsi rekursif, validasi input, penyimpanan) |
| 4 | Elang Putra Leisya | 2610501126 | BAB V (pengujian, test log, screenshot, analisis) |
| 5 | Muhammad Alif Nadhir F | 2610501123 | BAB VI & BAB VII (debugging, kesimpulan, daftar pustaka) |

> Catatan: pembagian di atas adalah contoh. Silakan sesuaikan dengan pembagian
> kerja kelompok yang sebenarnya.

# DAFTAR PUSTAKA

1. Modul Praktikum Dasar Pemrograman, Program Studi Sistem Informasi,
   Universitas Pembangunan Nasional "Veteran" Jakarta, 2025.
2. B. W. Kernighan dan D. M. Ritchie, *The C Programming Language*, 2nd ed.,
   Prentice Hall, 1988.
3. R. Sedgewick, *Algorithms in C, Parts 1-4*, Addison-Wesley, 1998.
4. T. H. Cormen, C. E. Leiserson, R. L. Rivest, dan C. Stein,
   *Introduction to Algorithms*, 3rd ed., MIT Press, 2009.
5. ASCII Art Archive, "ASCII Art Gallery," https://www.asciiart.eu, diakses
   2026.

<div style="page-break-after: always;"></div>

# LAMPIRAN

## Lampiran A. Kode Program Lengkap (`versi2_final.c`)

```c
/*
 * Program : Pengingat Prioritas Tugas Mahasiswa
 * Versi   : 2 (final)
 * Mata kuliah : Dasar Pemrograman
 *
 * Versi ini sudah memakai input yang aman (fgets + sscanf),
 * validasi angka, pencarian id yang benar, pencarian mata kuliah
 * yang tidak peka huruf besar/kecil, tiga fungsi rekursif,
 * serta simpan/muat data ke file data_tugas.txt.
 *
 * Kompilasi: gcc versi2_final.c -o tugas
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 100
#define FILE_DATA "data_tugas.txt"

/* Struktur data satu tugas */
struct Tugas {
    int  id;            /* kunci unik, otomatis naik mulai dari 1 */
    char nama[50];      /* nama tugas, boleh mengandung spasi */
    char matkul[30];    /* nama mata kuliah, boleh mengandung spasi */
    int  sisaHari;      /* sisa hari sampai deadline (negatif = terlambat) */
    int  estJam;        /* estimasi jam pengerjaan, harus > 0 */
    int  selesai;       /* 0 = belum selesai, 1 = selesai */
};

/* Variabel global */
struct Tugas data[MAX];
int jumlah = 0;        /* banyak tugas yang tersimpan */
int idTerakhir = 0;    /* id terbesar yang pernah dipakai */

/* ------------------------- Fungsi bantuan input ------------------------- */

/* Menghapus karakter newline di akhir teks (hasil fgets). */
void hapusNewline(char teks[]) {
    int i = 0;
    while (teks[i] != '\0') {
        if (teks[i] == '\n') {
            teks[i] = '\0';
            return;
        }
        i++;
    }
}

/*
 * Membaca satu angka dari input dengan aman.
 * Memakai fgets lalu sscanf supaya input huruf tidak membuat program macet.
 * Mengisi nilai lewat *hasil dan mengembalikan:
 *   1 = input berupa angka yang valid
 *   0 = input bukan angka (pemanggil harus minta ulang)
 */
int bacaAngka(int *hasil) {
    char baris[100];
    char sisa;

    if (fgets(baris, sizeof(baris), stdin) == NULL) {
        /* Input sudah habis (EOF), hentikan program agar tidak looping. */
        printf("\nInput berakhir. Program dihentikan.\n");
        exit(0);
    }

    /* "%d %c" => 1 artinya hanya angka, tanpa karakter tambahan. */
    if (sscanf(baris, "%d %c", hasil, &sisa) == 1) {
        return 1;
    }
    return 0;
}

/* Membaca satu baris teks (untuk nama / mata kuliah). */
void bacaBaris(char tujuan[], int ukuran) {
    if (fgets(tujuan, ukuran, stdin) != NULL) {
        hapusNewline(tujuan);
    } else {
        tujuan[0] = '\0';
    }
}

/* ------------------------- Status dan tampilan ------------------------- */

/* Menentukan status urgensi sebuah tugas. */
char *statusUrgensi(struct Tugas t) {
    if (t.selesai == 1) {
        return "SELESAI";
    }
    if (t.sisaHari < 0) {
        return "TERLAMBAT";
    }
    if (t.sisaHari <= 1) {
        return "MENDESAK";
    }
    if (t.sisaHari <= 3) {
        return "SEGERA";
    }
    return "AMAN";
}

/* Mencetak garis batas tabel (atas, pemisah, dan bawah). */
void garisTabel(void) {
    printf("+------+--------------------------------+----------------------------+-----------+----------+---------+-----------+\n");
}

/* Mencetak judul kolom tabel beserta garis atas dan garis pemisahnya. */
void tampilkanHeader(void) {
    garisTabel();
    printf("| %-4s | %-30s | %-26s | %-9s | %-8s | %-7s | %-9s |\n",
           "ID", "Nama", "Mata Kuliah", "Sisa Hari", "Est.Jam",
           "Selesai", "Status");
    garisTabel();
}

/* Mencetak satu baris tugas ke dalam tabel. */
void tampilkanSatuTugas(struct Tugas t) {
    printf("| %-4d | %-30s | %-26s | %-9d | %-8d | %-7s | %-9s |\n",
           t.id, t.nama, t.matkul, t.sisaHari, t.estJam,
           (t.selesai == 1 ? "Ya" : "Tidak"), statusUrgensi(t));
}

/* Menampilkan semua tugas dalam bentuk tabel. */
void tampilkanSemua(void) {
    int i;
    if (jumlah == 0) {
        printf("Data masih kosong.\n");
        return;
    }
    tampilkanHeader();
    for (i = 0; i < jumlah; i++) {
        tampilkanSatuTugas(data[i]);
    }
    garisTabel();
    printf("Total: %d tugas.\n", jumlah);
}

/* ------------------------------ Sorting ------------------------------ */

/* Insertion Sort: mengurutkan array data berdasarkan sisaHari naik. */
void insertionSortSisaHari(void) {
    int i, j;
    struct Tugas kunci;

    for (i = 1; i < jumlah; i++) {
        kunci = data[i];
        j = i - 1;
        while (j >= 0 && data[j].sisaHari > kunci.sisaHari) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = kunci;
    }
}

/* Insertion Sort kecil: mengurutkan salinan berdasarkan id naik. */
void insertionSortId(struct Tugas salinan[], int n) {
    int i, j;
    struct Tugas kunci;

    for (i = 1; i < n; i++) {
        kunci = salinan[i];
        j = i - 1;
        while (j >= 0 && salinan[j].id > kunci.id) {
            salinan[j + 1] = salinan[j];
            j--;
        }
        salinan[j + 1] = kunci;
    }
}

/* ------------------------------ Searching ------------------------------ */

/*
 * Binary Search berdasarkan id pada array yang SUDAH terurut id.
 * Mengembalikan posisi (indeks) jika ditemukan, atau -1 jika tidak ada.
 */
int binarySearchId(struct Tugas salinan[], int n, int idCari) {
    int kiri = 0;
    int kanan = n - 1;
    int tengah;

    while (kiri <= kanan) {
        tengah = (kiri + kanan) / 2;
        if (salinan[tengah].id == idCari) {
            return tengah;
        } else if (salinan[tengah].id < idCari) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }
    return -1;
}

/* Membandingkan dua nama mata kuliah tanpa peduli huruf besar/kecil. */
int matkulSama(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    /* Sama jika keduanya berakhir pada saat yang sama. */
    return (a[i] == '\0' && b[i] == '\0');
}

/*
 * Linear Search mata kuliah: mencari semua tugas yang matkul-nya sama.
 * Mengembalikan banyaknya tugas yang cocok.
 */
int linearSearchMatkul(struct Tugas d[], int n, char kunci[]) {
    int i;
    int ketemu = 0;

    for (i = 0; i < n; i++) {
        if (matkulSama(d[i].matkul, kunci)) {
            if (ketemu == 0) {
                printf("Hasil pencarian:\n");
                tampilkanHeader();
            }
            tampilkanSatuTugas(d[i]);
            ketemu++;
        }
    }
    if (ketemu > 0) {
        garisTabel();
    }
    return ketemu;
}

/* ------------------------- Fungsi rekursif ------------------------- */

/*
 * Menghitung jumlah tugas yang belum selesai (selesai == 0).
 * Base case     : n == 0 -> tidak ada elemen tersisa, hasil 0.
 * Recursive case: periksa elemen ke-(n-1), lalu panggil ulang n-1.
 */
int hitungBelumSelesai(struct Tugas d[], int n) {
    if (n == 0) {
        return 0;
    }
    if (d[n - 1].selesai == 0) {
        return 1 + hitungBelumSelesai(d, n - 1);
    } else {
        return hitungBelumSelesai(d, n - 1);
    }
}

/*
 * Menjumlahkan estJam untuk semua tugas yang belum selesai.
 * Base case     : n == 0 -> tidak ada elemen tersisa, hasil 0.
 * Recursive case: tambahkan estJam elemen ke-(n-1) bila belum selesai,
 *                 lalu panggil ulang n-1.
 */
int totalJamBelumSelesai(struct Tugas d[], int n) {
    if (n == 0) {
        return 0;
    }
    if (d[n - 1].selesai == 0) {
        return d[n - 1].estJam + totalJamBelumSelesai(d, n - 1);
    } else {
        return totalJamBelumSelesai(d, n - 1);
    }
}

/*
 * Menghitung tugas belum selesai yang sudah terlambat (sisaHari < 0).
 * Base case     : n == 0 -> tidak ada elemen tersisa, hasil 0.
 * Recursive case: periksa elemen ke-(n-1), lalu panggil ulang n-1.
 */
int hitungTerlambat(struct Tugas d[], int n) {
    if (n == 0) {
        return 0;
    }
    if (d[n - 1].selesai == 0 && d[n - 1].sisaHari < 0) {
        return 1 + hitungTerlambat(d, n - 1);
    } else {
        return hitungTerlambat(d, n - 1);
    }
}

/* ------------------------- Menu fitur utama ------------------------- */

/* Menu 1: menambah tugas baru. */
void tambahTugas(void) {
    struct Tugas baru;

    if (jumlah >= MAX) {
        printf("Data penuh. Tugas tidak dapat ditambahkan.\n");
        return;
    }

    baru.id = idTerakhir + 1;

    printf("Nama tugas: ");
    bacaBaris(baru.nama, sizeof(baru.nama));

    printf("Mata kuliah: ");
    bacaBaris(baru.matkul, sizeof(baru.matkul));

    printf("Sisa hari sampai deadline (boleh negatif): ");
    while (!bacaAngka(&baru.sisaHari)) {
        printf("Input tidak valid. Masukkan angka: ");
    }

    printf("Estimasi jam pengerjaan (harus > 0): ");
    while (1) {
        if (bacaAngka(&baru.estJam) && baru.estJam > 0) {
            break;
        }
        printf("Input tidak valid. Masukkan angka lebih dari 0: ");
    }

    baru.selesai = 0;
    data[jumlah] = baru;
    jumlah++;
    idTerakhir = baru.id;

    printf("Tugas berhasil ditambahkan dengan ID %d.\n", baru.id);
}

/* Menu 3: mengurutkan berdasarkan sisa hari lalu menampilkan hasil. */
void menuUrutkan(void) {
    if (jumlah == 0) {
        printf("Data kosong, tidak ada yang diurutkan.\n");
        return;
    }
    insertionSortSisaHari();
    printf("Data diurutkan berdasarkan sisa hari (paling mendesak di atas).\n");
    tampilkanSemua();
}

/* Menu 4: mencari tugas berdasarkan id memakai Binary Search. */
void menuCariId(void) {
    int idCari;
    int posisi;
    int i;
    struct Tugas salinan[MAX];   /* salinan agar urutan tampilan tidak berubah */

    if (jumlah == 0) {
        printf("Data masih kosong.\n");
        return;
    }

    printf("Masukkan ID yang dicari: ");
    while (!bacaAngka(&idCari)) {
        printf("Input tidak valid. Masukkan angka: ");
    }

    /* Binary Search hanya sah bila terurut id, jadi salinan diurutkan dahulu. */
    for (i = 0; i < jumlah; i++) {
        salinan[i] = data[i];
    }
    insertionSortId(salinan, jumlah);

    posisi = binarySearchId(salinan, jumlah, idCari);
    if (posisi == -1) {
        printf("Tugas dengan ID tersebut tidak ditemukan.\n");
    } else {
        printf("Tugas ditemukan:\n");
        tampilkanHeader();
        tampilkanSatuTugas(salinan[posisi]);
        garisTabel();
    }
}

/* Menu 5: mencari tugas berdasarkan mata kuliah memakai Linear Search. */
void menuCariMatkul(void) {
    char kunci[30];
    int ketemu;

    if (jumlah == 0) {
        printf("Data masih kosong.\n");
        return;
    }

    printf("Masukkan nama mata kuliah: ");
    bacaBaris(kunci, sizeof(kunci));

    ketemu = linearSearchMatkul(data, jumlah, kunci);
    if (ketemu == 0) {
        printf("Tidak ada tugas untuk mata kuliah tersebut.\n");
    } else {
        printf("Ditemukan %d tugas untuk mata kuliah tersebut.\n", ketemu);
    }
}

/* Menu 6: menampilkan ringkasan beban kerja memakai fungsi rekursif. */
void ringkasanBeban(void) {
    int belum = hitungBelumSelesai(data, jumlah);
    int terlambat = hitungTerlambat(data, jumlah);
    int totalJam = totalJamBelumSelesai(data, jumlah);

    printf("===== RINGKASAN BEBAN KERJA =====\n");
    printf("Jumlah tugas belum selesai : %d\n", belum);
    printf("Jumlah tugas terlambat     : %d\n", terlambat);
    printf("Total jam kerja tersisa    : %d jam\n", totalJam);
    if (totalJam > 20) {
        printf("PERINGATAN: Beban kerja tinggi!\n");
    }
}

/* Menu 7: menandai tugas selesai berdasarkan id. */
void tandaiSelesai(void) {
    int idCari;
    int i;
    int ditemukan = 0;

    if (jumlah == 0) {
        printf("Data masih kosong.\n");
        return;
    }

    printf("Masukkan ID tugas yang telah selesai: ");
    while (!bacaAngka(&idCari)) {
        printf("Input tidak valid. Masukkan angka: ");
    }

    for (i = 0; i < jumlah; i++) {
        if (data[i].id == idCari) {
            ditemukan = 1;
            if (data[i].selesai == 1) {
                printf("Tugas dengan ID %d sudah selesai sebelumnya.\n", idCari);
            } else {
                data[i].selesai = 1;
                printf("Tugas \"%s\" ditandai selesai.\n", data[i].nama);
            }
        }
    }
    if (ditemukan == 0) {
        printf("Tugas dengan ID tersebut tidak ditemukan.\n");
    }
}

/* Menu 8: memajukan waktu satu hari. */
void majuSatuHari(void) {
    int i;
    int diubah = 0;

    for (i = 0; i < jumlah; i++) {
        if (data[i].selesai == 0) {
            data[i].sisaHari = data[i].sisaHari - 1;
            diubah++;
        }
    }

    if (diubah == 0) {
        printf("Tidak ada tugas belum selesai. Tidak ada yang berubah.\n");
    } else {
        printf("Waktu maju 1 hari. Sisa hari %d tugas diperbarui.\n", diubah);
    }
}

/* ------------------------- Simpan dan muat file ------------------------- */

/* Menyimpan semua data ke file data_tugas.txt (dipisah tanda ;). */
void simpanData(void) {
    FILE *fp;
    int i;

    fp = fopen(FILE_DATA, "w");
    if (fp == NULL) {
        printf("Gagal menyimpan data ke file.\n");
        return;
    }
    for (i = 0; i < jumlah; i++) {
        fprintf(fp, "%d;%s;%s;%d;%d;%d\n",
                data[i].id, data[i].nama, data[i].matkul,
                data[i].sisaHari, data[i].estJam, data[i].selesai);
    }
    fclose(fp);
}

/* Memuat data dari file data_tugas.txt saat program mulai. */
void muatData(void) {
    FILE *fp;
    char baris[200];
    struct Tugas t;

    fp = fopen(FILE_DATA, "r");
    if (fp == NULL) {
        /* File belum ada: mulai dengan data kosong tanpa error. */
        return;
    }

    jumlah = 0;
    while (fgets(baris, sizeof(baris), fp) != NULL && jumlah < MAX) {
        hapusNewline(baris);
        if (sscanf(baris, "%d;%49[^;];%29[^;];%d;%d;%d",
                   &t.id, t.nama, t.matkul, &t.sisaHari, &t.estJam,
                   &t.selesai) == 6) {
            data[jumlah] = t;
            jumlah++;
            if (t.id > idTerakhir) {
                idTerakhir = t.id;
            }
        }
    }
    fclose(fp);
}

/* Menampilkan menu utama. */
void tampilkanMenu(void) {
    printf("===== PENGINGAT PRIORITAS TUGAS MAHASISWA =====\n");
    printf("1. Tambah tugas\n");
    printf("2. Tampilkan semua tugas\n");
    printf("3. Urutkan tugas berdasarkan sisa hari (Insertion Sort)\n");
    printf("4. Cari tugas berdasarkan ID (Binary Search)\n");
    printf("5. Cari tugas berdasarkan mata kuliah (Linear Search)\n");
    printf("6. Ringkasan beban kerja\n");
    printf("7. Tandai tugas selesai\n");
    printf("8. Maju 1 hari (kurangi sisaHari semua tugas)\n");
    printf("0. Keluar\n");
}

/* Program utama. */
int main(void) {
    int pilihan;

    muatData();

    do {
        tampilkanMenu();
        printf("Pilihan: ");
        while (!bacaAngka(&pilihan)) {
            printf("Pilihan tidak valid. Masukkan angka: ");
        }

        switch (pilihan) {
            case 1:
                tambahTugas();
                break;
            case 2:
                tampilkanSemua();
                break;
            case 3:
                menuUrutkan();
                break;
            case 4:
                menuCariId();
                break;
            case 5:
                menuCariMatkul();
                break;
            case 6:
                ringkasanBeban();
                break;
            case 7:
                tandaiSelesai();
                break;
            case 8:
                majuSatuHari();
                break;
            case 0:
                simpanData();
                printf("Data disimpan. Terima kasih!\n");
                break;
            default:
                printf("Pilihan tidak tersedia. Silakan pilih 0 sampai 8.\n");
        }
        printf("\n");
    } while (pilihan != 0);

    return 0;
}
```

## Lampiran B. Contoh Data (`data_contoh.txt`)

```
1;Laporan Praktikum Algoritma;Dasar Pemrograman;3;2;0
2;Makalah Sistem Informasi;Pengantar Sistem Informasi;5;4;0
3;Tugas Normalisasi Tabel;Basis Data;-1;3;0
4;Presentasi Struktur Data;Struktur Data;1;2;0
5;Kuis Matematika Diskrit;Matematika Diskrit;0;1;0
6;Resume Jurnal Penelitian;Metode Penelitian;7;2;1
7;Latihan Soal Jurnal Umum;Akuntansi Dasar;2;3;0
```

## Lampiran C. Data Uji (`data_uji.txt`)

```
1;Uji Aman;Pemrograman C;6;2;0
2;Uji Segera;Basis Data;3;4;0
3;Uji Mendesak;Struktur Data;1;3;0
4;Uji Terlambat;Algoritma;-2;5;0
5;Uji Selesai;Pemrograman C;2;3;1
```
