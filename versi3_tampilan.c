/*
 * Program : Pengingat Prioritas Tugas Mahasiswa
 * Versi   : 3 (tampilan ASCII art + warna + animasi)
 * Mata kuliah : Dasar Pemrograman
 *
 * CATATAN PENTING:
 * Versi ini memakai kode warna ANSI, ASCII art besar, dan animasi
 * (banner, jam pasir berputar, spinner, progress bar). Ini DI LUAR aturan
 * spesifikasi yang melarang kode warna ANSI. Versi ini untuk presentasi.
 * Untuk dikumpulkan sesuai soal, tetap pakai versi2_final.c.
 *
 * Disarankan dijalankan di Windows Terminal / CMD Windows 10 ke atas
 * (juga jalan di Linux/WSL). Kompilasi:
 *   gcc versi3_tampilan.c -o tugas_keren
 *
 * Inspirasi gaya ASCII art: https://www.asciiart.eu (diadaptasi).
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/* ---------------- Warna + animasi lintas sistem ---------------- */

#ifdef _WIN32
    #include <windows.h>
    /* Mengaktifkan kode warna ANSI di CMD Windows 10 ke atas. */
    void aktifkanWarna(void) {
        HANDLE keluaran = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (GetConsoleMode(keluaran, &mode)) {
            SetConsoleMode(keluaran, mode | 0x0004); /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
        }
    }
    void jeda(int milidetik) {
        Sleep((DWORD)milidetik);
    }
    void bersihkanLayar(void) {
        system("cls");
    }
#else
    #include <unistd.h>
    void aktifkanWarna(void) { }
    void jeda(int milidetik) {
        usleep(milidetik * 1000);
    }
    void bersihkanLayar(void) {
        system("clear");
    }
#endif

/* Palet warna yang selaras. */
#define WARNA_RESET        "\033[0m"
#define WARNA_TEBAL        "\033[1m"
#define WARNA_MERAH        "\033[31m"
#define WARNA_HIJAU        "\033[32m"
#define WARNA_KUNING       "\033[33m"
#define WARNA_BIRU         "\033[34m"
#define WARNA_MAGENTA      "\033[35m"
#define WARNA_CYAN         "\033[36m"
#define WARNA_ABU          "\033[90m"
#define WARNA_TEBAL_CYAN   "\033[1;36m"
#define WARNA_TEBAL_KUNING "\033[1;33m"

#define MAX 100
#define FILE_DATA "data_tugas.txt"

/* ---------------- Struktur data ---------------- */

struct Tugas {
    int  id;
    char nama[50];
    char matkul[30];
    int  sisaHari;
    int  estJam;
    int  selesai;
};

struct Tugas data[MAX];
int jumlah = 0;
int idTerakhir = 0;

/* ---------------- ASCII art ---------------- */

/* Judul "TENGGATIN" dalam huruf blok. */
char *JUDUL_BESAR[5] = {
    "#####  #####  #   #   ####   ####    #    #####  ###  #   #",
    "  #    #      ##  #  #      #       # #     #     #   ##  #",
    "  #    ####   # # #  # ###  # ###  #####    #     #   # # #",
    "  #    #      #  ##  #   #  #   #  #   #    #     #   #  ##",
    "  #    #####  #   #   ###    ###   #   #    #    ###  #   #",
};

/* Enam frame jam pasir untuk animasi memuat data. */
char *JAM_PASIR[6][12] = {
  {
    " ___________ ",
    " \\#########/ ",
    "  \\#######/  ",
    "   \\#####/   ",
    "    \\###/    ",
    "     \\#/     ",
    "     / \\     ",
    "    /   \\    ",
    "   /     \\   ",
    "  /       \\  ",
    " /         \\ ",
    " \\_________/ ",
  },
  {
    " ___________ ",
    " \\         / ",
    "  \\#######/  ",
    "   \\#####/   ",
    "    \\###/    ",
    "     \\#/     ",
    "     /#\\     ",
    "    /   \\    ",
    "   /     \\   ",
    "  /       \\  ",
    " /         \\ ",
    " \\_________/ ",
  },
  {
    " ___________ ",
    " \\         / ",
    "  \\       /  ",
    "   \\#####/   ",
    "    \\###/    ",
    "     \\#/     ",
    "     /#\\     ",
    "    /###\\    ",
    "   /     \\   ",
    "  /       \\  ",
    " /         \\ ",
    " \\_________/ ",
  },
  {
    " ___________ ",
    " \\         / ",
    "  \\       /  ",
    "   \\     /   ",
    "    \\###/    ",
    "     \\#/     ",
    "     /#\\     ",
    "    /###\\    ",
    "   /#####\\   ",
    "  /       \\  ",
    " /         \\ ",
    " \\_________/ ",
  },
  {
    " ___________ ",
    " \\         / ",
    "  \\       /  ",
    "   \\     /   ",
    "    \\   /    ",
    "     \\#/     ",
    "     /#\\     ",
    "    /###\\    ",
    "   /#####\\   ",
    "  /#######\\  ",
    " /         \\ ",
    " \\_________/ ",
  },
  {
    " ___________ ",
    " \\         / ",
    "  \\       /  ",
    "   \\     /   ",
    "    \\   /    ",
    "     \\ /     ",
    "     /#\\     ",
    "    /###\\    ",
    "   /#####\\   ",
    "  /#######\\  ",
    " /#########\\ ",
    " \\_________/ ",
  },
};

/* ---------------- Fungsi animasi ---------------- */

/* Memindahkan kursor ke atas sebanyak n baris (untuk animasi di tempat). */
void gerakKursorNaik(int baris) {
    printf("\033[%dA", baris);
}

/* Menggambar garis pembatas banner. */
void garisBanner(void) {
    int i;
    printf("%s   +", WARNA_CYAN);
    for (i = 0; i < 61; i++) {
        printf("=");
    }
    printf("+%s\n", WARNA_RESET);
}

/* Menampilkan teks huruf per huruf (efek mengetik). */
void tampilHurufPerHuruf(char teks[], char *warna, int tunda) {
    int i = 0;
    printf("%s", warna);
    while (teks[i] != '\0') {
        printf("%c", teks[i]);
        fflush(stdout);
        jeda(tunda);
        i++;
    }
    printf("%s", WARNA_RESET);
}

/* Progress bar dengan kepala panah, mengisi perlahan. */
void progressBar(int panjang, char *warna) {
    int i;
    printf("%s[", warna);
    for (i = 0; i < panjang; i++) {
        printf("=");
        fflush(stdout);
        jeda(12);
    }
    printf(">%s", WARNA_RESET);
}

/* Spinner berputar sebentar di tempat. */
void spinner(char *label) {
    char pola[4];
    int i;
    pola[0] = '|';
    pola[1] = '/';
    pola[2] = '-';
    pola[3] = '\\';

    printf("%s%s%s ", WARNA_ABU, label, WARNA_RESET);
    for (i = 0; i < 10; i++) {
        printf("\b%s%c%s", WARNA_CYAN, pola[i % 4], WARNA_RESET);
        fflush(stdout);
        jeda(60);
    }
    printf("\b \b");
}

/* Animasi jam pasir berputar (mengisi lalu membalik). */
void animasiJamPasir(int putaran) {
    int totalFrame = putaran * 6;
    int f;
    int i;

    for (f = 0; f < totalFrame; f++) {
        for (i = 0; i < 12; i++) {
            printf("     %s%s%s\n", WARNA_KUNING, JAM_PASIR[f % 6][i], WARNA_RESET);
        }
        fflush(stdout);
        jeda(150);
        if (f < totalFrame - 1) {
            gerakKursorNaik(12);
        }
    }
}

/* Menampilkan banner pembuka dengan judul ASCII art dan jam pasir. */
void tampilBanner(void) {
    int i;

    bersihkanLayar();

    garisBanner();
    for (i = 0; i < 5; i++) {
        printf("   %s%s%s\n", WARNA_TEBAL_KUNING, JUDUL_BESAR[i], WARNA_RESET);
        jeda(60);
    }
    garisBanner();

    printf("\n");
    printf("        ");
    tampilHurufPerHuruf("Pengingat Prioritas Tugas Mahasiswa", WARNA_TEBAL_CYAN, 12);
    printf("\n\n");

    printf("%s        Memuat data tugas...%s\n\n", WARNA_ABU, WARNA_RESET);
    animasiJamPasir(2);
    printf("\n\n");
}

/* ---------------- Fungsi bantuan input ---------------- */

/* Menghapus karakter newline di akhir teks. */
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

/* Membaca angka dengan aman (fgets + sscanf). 1 = valid, 0 = bukan angka. */
int bacaAngka(int *hasil) {
    char baris[100];
    char sisa;

    if (fgets(baris, sizeof(baris), stdin) == NULL) {
        printf("\n%sInput berakhir. Program dihentikan.%s\n", WARNA_KUNING, WARNA_RESET);
        exit(0);
    }
    if (sscanf(baris, "%d %c", hasil, &sisa) == 1) {
        return 1;
    }
    return 0;
}

/* Membaca satu baris teks (nama / mata kuliah). */
void bacaBaris(char tujuan[], int ukuran) {
    if (fgets(tujuan, ukuran, stdin) != NULL) {
        hapusNewline(tujuan);
    } else {
        tujuan[0] = '\0';
    }
}

/* ---------------- Status dan warna status ---------------- */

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

/* Memilih warna sesuai tingkat urgensi. */
char *warnaStatus(struct Tugas t) {
    if (t.selesai == 1) {
        return WARNA_BIRU;
    }
    if (t.sisaHari < 0) {
        return WARNA_MERAH;
    }
    if (t.sisaHari <= 1) {
        return WARNA_TEBAL_KUNING;
    }
    if (t.sisaHari <= 3) {
        return WARNA_KUNING;
    }
    return WARNA_HIJAU;
}

/* ---------------- Tampilan tabel ---------------- */

/* Garis batas tabel. */
void garisTabel(void) {
    printf("%s+------+--------------------------------+----------------------------+-----------+----------+---------+-----------+%s\n",
           WARNA_CYAN, WARNA_RESET);
}

/* Judul kolom tabel. */
void tampilkanHeader(void) {
    garisTabel();
    printf("%s| %-4s | %-30s | %-26s | %-9s | %-8s | %-7s | %-9s |%s\n",
           WARNA_TEBAL_CYAN, "ID", "Nama", "Mata Kuliah", "Sisa Hari",
           "Est.Jam", "Selesai", "Status", WARNA_RESET);
    garisTabel();
}

/* Satu baris tugas; kolom status diberi warna sesuai urgensi. */
void tampilkanSatuTugas(struct Tugas t) {
    printf("%s| %-4d | %-30s | %-26s | %-9d | %-8d | %-7s | %s%-9s%s |%s\n",
           WARNA_RESET,
           t.id, t.nama, t.matkul, t.sisaHari, t.estJam,
           (t.selesai == 1 ? "Ya" : "Tidak"),
           warnaStatus(t), statusUrgensi(t), WARNA_RESET, WARNA_RESET);
    fflush(stdout);
    jeda(45);
}

/* Menampilkan semua tugas (baris muncul satu per satu). */
void tampilkanSemua(void) {
    int i;
    if (jumlah == 0) {
        printf("%sData masih kosong.%s\n", WARNA_KUNING, WARNA_RESET);
        return;
    }
    tampilkanHeader();
    for (i = 0; i < jumlah; i++) {
        tampilkanSatuTugas(data[i]);
    }
    garisTabel();
    printf("%sTotal: %d tugas.%s\n", WARNA_ABU, jumlah, WARNA_RESET);
}

/* ---------------- Sorting ---------------- */

/* Insertion Sort: urutkan data berdasarkan sisaHari naik. */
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

/* Insertion Sort pada salinan berdasarkan id naik. */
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

/* ---------------- Searching ---------------- */

/* Binary Search id pada array yang sudah terurut id. */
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

/* Membandingkan mata kuliah tanpa peduli huruf besar/kecil. */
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

/* Linear Search mata kuliah; mengembalikan jumlah yang cocok. */
int linearSearchMatkul(struct Tugas d[], int n, char kunci[]) {
    int i;
    int ketemu = 0;

    for (i = 0; i < n; i++) {
        if (matkulSama(d[i].matkul, kunci)) {
            if (ketemu == 0) {
                printf("%sHasil pencarian:%s\n", WARNA_MAGENTA, WARNA_RESET);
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

/* ---------------- Fungsi rekursif ---------------- */

/* Base case n==0; rekursif: proses elemen n-1 lalu panggil n-1. */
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

/* Base case n==0; menjumlahkan estJam tugas yang belum selesai. */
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

/* Base case n==0; menghitung tugas belum selesai yang sisaHari < 0. */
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

/* ---------------- Menu fitur ---------------- */

/* Menu 1: tambah tugas. */
void tambahTugas(void) {
    struct Tugas baru;

    if (jumlah >= MAX) {
        printf("%sData penuh. Tugas tidak dapat ditambahkan.%s\n", WARNA_MERAH, WARNA_RESET);
        return;
    }

    baru.id = idTerakhir + 1;

    printf("%sNama tugas: %s", WARNA_CYAN, WARNA_RESET);
    bacaBaris(baru.nama, sizeof(baru.nama));

    printf("%sMata kuliah: %s", WARNA_CYAN, WARNA_RESET);
    bacaBaris(baru.matkul, sizeof(baru.matkul));

    printf("%sSisa hari sampai deadline (boleh negatif): %s", WARNA_CYAN, WARNA_RESET);
    while (!bacaAngka(&baru.sisaHari)) {
        printf("%sInput tidak valid. Masukkan angka: %s", WARNA_MERAH, WARNA_RESET);
    }

    printf("%sEstimasi jam pengerjaan (harus > 0): %s", WARNA_CYAN, WARNA_RESET);
    while (1) {
        if (bacaAngka(&baru.estJam) && baru.estJam > 0) {
            break;
        }
        printf("%sInput tidak valid. Masukkan angka lebih dari 0: %s", WARNA_MERAH, WARNA_RESET);
    }

    baru.selesai = 0;
    data[jumlah] = baru;
    jumlah++;
    idTerakhir = baru.id;

    printf("%sTugas berhasil ditambahkan dengan ID %d.%s\n", WARNA_HIJAU, baru.id, WARNA_RESET);
}

/* Menu 3: urutkan berdasarkan sisa hari. */
void menuUrutkan(void) {
    if (jumlah == 0) {
        printf("%sData kosong, tidak ada yang diurutkan.%s\n", WARNA_KUNING, WARNA_RESET);
        return;
    }
    spinner("Mengurutkan data");
    printf("\n");
    insertionSortSisaHari();
    printf("%sData diurutkan berdasarkan sisa hari (paling mendesak di atas).%s\n",
           WARNA_HIJAU, WARNA_RESET);
    tampilkanSemua();
}

/* Menu 4: cari berdasarkan id (Binary Search). */
void menuCariId(void) {
    int idCari;
    int posisi;
    int i;
    struct Tugas salinan[MAX];

    if (jumlah == 0) {
        printf("%sData masih kosong.%s\n", WARNA_KUNING, WARNA_RESET);
        return;
    }

    printf("%sMasukkan ID yang dicari: %s", WARNA_CYAN, WARNA_RESET);
    while (!bacaAngka(&idCari)) {
        printf("%sInput tidak valid. Masukkan angka: %s", WARNA_MERAH, WARNA_RESET);
    }

    spinner("Mencari");
    printf("\n");

    for (i = 0; i < jumlah; i++) {
        salinan[i] = data[i];
    }
    insertionSortId(salinan, jumlah);

    posisi = binarySearchId(salinan, jumlah, idCari);
    if (posisi == -1) {
        printf("%sTugas dengan ID tersebut tidak ditemukan.%s\n", WARNA_MERAH, WARNA_RESET);
    } else {
        printf("%sTugas ditemukan:%s\n", WARNA_HIJAU, WARNA_RESET);
        tampilkanHeader();
        tampilkanSatuTugas(salinan[posisi]);
        garisTabel();
    }
}

/* Menu 5: cari berdasarkan mata kuliah (Linear Search). */
void menuCariMatkul(void) {
    char kunci[30];
    int ketemu;

    if (jumlah == 0) {
        printf("%sData masih kosong.%s\n", WARNA_KUNING, WARNA_RESET);
        return;
    }

    printf("%sMasukkan nama mata kuliah: %s", WARNA_CYAN, WARNA_RESET);
    bacaBaris(kunci, sizeof(kunci));

    spinner("Mencari");
    printf("\n");

    ketemu = linearSearchMatkul(data, jumlah, kunci);
    if (ketemu == 0) {
        printf("%sTidak ada tugas untuk mata kuliah tersebut.%s\n", WARNA_MERAH, WARNA_RESET);
    } else {
        printf("%sDitemukan %d tugas untuk mata kuliah tersebut.%s\n",
               WARNA_HIJAU, ketemu, WARNA_RESET);
    }
}

/* Menu 6: ringkasan beban kerja dengan bar animasi. */
void ringkasanBeban(void) {
    int belum = hitungBelumSelesai(data, jumlah);
    int terlambat = hitungTerlambat(data, jumlah);
    int totalJam = totalJamBelumSelesai(data, jumlah);
    int panjangBar = totalJam;
    char *warnaBeban = WARNA_HIJAU;

    if (panjangBar > 40) {
        panjangBar = 40;
    }
    if (totalJam > 20) {
        warnaBeban = WARNA_MERAH;
    } else if (totalJam > 10) {
        warnaBeban = WARNA_KUNING;
    }

    printf("%s===== RINGKASAN BEBAN KERJA =====%s\n", WARNA_TEBAL_KUNING, WARNA_RESET);
    printf("  Jumlah tugas belum selesai : %s%d%s\n", WARNA_CYAN, belum, WARNA_RESET);
    printf("  Jumlah tugas terlambat     : %s%d%s\n", WARNA_MERAH, terlambat, WARNA_RESET);
    printf("  Total jam kerja tersisa    : %s%d jam%s\n", warnaBeban, totalJam, WARNA_RESET);
    printf("  Beban kerja ");
    progressBar(panjangBar, warnaBeban);
    printf("\n");

    if (totalJam > 20) {
        printf("  %s%sPERINGATAN: Beban kerja tinggi!%s\n",
               WARNA_TEBAL, WARNA_MERAH, WARNA_RESET);
    }
}

/* Menu 7: tandai tugas selesai. */
void tandaiSelesai(void) {
    int idCari;
    int i;
    int ditemukan = 0;

    if (jumlah == 0) {
        printf("%sData masih kosong.%s\n", WARNA_KUNING, WARNA_RESET);
        return;
    }

    printf("%sMasukkan ID tugas yang telah selesai: %s", WARNA_CYAN, WARNA_RESET);
    while (!bacaAngka(&idCari)) {
        printf("%sInput tidak valid. Masukkan angka: %s", WARNA_MERAH, WARNA_RESET);
    }

    for (i = 0; i < jumlah; i++) {
        if (data[i].id == idCari) {
            ditemukan = 1;
            if (data[i].selesai == 1) {
                printf("%sTugas dengan ID %d sudah selesai sebelumnya.%s\n",
                       WARNA_KUNING, idCari, WARNA_RESET);
            } else {
                data[i].selesai = 1;
                printf("%sTugas \"%s\" ditandai selesai.%s\n",
                       WARNA_HIJAU, data[i].nama, WARNA_RESET);
            }
        }
    }
    if (ditemukan == 0) {
        printf("%sTugas dengan ID tersebut tidak ditemukan.%s\n", WARNA_MERAH, WARNA_RESET);
    }
}

/* Menu 8: maju 1 hari. */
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
        printf("%sTidak ada tugas belum selesai. Tidak ada yang berubah.%s\n",
               WARNA_KUNING, WARNA_RESET);
    } else {
        printf("%sWaktu maju 1 hari. Sisa hari %d tugas diperbarui.%s\n",
               WARNA_HIJAU, diubah, WARNA_RESET);
    }
}

/* ---------------- Simpan / muat file ---------------- */

/* Menyimpan data ke data_tugas.txt. */
void simpanData(void) {
    FILE *fp;
    int i;

    fp = fopen(FILE_DATA, "w");
    if (fp == NULL) {
        printf("%sGagal menyimpan data ke file.%s\n", WARNA_MERAH, WARNA_RESET);
        return;
    }
    for (i = 0; i < jumlah; i++) {
        fprintf(fp, "%d;%s;%s;%d;%d;%d\n",
                data[i].id, data[i].nama, data[i].matkul,
                data[i].sisaHari, data[i].estJam, data[i].selesai);
    }
    fclose(fp);
}

/* Memuat data dari data_tugas.txt saat mulai. */
void muatData(void) {
    FILE *fp;
    char baris[200];
    struct Tugas t;

    fp = fopen(FILE_DATA, "r");
    if (fp == NULL) {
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

/* Menampilkan menu utama dengan warna. */
void garisMenu(void) {
    int i;
    printf("%s  +", WARNA_CYAN);
    for (i = 0; i < 50; i++) {
        printf("-");
    }
    printf("+%s\n", WARNA_RESET);
}

void tampilkanMenu(void) {
    garisMenu();
    printf("  |       %sPENGINGAT PRIORITAS TUGAS MAHASISWA%s        |\n",
           WARNA_TEBAL_KUNING, WARNA_RESET);
    garisMenu();
    printf("  %s1.%s Tambah tugas\n", WARNA_HIJAU, WARNA_RESET);
    printf("  %s2.%s Tampilkan semua tugas\n", WARNA_HIJAU, WARNA_RESET);
    printf("  %s3.%s Urutkan tugas berdasarkan sisa hari (Insertion Sort)\n", WARNA_HIJAU, WARNA_RESET);
    printf("  %s4.%s Cari tugas berdasarkan ID (Binary Search)\n", WARNA_HIJAU, WARNA_RESET);
    printf("  %s5.%s Cari tugas berdasarkan mata kuliah (Linear Search)\n", WARNA_HIJAU, WARNA_RESET);
    printf("  %s6.%s Ringkasan beban kerja\n", WARNA_HIJAU, WARNA_RESET);
    printf("  %s7.%s Tandai tugas selesai\n", WARNA_HIJAU, WARNA_RESET);
    printf("  %s8.%s Maju 1 hari (kurangi sisaHari semua tugas)\n", WARNA_HIJAU, WARNA_RESET);
    printf("  %s0.%s Keluar\n", WARNA_MERAH, WARNA_RESET);
    garisMenu();
}

/* Menampilkan penutup berupa wajah ASCII art. */
void tampilPenutup(void) {
    printf("\n%s", WARNA_HIJAU);
    printf("        .-\"\"\"\"\"-.        \n");
    printf("       /  _   _  \\       \n");
    printf("      |  (o) (o)  |      \n");
    printf("      |     ^     |      \n");
    printf("       \\  '---'  /       \n");
    printf("        '-.....-'        \n");
    printf("   Data tersimpan. Terima kasih!\n");
    printf("%s", WARNA_RESET);
}

/* Program utama. */
int main(void) {
    int pilihan;

    aktifkanWarna();
    tampilBanner();
    muatData();

    do {
        tampilkanMenu();
        printf("%sPilihan: %s", WARNA_TEBAL_CYAN, WARNA_RESET);
        while (!bacaAngka(&pilihan)) {
            printf("%sPilihan tidak valid. Masukkan angka: %s", WARNA_MERAH, WARNA_RESET);
        }

        printf("\n");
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
                spinner("Menyimpan data");
                simpanData();
                tampilPenutup();
                break;
            default:
                printf("%sPilihan tidak tersedia. Silakan pilih 0 sampai 8.%s\n",
                       WARNA_MERAH, WARNA_RESET);
        }
        printf("\n");
    } while (pilihan != 0);

    return 0;
}
