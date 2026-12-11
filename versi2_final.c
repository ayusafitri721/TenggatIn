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
    printf("\n");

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
    printf("\n");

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
    printf("\n");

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
    printf("\n");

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
