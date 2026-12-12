#include "kos.h"

#define FILE_LAPORAN "laporan.txt"

/* Rekursif: menjumlahkan total pembayaran data ke-0 sampai ke-(n-1).
   Jumlah denda dikembalikan lewat pointer *denda. */
static long totalPemasukan(const Pembayaran b[], int n, long *denda) {
    if (n == 0) {
        *denda = 0;
        return 0;
    }
    long sisa = totalPemasukan(b, n - 1, denda);
    *denda += b[n - 1].denda;
    return sisa + b[n - 1].total;
}

/* out = stdout (tampil di layar) atau file laporan */
static void tulisPemasukan(FILE *out) {
    Pembayaran b[MAKS];
    long denda;
    int n = muatData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), MAKS);
    long total = totalPemasukan(b, n, &denda);

    fprintf(out, "--- TOTAL PEMASUKAN ---\n");
    if (n == 0) {
        fprintf(out, "Belum ada data pembayaran.\n");
        return;
    }
    fprintf(out, "Pemasukan sewa : Rp %ld\n", total - denda);
    fprintf(out, "Pemasukan denda: Rp %ld\n", denda);
    fprintf(out, "Total pemasukan: Rp %ld\n", total);
}

static void tulisPenunggak(FILE *out) {
    Penghuni p[MAKS];
    int n = muatData(FILE_PENGHUNI, p, sizeof(Penghuni), MAKS);
    int jumlah = 0;

    fprintf(out, "--- DAFTAR PENUNGGAK ---\n");
    for (int i = 0; i < n; i++) {
        if (p[i].status != belumBayar) continue;
        jumlah++;
        fprintf(out, "%d. ID: %d | %s | Kamar: %d | HP: %s\n",
                jumlah, p[i].id, p[i].nama, p[i].nomorKamar, p[i].noHp);
    }
    if (jumlah == 0) fprintf(out, "Tidak ada penunggak.\n");
    else fprintf(out, "Jumlah penunggak: %d orang\n", jumlah);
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
        if (!k[i].terisi) continue;
        terisi++;
        fprintf(out, "Kamar %d | Lantai %d | Harga Rp %d\n",
                k[i].nomor, k[i].lantai, k[i].harga);
    }
    fprintf(out, "Terisi: %d dari %d kamar (%.1f%%)\n",
            terisi, n, terisi * 100.0 / n);
}

static void eksporLaporan(void) {
    bersihkanLayar();

    FILE *f = fopen(FILE_LAPORAN, "w");
    if (f == NULL) {
        printf("Gagal membuat %s\n", FILE_LAPORAN);
        return;
    }
    fprintf(f, "=========== LAPORAN KOS-KOSAN ===========\n\n");
    tulisPemasukan(f);
    fprintf(f, "\n");
    tulisPenunggak(f);
    fprintf(f, "\n");
    tulisKamarTerisi(f);
    fclose(f);
    printf("Laporan berhasil diekspor ke %s\n", FILE_LAPORAN);
}

void menuLaporan(void) {
    int pilih;
    bersihkanLayar();
    do {
        printf("\n=== MENU LAPORAN ===\n");
        printf("1. Total pemasukan\n2. Daftar penunggak\n");
        printf("3. Kamar terisi\n4. Ekspor laporan ke file\n0. Kembali\n");
        pilih = inputAngka("Pilih: ");
        printf("\n");

        if (pilih >= 1 && pilih <= 4) bersihkanLayar();
        switch (pilih) {
            case 1: tulisPemasukan(stdout);   break;
            case 2: tulisPenunggak(stdout);   break;
            case 3: tulisKamarTerisi(stdout); break;
            case 4: eksporLaporan();          break;
            case 0: break;
            default: printf("Pilihan tidak valid!\n");
        }
    } while (pilih != 0);
}
