#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "kos.h"

#define DENDA_PER_HARI 20000
#define FILE_STRUK "struk_pembayaran.txt"

static const char *namaStatus(status s)
{
    switch (s)
    {
    case lunas:
        return "LUNAS";
    case belumBayar:
        return "BELUM BAYAR";
    case dp:
        return "DP";
    default:
        return "KELUAR";
    }
}

static const char *namaPenghuni(const Penghuni p[], int jumlah, int id)
{
    for (int i = 0; i < jumlah; i++)
    {
        if (p[i].id == id)
            return p[i].nama;
    }
    return "(tidak dikenal)";
}

static long totalDibayar(const Pembayaran b[], int jumlah, int idPenghuni, int bulan, int tahun)
{
    long total = 0;
    for (int i = 0; i < jumlah; i++)
    {
        if (b[i].idPenghuni == idPenghuni &&
            b[i].bulan == bulan && b[i].tahun == tahun)
        {
            total += b[i].total;
        }
    }
    return total;
}

static void hitungSemua(int harga, int telat, int bayar, int *denda, int *total, int *kembalian)
{
    if (telat > 0)
    {
        *denda = telat * DENDA_PER_HARI;
    }
    else
    {
        *denda = 0;
    }

    *total = harga + *denda;

    if (bayar >= *total)
    {
        *kembalian = bayar - *total;
    }
    else
    {
        *kembalian = 0;
    }
}

static void tulisStruk(int id, const char nama[], int kamar, int harga, int denda, int total, int bayar,
                       int kembalian, status statusBayar, int sisaSebelum)
{
    FILE *f = fopen(FILE_STRUK, "a");
    if (f == NULL)
    {
        printf("Gagal membuka file struk.\n");
        return;
    }

    fprintf(f, "=== STRUK PEMBAYARAN KOS ===\n");
    fprintf(f, "ID Penghuni : %d\n", id);
    fprintf(f, "Nama        : %s\n", nama);
    fprintf(f, "No. Kamar   : %d\n", kamar);
    fprintf(f, "Harga Kamar : Rp %d\n", harga);
    fprintf(f, "Denda       : Rp %d\n", denda);
    fprintf(f, "Total       : Rp %d\n", total);
    fprintf(f, "Uang Bayar  : Rp %d\n", bayar);

    if (statusBayar == lunas)
    {
        if (kembalian > 0)
        {
            fprintf(f, "Kembalian   : Rp %d\n", kembalian);
        }
        fprintf(f, "Status      : LUNAS\n");
    }
    else
    {
        int kurang = sisaSebelum - bayar;
        if (kurang < 0)
            kurang = 0;
        fprintf(f, "Kurang      : Rp %d\n", kurang);
        fprintf(f, "Status      : %s\n", namaStatus(statusBayar));
    }
    fprintf(f, "============================\n\n");

    fclose(f);
}

static void bayarKos(void)
{
    Penghuni p[MAKS];
    Kamar k[MAKS];
    Pembayaran b[MAKS];

    int jmlP = muatData(FILE_PENGHUNI, p, sizeof(Penghuni), MAKS);
    int jmlK = muatData(FILE_KAMAR, k, sizeof(Kamar), MAKS);
    int jmlB = muatData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), MAKS);

    if (jmlP == 0)
    {
        printf("Belum ada data penghuni. Tambah penghuni dulu di menu Penghuni.\n");
        return;
    }
    if (jmlB >= MAKS)
    {
        printf("Data pembayaran sudah penuh!\n");
        return;
    }

    int idCari = inputAngka("ID Penghuni: ");
    int idxP = -1;

    for (int i = 0; i < jmlP; i++)
    {
        if (p[i].id == idCari && p[i].status != keluar)
        {
            idxP = i;
            break;
        }
    }

    if (idxP == -1)
    {
        printf("Penghuni tidak ditemukan atau sudah keluar.\n");
        return;
    }

    int nomorKamar = p[idxP].nomorKamar;
    int idxK = -1;

    for (int i = 0; i < jmlK; i++)
    {
        if (k[i].nomor == nomorKamar)
        {
            idxK = i;
            break;
        }
    }

    if (idxK == -1)
    {
        printf("Kamar %d belum terdaftar. Tambahkan dulu di menu Kamar.\n", nomorKamar);
        return;
    }

    int hargaKamar = k[idxK].harga;

    printf("\nNama    : %s (ID %d)\n", p[idxP].nama, p[idxP].id);
    printf("Status  : %s\n", namaStatus(p[idxP].status));
    printf("Kamar   : %d\n", nomorKamar);
    printf("Harga   : Rp %d\n\n", hargaKamar);

    if (p[idxP].status == lunas)
    {
        printf("Penghuni ini sudah LUNAS. Tidak ada tagihan yang perlu dibayar.\n");
        return;
    }

    int telat = inputAngka("Terlambat (hari): ");
    if (telat < 0)
        telat = 0;

    time_t sekarang = time(NULL);
    struct tm *waktu = localtime(&sekarang);
    if (waktu == NULL)
    {
        printf("Gagal membaca tanggal saat ini.\n");
        return;
    }
    int bulan = waktu->tm_mon + 1;
    int tahun = waktu->tm_year + 1900;

    int denda = 0, total = 0, kembalian = 0;
    hitungSemua(hargaKamar, telat, 0, &denda, &total, &kembalian);

    long sudahDibayar = p[idxP].status == dp
                            ? totalDibayar(b, jmlB, p[idxP].id, bulan, tahun)
                            : 0;
    if (sudahDibayar < 0)
        sudahDibayar = 0;
    long sisaLong = (long)total - sudahDibayar;
    int sisaSebelum = sisaLong > 0 ? (int)sisaLong : 0;

    printf("\nHarga: Rp %d | Denda: Rp %d | Total tagihan: Rp %d\n",
           hargaKamar, denda, total);
    printf("Total pembayaran/DP sebelumnya: Rp %ld\n", sudahDibayar);

    if (sisaSebelum == 0)
    {
        printf("Tagihan sudah lunas.\n");
        p[idxP].status = lunas;
        simpanData(FILE_PENGHUNI, p, sizeof(Penghuni), jmlP);
        return;
    }

    printf("Sisa tagihan setelah DP/pembayaran sebelumnya: Rp %d\n", sisaSebelum);

    int bayar = inputAngka("Uang Bayar: Rp ");
    if (bayar <= 0)
    {
        printf("Uang bayar harus lebih dari 0.\n");
        return;
    }

    status statusBayar = bayar >= sisaSebelum ? lunas : belumBayar;
    kembalian = bayar > sisaSebelum ? bayar - sisaSebelum : 0;
    printf("\nSisa tagihan Rp %d | Pembayaran tambahan Rp %d\n", sisaSebelum, bayar);

    if (statusBayar == lunas)
    {
        if (kembalian > 0)
            printf("Kembalian: Rp %d (LUNAS)\n", kembalian);
        else
            printf("Status: LUNAS\n");
    }
    else
    {
        statusBayar = dp;
        printf("Kurang: Rp %d (DP)\n", sisaSebelum - bayar);
    }

    b[jmlB].idPenghuni = p[idxP].id;
    b[jmlB].bulan = bulan;
    b[jmlB].tahun = tahun;
    b[jmlB].total = bayar > sisaSebelum ? sisaSebelum : bayar;
    b[jmlB].denda = statusBayar == lunas ? denda : 0;
    b[jmlB].statusPembayaran = statusBayar;
    jmlB++;
    simpanData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), jmlB);

    p[idxP].status = statusBayar;
    simpanData(FILE_PENGHUNI, p, sizeof(Penghuni), jmlP);
    printf("Status penghuni sekarang: %s\n", namaStatus(p[idxP].status));

    if (!k[idxK].terisi)
    {
        k[idxK].terisi = 1;
        simpanData(FILE_KAMAR, k, sizeof(Kamar), jmlK);
    }

    tulisStruk(p[idxP].id, p[idxP].nama, nomorKamar, hargaKamar, denda, total,
               bayar, kembalian, statusBayar, sisaSebelum);
}

static void lihatData(void)
{
    Pembayaran b[MAKS];
    Penghuni p[MAKS];
    int jmlB = muatData(FILE_PEMBAYARAN, b, sizeof(Pembayaran), MAKS);
    int jmlP = muatData(FILE_PENGHUNI, p, sizeof(Penghuni), MAKS);

    printf("\n=== RIWAYAT PEMBAYARAN ===\n");
    if (jmlB == 0)
    {
        printf("Belum ada data pembayaran.\n");
        return;
    }

    for (int i = 0; i < jmlB; i++)
    {
        status statusRiwayat = b[i].statusPembayaran;
        printf("%d. ID: %d (%s) | Status: %s | Denda: Rp %d | Dibayar: Rp %d\n",
               i + 1, b[i].idPenghuni, namaPenghuni(p, jmlP, b[i].idPenghuni),
               namaStatus(statusRiwayat),
               b[i].denda, b[i].total);
    }
}

static void ubahStatusPenghuni(void)
{
    Penghuni p[MAKS];
    int jumlah = muatData(FILE_PENGHUNI, p, sizeof(Penghuni), MAKS);

    if (jumlah == 0)
    {
        printf("Belum ada data penghuni.\n");
        return;
    }

    int idCari = inputAngka("ID Penghuni: ");
    int idx = -1;
    for (int i = 0; i < jumlah; i++)
    {
        if (p[i].id == idCari)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1 || p[idx].status == keluar)
    {
        printf("Penghuni tidak ditemukan atau sudah keluar.\n");
        return;
    }

    printf("Nama           : %s\n", p[idx].nama);
    printf("Status sekarang: %s\n", namaStatus(p[idx].status));
    printf("1. Lunas\n");
    printf("2. Belum bayar\n");
    printf("0. Batal\n");
    int pilih = inputAngka("Ubah status menjadi: ");

    if (pilih == 0)
        return;
    if (pilih != 1 && pilih != 2)
    {
        printf("Pilihan tidak valid.\n");
        return;
    }

    status statusBaru = pilih == 1 ? lunas : belumBayar;
    if (p[idx].status == statusBaru)
    {
        printf("Status penghuni sudah %s.\n", namaStatus(statusBaru));
        return;
    }

    p[idx].status = statusBaru;
    simpanData(FILE_PENGHUNI, p, sizeof(Penghuni), jumlah);
    printf("Status %s berhasil diubah menjadi %s.\n",
           p[idx].nama, namaStatus(statusBaru));
    printf("Perubahan tersimpan dan akan tampil pada menu Penghuni.\n");
}

void menuPembayaran(void)
{
    int pilih;
    do
    {
        printf("\n=== MENU PEMBAYARAN (ADMIN) ===\n");
        printf("1. Bayar Tagihan\n");
        printf("2. Lihat Riwayat\n");
        printf("3. Ubah Status Penghuni\n");
        printf("0. Kembali\n");
        pilih = inputAngka("Pilih: ");

        if (pilih == 1)
        {
            bayarKos();
        }
        else if (pilih == 2)
        {
            lihatData();
        }
        else if (pilih == 3)
        {
            ubahStatusPenghuni();
        }
        else if (pilih != 0)
        {
            printf("Pilihan tidak ada!\n");
        }
    } while (pilih != 0);
}
