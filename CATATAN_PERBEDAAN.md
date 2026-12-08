# Catatan Perbedaan Versi 1 (`versi1_awal.c`) dan Versi 2 (`versi2_final.c`)

Dokumen ini hanya mencatat perbedaan yang **benar-benar ada di kedua file** dan
sudah dibuktikan lewat pengujian. Nomor baris mengacu pada file masing-masing.

---

## 1. Input angka memakai `scanf` langsung (macet saat diisi huruf)

**Masalah di versi 1**
Saat pengguna mengetik huruf pada kolom angka (misalnya `sisaHari = abc`),
program menjalankan menu/tambah tugas terus-menerus tanpa henti. Pengguna tidak
bisa keluar.

**Akar penyebab**
`main` (baris 336) dan `tambahTugas` (baris 172, 175), `menuCariId`
(baris 206), serta `tandaiSelesai` (baris 278) memakai `scanf("%d", ...)`.
Ketika input bukan angka, `scanf` gagal membaca, tidak membuang karakter huruf
dari buffer, sehingga karakter yang sama dibaca berulang -> lingkaran tak
berujung.

**Kode sebelum (versi 1)**

```c
printf("Pilihan: ");
scanf("%d", &pilihan);
```

**Kode sesudah (versi 2)**

```c
/* fungsi bacaAngka: memakai fgets lalu sscanf */
int bacaAngka(int *hasil) {
    char baris[100];
    char sisa;
    if (fgets(baris, sizeof(baris), stdin) == NULL) { ... }
    if (sscanf(baris, "%d %c", hasil, &sisa) == 1) {
        return 1; /* valid */
    }
    return 0; /* bukan angka */
}

/* pemakaian di main */
printf("Pilihan: ");
while (!bacaAngka(&pilihan)) {
    printf("Pilihan tidak valid. Masukkan angka: ");
}
```

**Dampak**
Input huruf ditolak dengan pesan, lalu diminta ulang. Program tidak pernah
macet. (Skenario uji 3: versi 1 macet, versi 2 aman.)

---

## 2. Tidak ada validasi `estJam > 0`

**Masalah di versi 1**
`estJam = -1` tetap diterima dan tersimpan. Aturan spesifikasi (estJam harus
> 0) tidak terpenuhi.

**Akar penyebab**
`tambahTugas` (baris 175) hanya membaca `scanf("%d", &baru.estJam);` lalu
langsung menyimpan tanpa memeriksa nilainya.

**Kode sebelum (versi 1)**

```c
printf("Estimasi jam pengerjaan: ");
scanf("%d", &baru.estJam);
```

**Kode sesudah (versi 2)**

```c
printf("Estimasi jam pengerjaan (harus > 0): ");
while (1) {
    if (bacaAngka(&baru.estJam) && baru.estJam > 0) {
        break;
    }
    printf("Input tidak valid. Masukkan angka lebih dari 0: ");
}
```

**Dampak**
`estJam` negatif atau nol ditolak dan diminta ulang. (Skenario uji 2: versi 1
gagal, versi 2 benar.)

---

## 3. Binary Search tidak mengurutkan ulang berdasarkan id

**Masalah di versi 1**
Setelah data diurutkan berdasarkan `sisaHari`, pencarian id memakai Binary
Search bisa gagal menemukan tugas yang **sebenarnya ada**. Contoh: data berisi
id 1, 2, 3; setelah diurutkan (urutan menjadi 2, 3, 1), pencarian id 1
menghasilkan "tidak ditemukan".

**Akar penyebab**
`binarySearchId` (baris 108) bekerja langsung pada array `data`, padahal
Binary Search hanya sah bila array terurut berdasarkan id. Setelah menu 3,
urutan id rusak.

**Kode sebelum (versi 1)**

```c
int binarySearchId(int idCari) {   /* langsung memakai array global data */
    ...
}

/* di menuCariId */
scanf("%d", &idCari);
posisi = binarySearchId(idCari);
```

**Kode sesudah (versi 2)**

```c
struct Tugas salinan[MAX];   /* salinan agar urutan tampilan tidak berubah */
for (i = 0; i < jumlah; i++) {
    salinan[i] = data[i];
}
insertionSortId(salinan, jumlah);              /* urutkan salinan by id */
posisi = binarySearchId(salinan, jumlah, idCari);
```

**Dampak**
Pencarian id selalu benar tanpa mengubah urutan data yang tampil. (Skenario uji
6 bagian "setelah sorting" gagal di versi 1, benar di versi 2.)

---

## 4. ID otomatis dihitung dari elemen terakhir (salah setelah sorting)

**Masalah di versi 1**
Saat menambah tugas **setelah** menu 3 (sorting), id baru bisa **duplikat**.
Contoh: data id 1, 2, 3 lalu diurutkan sehingga elemen terakhir ber-id 1;
menambah tugas berikutnya memberi id 2 lagi (bentrok).

**Akar penyebab**
`tambahTugas` (baris 162) menghitung `baru.id = data[jumlah - 1].id + 1;`,
yaitu id elemen terakhir array. Setelah sorting, elemen terakhir bukan id
terbesar.

**Kode sebelum (versi 1)**

```c
if (jumlah == 0) {
    baru.id = 1;
} else {
    baru.id = data[jumlah - 1].id + 1;
}
```

**Kode sesudah (versi 2)**

```c
int idTerakhir = 0;   /* variabel global baru */
...
baru.id = idTerakhir + 1;   /* selalu naik dari id terbesar */
...
idTerakhir = baru.id;
```

**Dampak**
ID selalu unik dan naik. (Bukti uji: versi 1 memberi id 2 (duplikat), versi 2
memberi id 4.)

---

## 5. Pencarian mata kuliah peka huruf besar/kecil

**Masalah di versi 1**
Mencari `dasar pemrograman` (huruf kecil) tidak menemukan `Dasar Pemrograman`,
padahal seharusnya cocok.

**Akar penyebab**
`linearSearchMatkul` (baris 135) memakai `strcmp` yang membedakan huruf besar
dan huruf kecil.

**Kode sebelum (versi 1)**

```c
if (strcmp(data[i].matkul, kunci) == 0) {
```

**Kode sesudah (versi 2)**

```c
/* fungsi matkulSama: bandingkan per huruf memakai tolower */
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
...
if (matkulSama(d[i].matkul, kunci)) {
```

**Dampak**
Pencarian mata kuliah tidak peduli huruf besar/kecil (sesuai spesifikasi 5.5).

---

## 6. Ringkasan memakai perulangan, bukan fungsi rekursif

**Masalah di versi 1**
Aturan spesifikasi 5.6 (tiga fungsi rekursif) belum dipenuhi. Versi 1 hanya
memakai perulangan biasa di `ringkasanBeban` (baris 241).

**Akar penyebab**
Perhitungan belum selesai, terlambat, dan total jam dilakukan dengan satu
perulangan `for`, bukan rekursi.

**Kode sebelum (versi 1)**

```c
void ringkasanBeban(void) {
    ...
    for (i = 0; i < jumlah; i++) {
        if (data[i].selesai == 0) {
            belum++;
            totalJam = totalJam + data[i].estJam;
            if (data[i].sisaHari < 0) { terlambat++; }
        }
    }
    ...
}
```

**Kode sesudah (versi 2)**

```c
int hitungBelumSelesai(struct Tugas d[], int n);    /* base: n==0 */
int totalJamBelumSelesai(struct Tugas d[], int n);
int hitungTerlambat(struct Tugas d[], int n);
...
int belum = hitungBelumSelesai(data, jumlah);
int terlambat = hitungTerlambat(data, jumlah);
int totalJam = totalJamBelumSelesai(data, jumlah);
```

**Dampak**
Tiga fungsi rekursif terpenuhi (pola base case `n == 0`, rekursi ke `n - 1`),
sesuai spesifikasi 5.6.

---

## 7. Belum ada simpan/muat data ke file

**Masalah di versi 1**
Data hilang setiap program ditutup. Tidak ada file `data_tugas.txt`.

**Akar penyebab**
Versi 1 tidak memiliki fungsi simpan/muat dan tidak memanggilnya.

**Kode sebelum (versi 1)**

```c
/* main: langsung mulai, tidak ada muatData() dan simpanData() */
int main(void) {
    int pilihan;
    do { ... } while (pilihan != 0);
    return 0;
}
```

**Kode sesudah (versi 2)**

```c
void simpanData(void) {   /* tulis ke data_tugas.txt, dipisah ; */
    fp = fopen(FILE_DATA, "w");
    ...
    fprintf(fp, "%d;%s;%s;%d;%d;%d\n", ...);
}

void muatData(void) {     /* baca saat mulai, abaikan bila file belum ada */
    fp = fopen(FILE_DATA, "r");
    if (fp == NULL) { return; }
    ...
}

/* main */
muatData();
...
case 0:
    simpanData();
```

**Dampak**
Data tersimpan dan dimuat kembali (fitur tambahan nilai, spesifikasi 6).
