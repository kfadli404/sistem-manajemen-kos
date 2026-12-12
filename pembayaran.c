#include <stdio.h>
#include <stdlib.h>
#include "kos.h"

#define DENDA_PER_HARI 20000
#define FILE_STRUK "struk_pembayaran.txt"

static int inputRentang(const char *pesan, int min, int maks) {
    int x;
    while (1) {
        x = inputAngka(pesan);
        if (x >= min && x <= maks) return x;
        printf("Harus antara %d dan %d!\n", min, maks);
    }
}

static const char *namaStatus(status s) {
    switch (s) {
        case lunas:      return "LUNAS";
        case belumBayar: return "BELUM BAYAR";
        case dp:         return "DP";
        default:         return "KELUAR";
    }
}

static const char *namaPenghuni(const Penghuni p[], int jumlah, int id) {
    for (int i = 0; i < jumlah; i++) {
        if (p[i].id == id) return p[i].nama;
    }
    return "(tidak dikenal)";
}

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

// Cetak struk ke file teks pakai fprintf. diLunasi = keputusan admin (1 / 0)
static void tulisStruk(int id, const char nama[], int kamar, int bulan, int tahun,
                       const char tgl[], int harga, int denda, int total, int bayar,
                       int kembalian, int diLunasi) {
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

    if (diLunasi) {
        if (bayar >= total) {
            fprintf(f, "Kembalian   : Rp %d\n", kembalian);
        } else {
            fprintf(f, "Catatan     : kurang Rp %d, dinyatakan lunas oleh admin\n", total - bayar);
        }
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

    if (jmlP == 0) {
        printf("Belum ada data penghuni. Tambah penghuni dulu di menu Penghuni.\n");
        return;
    }
    if (jmlB >= MAKS) {
        printf("Data pembayaran sudah penuh!\n");
        return;
    }

    /* ---- 1. cari penghuni (data dari penghuni.c) ---- */
    int idCari = inputAngka("ID Penghuni: ");
    int idxP = -1;

    for (int i = 0; i < jmlP; i++) {
        if (p[i].id == idCari && p[i].status != keluar) {
            idxP = i;
            break;
        }
    }

    if (idxP == -1) {
        printf("Penghuni tidak ditemukan atau sudah keluar.\n");
        return;
    }

    /* ---- 2. cari kamar penghuni (data dari kamar.c) ---- */
    int nomorKamar = p[idxP].nomorKamar;
    int idxK = -1;

    for (int i = 0; i < jmlK; i++) {
        if (k[i].nomor == nomorKamar) {
            idxK = i;
            break;
        }
    }

    if (idxK == -1) {
        printf("Kamar %d belum terdaftar. Tambahkan dulu di menu Kamar.\n", nomorKamar);
        return;
    }

    int hargaKamar = k[idxK].harga;

    printf("\nNama    : %s (ID %d)\n", p[idxP].nama, p[idxP].id);
    printf("Status  : %s\n", namaStatus(p[idxP].status));
    printf("Kamar   : %d\n", nomorKamar);
    printf("Harga   : Rp %d\n\n", hargaKamar);

   
    int bulan = inputRentang("Bulan (1-12): ", 1, 12);
    int tahun = inputRentang("Tahun: ", 2000, 2100);
    char tgl[20];
    inputTeks("Tanggal Bayar: ", tgl, sizeof(tgl));
    int telat = inputAngka("Terlambat (hari): ");
    if (telat < 0) telat = 0;

    int denda = 0, total = 0, kembalian = 0;
    hitungSemua(hargaKamar, telat, 0, &denda, &total, &kembalian);

    printf("\nHarga: Rp %d | Denda: Rp %d | Total tagihan: Rp %d\n",
           hargaKamar, denda, total);

    int bayar = inputAngka("Uang Bayar: Rp ");
    if (bayar <= 0) {
        printf("Uang bayar harus lebih dari 0.\n");
        return;
    }

    hitungSemua(hargaKamar, telat, bayar, &denda, &total, &kembalian);

   
    int diLunasi = 0;
    while (1) {
        printf("\nTagihan Rp %d | Uang diterima Rp %d\n", total, bayar);
        printf("1. LUNAS\n2. MASIH KURANG\n0. Batal\n");
        int pilih = inputAngka("Tentukan status pembayaran: ");

        if (pilih == 0) {
            printf("Pembayaran dibatalkan.\n");
            return;
        }
        if (pilih == 1) {
            diLunasi = 1;
            if (bayar < total) {
                printf("Peringatan: uang kurang Rp %d, tetap dicatat LUNAS sesuai keputusan Anda.\n",
                       total - bayar);
            }
            break;
        }
        if (pilih == 2) {
            if (bayar >= total) {
                printf("Uang sudah mencukupi tagihan, tidak bisa dicatat kurang.\n");
                continue;
            }
            diLunasi = 0;
            break;
        }
        printf("Pilihan tidak ada!\n");
    }

    if (diLunasi) {
        if (bayar > total) printf("Kembalian: Rp %d (LUNAS)\n", kembalian);
        else               printf("Status: LUNAS\n");
    } else {
        printf("Kurang: Rp %d (BELUM LUNAS)\n", total - bayar);
    }

   
    b[jmlB].idPenghuni = p[idxP].id;
    b[jmlB].bulan = bulan;
    b[jmlB].tahun = tahun;
    b[jmlB].total = diLunasi ? total : bayar;
    b[jmlB].denda = diLunasi ? denda : 0;
    jmlB++;
    simpanData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), jmlB);

    /* ---- 6. perbarui penghuni.dat: lunas atau belumBayar ---- */
    p[idxP].status = diLunasi ? lunas : belumBayar;
    simpanData(FILE_PENGHUNI, p, sizeof(Penghuni), jmlP);
    printf("Status penghuni sekarang: %s\n", namaStatus(p[idxP].status));

    /* ---- 7. pastikan kamar.dat menandai kamar ini terisi ---- */
    if (!k[idxK].terisi) {
        k[idxK].terisi = 1;
        simpanData(FILE_KAMAR, k, sizeof(Kamar), jmlK);
    }

    tulisStruk(p[idxP].id, p[idxP].nama, nomorKamar, bulan, tahun,
               tgl, hargaKamar, denda, total, bayar, kembalian, diLunasi);
}

static void lihatData(void) {
    Pembayaran b[MAKS];
    Penghuni p[MAKS];
    int jmlB = muatData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), MAKS);
    int jmlP = muatData(FILE_PENGHUNI, p, sizeof(Penghuni), MAKS);

    printf("\n=== RIWAYAT PEMBAYARAN ===\n");
    if (jmlB == 0) {
        printf("Belum ada data pembayaran.\n");
        return;
    }

    for (int i = 0; i < jmlB; i++) {
        printf("%d. ID: %d (%s) | %02d/%d | Denda: Rp %d | Dibayar: Rp %d\n",
               i + 1, b[i].idPenghuni, namaPenghuni(p, jmlP, b[i].idPenghuni),
               b[i].bulan, b[i].tahun, b[i].denda, b[i].total);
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
        } else if (pilih != 0) {
            printf("Pilihan tidak ada!\n");
        }
    } while (pilih != 0);
}
