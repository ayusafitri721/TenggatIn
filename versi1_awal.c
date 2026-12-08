/*
 * Program : Pengingat Prioritas Tugas Mahasiswa
 * Versi   : 1 (awal / sederhana)
 * Mata kuliah : Dasar Pemrograman
 *
 * Versi ini ditulis dengan cara yang paling lazim dipakai pemula:
 * input angka memakai scanf langsung, tanpa validasi estJam,
 * pencarian id langsung pada data, pencarian mata kuliah peka
 * huruf besar/kecil, dan belum ada simpan/muat file.
 *
 * Kompilasi: gcc versi1_awal.c -o tugas
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

/* Struktur data satu tugas */
struct Tugas {
    int  id;            /* kunci unik, otomatis naik mulai dari 1 */
    char nama[50];      /* nama tugas, boleh mengandung spasi */
    char matkul[30];    /* nama mata kuliah, boleh mengandung spasi */
    int  sisaHari;      /* sisa hari sampai deadline (negatif = terlambat) */
    int  estJam;        /* estimasi jam pengerjaan */
    int  selesai;       /* 0 = belum selesai, 1 = selesai */
};

/* Variabel global */
struct Tugas data[MAX];
int jumlah = 0;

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

/* Insertion Sort: mengurutkan data berdasarkan sisaHari naik. */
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

/*
 * Binary Search berdasarkan id.
 * Versi awal ini langsung mencari pada array data tanpa mengurutkan
 * ulang berdasarkan id terlebih dahulu.
 */
int binarySearchId(int idCari) {
    int kiri = 0;
    int kanan = jumlah - 1;
    int tengah;

    while (kiri <= kanan) {
        tengah = (kiri + kanan) / 2;
        if (data[tengah].id == idCari) {
            return tengah;
        } else if (data[tengah].id < idCari) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }
    return -1;
}

/*
 * Linear Search mata kuliah.
 * Versi awal ini masih peka huruf besar/kecil (memakai strcmp).
 */
int linearSearchMatkul(char kunci[]) {
    int i;
    int ketemu = 0;

    for (i = 0; i < jumlah; i++) {
        if (strcmp(data[i].matkul, kunci) == 0) {
            if (ketemu == 0) {
                printf("Hasil pencarian:\n");
                tampilkanHeader();
            }
            tampilkanSatuTugas(data[i]);
            ketemu++;
        }
    }
    if (ketemu > 0) {
        garisTabel();
    }
    return ketemu;
}

/* Menu 1: menambah tugas baru (memakai scanf langsung). */
void tambahTugas(void) {
    struct Tugas baru;

    if (jumlah >= MAX) {
        printf("Data penuh. Tugas tidak dapat ditambahkan.\n");
        return;
    }

    if (jumlah == 0) {
        baru.id = 1;
    } else {
        baru.id = data[jumlah - 1].id + 1;
    }

    printf("Nama tugas: ");
    scanf(" %49[^\n]", baru.nama);

    printf("Mata kuliah: ");
    scanf(" %29[^\n]", baru.matkul);

    printf("Sisa hari sampai deadline (boleh negatif): ");
    scanf("%d", &baru.sisaHari);

    printf("Estimasi jam pengerjaan: ");
    scanf("%d", &baru.estJam);

    baru.selesai = 0;
    data[jumlah] = baru;
    jumlah++;

    printf("Tugas berhasil ditambahkan dengan ID %d.\n", baru.id);
}

/* Menu 3: mengurutkan berdasarkan sisa hari lalu menampilkan hasil. */
void menuUrutkan(void) {
    if (jumlah == 0) {
        printf("Data kosong, tidak ada yang diurutkan.\n");
        return;
    }
    insertionSortSisaHari();
    printf("Data diurutkan berdasarkan sisa hari.\n");
    tampilkanSemua();
}

/* Menu 4: mencari tugas berdasarkan id. */
void menuCariId(void) {
    int idCari;
    int posisi;

    if (jumlah == 0) {
        printf("Data masih kosong.\n");
        return;
    }

    printf("Masukkan ID yang dicari: ");
    scanf("%d", &idCari);

    posisi = binarySearchId(idCari);
    if (posisi == -1) {
        printf("Tugas dengan ID tersebut tidak ditemukan.\n");
    } else {
        printf("Tugas ditemukan:\n");
        tampilkanHeader();
        tampilkanSatuTugas(data[posisi]);
        garisTabel();
    }
}

/* Menu 5: mencari tugas berdasarkan mata kuliah. */
void menuCariMatkul(void) {
    char kunci[30];
    int ketemu;

    if (jumlah == 0) {
        printf("Data masih kosong.\n");
        return;
    }

    printf("Masukkan nama mata kuliah: ");
    scanf(" %29[^\n]", kunci);

    ketemu = linearSearchMatkul(kunci);
    if (ketemu == 0) {
        printf("Tidak ada tugas untuk mata kuliah tersebut.\n");
    } else {
        printf("Ditemukan %d tugas untuk mata kuliah tersebut.\n", ketemu);
    }
}

/* Menu 6: ringkasan beban kerja (memakai perulangan biasa). */
void ringkasanBeban(void) {
    int i;
    int belum = 0;
    int terlambat = 0;
    int totalJam = 0;

    for (i = 0; i < jumlah; i++) {
        if (data[i].selesai == 0) {
            belum++;
            totalJam = totalJam + data[i].estJam;
            if (data[i].sisaHari < 0) {
                terlambat++;
            }
        }
    }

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
    scanf("%d", &idCari);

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
        printf("Tidak ada tugas belum selesai.\n");
    } else {
        printf("Waktu maju 1 hari. Sisa hari %d tugas diperbarui.\n", diubah);
    }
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

    do {
        tampilkanMenu();
        printf("Pilihan: ");
        scanf("%d", &pilihan);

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
                printf("Terima kasih!\n");
                break;
            default:
                printf("Pilihan tidak tersedia. Silakan pilih 0 sampai 8.\n");
        }
        printf("\n");
    } while (pilihan != 0);

    return 0;
}
