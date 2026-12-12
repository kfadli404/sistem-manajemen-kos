/* Nama: Martin
   File: laporan.c
   Fitur: total pemasukan, daftar pembayaran, daftar penunggak, kamar terisi, ekspor laporan
   Materi: rekursif (total pemasukan), operator, pointer, file teks (fprintf) */
#include "kos.h"

#define FILE_LAPORAN "laporan.txt"

/* ---------- 1. REKURSIF ---------- */

/* Menjumlahkan kolom total (uang yang dibayar) dari n data pembayaran.
   Berhenti kalau n == 0. Kalau belum, ambil data ke-n lalu
   tambahkan dengan jumlah (n-1) data sebelumnya. */
static long jumlahTotal(const Pembayaran b[], int n) {
    if (n == 0) return 0;
    return b[n - 1].total + jumlahTotal(b, n - 1);
}

/* Sama seperti di atas, tapi menjumlahkan kolom denda. */
static long jumlahDenda(const Pembayaran b[], int n) {
    if (n == 0) return 0;
    return b[n - 1].denda + jumlahDenda(b, n - 1);
}

/* ---------- 2. POINTER ---------- */

/* Mengisi tiga hasil sekaligus lewat pointer (return hanya bisa satu nilai).
   total sudah gabungan sewa + denda, jadi sewa = total - denda. */
static void hitungPemasukan(const Pembayaran b[], int n,
                            long *sewa, long *denda, long *total) {
    *total = jumlahTotal(b, n);
    *denda = jumlahDenda(b, n);
    *sewa  = *total - *denda;
}

/* Mencari nama penghuni berdasarkan id. */
static const char *cariNama(const Penghuni p[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (p[i].id == id) return p[i].nama;
    }
    return "(tidak diketahui)";
}

/* ---------- 3. FUNGSI LAPORAN ----------
   out = stdout  -> tampil di layar
   out = file    -> masuk ke laporan.txt */

static void tulisPemasukan(FILE *out) {
    Pembayaran b[MAKS];
    int n = muatData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), MAKS);
    long sewa, denda, total;

    fprintf(out, "--- TOTAL PEMASUKAN ---\n");
    if (n == 0) {
        fprintf(out, "Belum ada data pembayaran.\n");
        return;
    }

    hitungPemasukan(b, n, &sewa, &denda, &total);
    fprintf(out, "Pemasukan sewa : Rp %ld\n", sewa);
    fprintf(out, "Pemasukan denda: Rp %ld\n", denda);
    fprintf(out, "Total pemasukan: Rp %ld\n", total);
}

static void tulisPembayaran(FILE *out) {
    Pembayaran b[MAKS];
    Penghuni p[MAKS];
    int nb = muatData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), MAKS);
    int np = muatData(FILE_PENGHUNI, p, sizeof(Penghuni), MAKS);

    fprintf(out, "--- DAFTAR PEMBAYARAN ---\n");
    if (nb == 0) {
        fprintf(out, "Belum ada data pembayaran.\n");
        return;
    }

    for (int i = 0; i < nb; i++) {
        fprintf(out, "%d. %s | Periode: %02d/%d | Denda: Rp %d | Dibayar: Rp %d\n",
                i + 1, cariNama(p, np, b[i].idPenghuni),
                b[i].bulan, b[i].tahun, b[i].denda, b[i].total);
    }
    fprintf(out, "Jumlah pembayaran: %d\n", nb);
}

/* Penunggak = penghuni berstatus belumBayar */
static void tulisPenunggak(FILE *out) {
    Penghuni p[MAKS];
    int n = muatData(FILE_PENGHUNI, p, sizeof(Penghuni), MAKS);
    int jumlah = 0;

    fprintf(out, "--- DAFTAR PENUNGGAK ---\n");
    for (int i = 0; i < n; i++) {
        if (p[i].status == belumBayar) {
            jumlah++;
            fprintf(out, "%d. %s | Kamar: %d | HP: %s\n",
                    jumlah, p[i].nama, p[i].nomorKamar, p[i].noHp);
        }
    }

    if (jumlah == 0) fprintf(out, "Tidak ada penunggak.\n");
    else             fprintf(out, "Jumlah penunggak: %d orang\n", jumlah);
}

static void tulisKamarTerisi(FILE *out) {
    Kamar k[MAKS];
    int n = muatData(FILE_KAMAR, k, sizeof(Kamar), MAKS);
    int terisi = 0;

    fprintf(out, "--- KAMAR TERISI ---\n");
    if (n == 0) {
        fprintf(out, "Belum ada data kamar.\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        if (k[i].terisi == 1) {
            terisi++;
            fprintf(out, "Kamar %d | Lantai %d | Harga Rp %d\n",
                    k[i].nomor, k[i].lantai, k[i].harga);
        }
    }

    /* 100.0 (berkoma) supaya hasil bagi tidak dibulatkan */
    fprintf(out, "Terisi: %d dari %d kamar (%.1f%%)\n",
            terisi, n, terisi * 100.0 / n);
}

/* ---------- 4. EKSPOR KE FILE ---------- */

static void eksporLaporan(void) {
    FILE *f = fopen(FILE_LAPORAN, "w");
    if (f == NULL) {
        printf("Gagal membuat %s\n", FILE_LAPORAN);
        return;
    }

    fprintf(f, "=========== LAPORAN KOS-KOSAN ===========\n\n");
    tulisPemasukan(f);
    fprintf(f, "\n");
    tulisPembayaran(f);
    fprintf(f, "\n");
    tulisPenunggak(f);
    fprintf(f, "\n");
    tulisKamarTerisi(f);

    fclose(f);
    printf("Laporan berhasil diekspor ke %s\n", FILE_LAPORAN);
}

/* ---------- 5. MENU ---------- */

void menuLaporan(void) {
    int pilih;
    do {
        printf("\n=== MENU LAPORAN ===\n");
        printf("1. Total pemasukan\n");
        printf("2. Daftar pembayaran\n");
        printf("3. Daftar penunggak\n");
        printf("4. Kamar terisi\n");
        printf("5. Ekspor laporan ke file\n");
        printf("0. Kembali\n");
        pilih = inputAngka("Pilih: ");
        printf("\n");

        switch (pilih) {
            case 1: tulisPemasukan(stdout);   break;
            case 2: tulisPembayaran(stdout);  break;
            case 3: tulisPenunggak(stdout);   break;
            case 4: tulisKamarTerisi(stdout); break;
            case 5: eksporLaporan();          break;
            case 0: break;
            default: printf("Pilihan tidak valid!\n");
        }
    } while (pilih != 0);
}
