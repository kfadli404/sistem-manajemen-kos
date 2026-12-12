#include <stdio.h>
#include <stdlib.h>
#include "kos.h"

#define DENDA_PER_HARI 20000
#define FILE_STRUK "struk_pembayaran.txt"

// Hitung denda, total, dan kembalian lewat pointer (*)
static void hitungSemua(int harga, int telat, int bayar, int *denda, int *total, int *kembalian) {
    if (telat > 0) {
        *denda = telat * DENDA_PER_HARI;
    } else {
        *denda = 0;
    }

    *total = harga + *denda;

    if (bayar >= *total) {
        *kembalian = bayar - *total;
    } else {
        *kembalian = 0;
    }
}

// Cetak struk ke file teks pakai fprintf
static void tulisStruk(int id, char nama[], int kamar, int bulan, int tahun,
                       char tgl[], int harga, int denda, int total, int bayar, int kembalian) {
    FILE *f = fopen(FILE_STRUK, "a");
    if (f == NULL) {
        printf("Gagal membuka file struk.\n");
        return;
    }

    fprintf(f, "=== STRUK PEMBAYARAN KOS ===\n");
    fprintf(f, "ID Penghuni : %d\n", id);
    fprintf(f, "Nama        : %s\n", nama);
    fprintf(f, "No. Kamar   : %d\n", kamar);
    fprintf(f, "Periode     : %02d/%d\n", bulan, tahun);
    fprintf(f, "Tgl Bayar   : %s\n", tgl);
    fprintf(f, "Harga Kamar : Rp %d\n", harga);
    fprintf(f, "Denda       : Rp %d\n", denda);
    fprintf(f, "Total       : Rp %d\n", total);
    fprintf(f, "Uang Bayar  : Rp %d\n", bayar);

    if (bayar >= total) {
        fprintf(f, "Kembalian   : Rp %d\n", kembalian);
        fprintf(f, "Status      : LUNAS\n");
    } else {
        fprintf(f, "Kurang      : Rp %d\n", total - bayar);
        fprintf(f, "Status      : BELUM LUNAS\n");
    }
    fprintf(f, "============================\n\n");

    fclose(f);
    printf("Struk tersimpan ke %s\n", FILE_STRUK);
}

static void bayarKos(void) {
    Penghuni p[MAKS];
    Kamar k[MAKS];
    Pembayaran b[MAKS];

    int jmlP = muatData(FILE_PENGHUNI, p, sizeof(Penghuni), MAKS);
    int jmlK = muatData(FILE_KAMAR, k, sizeof(Kamar), MAKS);
    int jmlB = muatData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), MAKS);

    int idCari = inputAngka("ID Penghuni: ");
    int idxP = -1;

    for (int i = 0; i < jmlP; i++) {
        if (p[i].id == idCari &&
            (p[i].status == aktif || p[i].status == nunggak || p[i].status == dp)) {
            idxP = i;
            break;
        }
    }

    if (idxP == -1) {
        printf("Penghuni tidak ditemukan atau tidak aktif.\n");
        return;
    }

    int nomorKamar = p[idxP].nomorKamar;
    int hargaKamar = -1;

    for (int i = 0; i < jmlK; i++) {
        if (k[i].nomor == nomorKamar) {
            hargaKamar = k[i].harga;
            break;
        }
    }

    if (hargaKamar == -1) {
        printf("Data kamar %d tidak ditemukan.\n", nomorKamar);
        return;
    }

    int bulan = inputAngka("Bulan (1-12): ");
    if (bulan < 1 || bulan > 12) {
        printf("Bulan tidak valid.\n");
        return;
    }
    int tahun = inputAngka("Tahun: ");
    char tgl[20];
    inputTeks("Tanggal Bayar: ", tgl, sizeof(tgl));
    int telat = inputAngka("Terlambat (hari): ");
    if (telat < 0) telat = 0;

    int denda = 0, total = 0, kembalian = 0;
    hitungSemua(hargaKamar, telat, 0, &denda, &total, &kembalian);

    printf("Nama: %s | Kamar: %d | Harga: Rp %d | Denda: Rp %d | Total: Rp %d\n",
           p[idxP].nama, nomorKamar, hargaKamar, denda, total);

    int bayar = inputAngka("Uang Bayar: Rp ");
    if (bayar < 0) {
        printf("Uang bayar tidak boleh minus.\n");
        return;
    }

    hitungSemua(hargaKamar, telat, bayar, &denda, &total, &kembalian);

    if (bayar >= total) {
        printf("Kembalian: Rp %d (LUNAS)\n", kembalian);
    } else {
        printf("Kurang: Rp %d (BELUM LUNAS)\n", total - bayar);
    }

    if (jmlB < MAKS) {
        b[jmlB].idPenghuni = p[idxP].id;
        b[jmlB].bulan = bulan;
        b[jmlB].tahun = tahun;
        b[jmlB].total = (bayar >= total) ? total : bayar;
        b[jmlB].denda = (bayar >= total) ? denda : 0;
        jmlB++;
        simpanData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), jmlB);
    }

    p[idxP].status = (bayar >= total) ? aktif : nunggak;
    simpanData(FILE_PENGHUNI, p, sizeof(Penghuni), jmlP);

    tulisStruk(p[idxP].id, p[idxP].nama, nomorKamar, bulan, tahun,
               tgl, hargaKamar, denda, total, bayar, kembalian);
}

static void lihatData(void) {
    Pembayaran b[MAKS];
    int jmlB = muatData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), MAKS);

    printf("\n=== RIWAYAT PEMBAYARAN ===\n");
    if (jmlB == 0) {
        printf("Belum ada data pembayaran.\n");
        return;
    }

    for (int i = 0; i < jmlB; i++) {
        printf("%d. ID: %d | %02d/%d | Denda: Rp %d | Total: Rp %d\n",
               i + 1, b[i].idPenghuni, b[i].bulan, b[i].tahun, b[i].denda, b[i].total);
    }
}

void menuPembayaran(void) {
    int pilih;
    do {
        printf("\n=== MENU PEMBAYARAN ===\n");
        printf("1. Bayar Tagihan\n");
        printf("2. Lihat Riwayat\n");
        printf("0. Kembali\n");
        pilih = inputAngka("Pilih: ");

        if (pilih == 1) {
            bayarKos();
        } else if (pilih == 2) {
            lihatData();
        }
    } while (pilih != 0);
}
