#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "kos.h"

void bersihkanLayar(void)
{
#ifdef _WIN32
    int hasil = system("cls");
#else
    int hasil = system("clear");
#endif
    if (hasil != 0)
        printf("Gagal membersihkan layar.\n");
}

static int formatData(size_t ukuran)
{
    if (ukuran == sizeof(Kamar))
        return 1;
    if (ukuran == sizeof(Penghuni))
        return 2;
    if (ukuran == sizeof(Pembayaran))
        return 3;
    if (ukuran == sizeof(Keluhan))
        return 4;
    return 0;
}

static int bacaRecord(const char *baris, void *record, int format)
{
    int hasil;
    char tambahan;

    switch (format)
    {
    case 1:
    {
        Kamar *k = record;
        hasil = sscanf(baris, "%d\t%d\t%d %c",
                       &k->nomor, &k->harga, &k->terisi, &tambahan);
        return hasil == 3;
    }
    case 2:
    {
        Penghuni *p = record;
        int statusValue;
        hasil = sscanf(baris, "%d\t%d\t%49s\t%19s\t%d\t%hd\t%hd\t%hd\t%hd\t%hd\t%hd %c",
                       &p->id, &p->nomorKamar, p->nama, p->noHp, &statusValue,
                       &p->Masuk.tanggal, &p->Masuk.bulan, &p->Masuk.tahun,
                       &p->Berakhir.tanggal, &p->Berakhir.bulan, &p->Berakhir.tahun,
                       &tambahan);
        if (hasil == 11)
            p->status = (status)statusValue;
        return hasil == 11;
    }
    case 3:
    {
        Pembayaran *p = record;
        int statusValue;
        hasil = sscanf(baris, "%d\t%d\t%d\t%d\t%d\t%d %c",
                       &p->idPenghuni, &p->bulan, &p->tahun, &p->total,
                       &p->denda, &statusValue, &tambahan);
        if (hasil == 6)
            p->statusPembayaran = (status)statusValue;
        return hasil == 6;
    }
    case 4:
    {
        Keluhan *k = record;
        int statusValue;
        hasil = sscanf(baris, "%d\t%d\t%d\t%99[^\n] %c",
                       &k->id, &k->nomorKamar, &statusValue, k->isi,
                       &tambahan);
        if (hasil == 4)
            k->status = (Status)statusValue;
        return hasil == 4;
    }
    default:
        return 0;
    }
}

static int simpanDataTeks(const char *file, const void *data, int jumlah, int format)
{
    FILE *f = fopen(file, "w");
    if (f == NULL)
    {
        printf("Gagal menyimpan %s\n", file);
        return 0;
    }

    int berhasil = 1;
    for (int i = 0; i < jumlah && berhasil; i++)
    {
        switch (format)
        {
        case 1:
        {
            const Kamar *k = (const Kamar *)data + i;
            berhasil = fprintf(f, "%d\t%d\t%d\n", k->nomor, k->harga, k->terisi) >= 0;
            break;
        }
        case 2:
        {
            const Penghuni *p = (const Penghuni *)data + i;
            berhasil = fprintf(f, "%d\t%d\t%.*s\t%.*s\t%d\t%hd\t%hd\t%hd\t%hd\t%hd\t%hd\n",
                               p->id, p->nomorKamar, (int)sizeof(p->nama), p->nama,
                               (int)sizeof(p->noHp), p->noHp, (int)p->status,
                               p->Masuk.tanggal, p->Masuk.bulan, p->Masuk.tahun,
                               p->Berakhir.tanggal, p->Berakhir.bulan,
                               p->Berakhir.tahun) >= 0;
            break;
        }
        case 3:
        {
            const Pembayaran *p = (const Pembayaran *)data + i;
            berhasil = fprintf(f, "%d\t%d\t%d\t%d\t%d\t%d\n",
                               p->idPenghuni, p->bulan, p->tahun, p->total,
                               p->denda, (int)p->statusPembayaran) >= 0;
            break;
        }
        case 4:
        {
            const Keluhan *k = (const Keluhan *)data + i;
            berhasil = fprintf(f, "%d\t%d\t%d\t%.*s\n", k->id, k->nomorKamar,
                               (int)k->status, (int)sizeof(k->isi), k->isi) >= 0;
            break;
        }
        }
    }

    if (fclose(f) != 0)
        berhasil = 0;
    if (!berhasil)
        printf("Data %s tidak tersimpan lengkap\n", file);
    return berhasil;
}

static char *namaFileLama(const char *file)
{
    size_t panjang = strlen(file);
    if (panjang < 4 || strcmp(file + panjang - 4, ".txt") != 0)
        return NULL;

    char *lama = malloc(panjang + 1);
    if (lama == NULL)
        return NULL;
    memcpy(lama, file, panjang + 1);
    memcpy(lama + panjang - 3, "dat", 3);
    return lama;
}

/* Memuat file teks, atau memigrasikan file biner .dat lama saat pertama dibaca. */
int muatData(const char *file, void *data, size_t ukuran, int maks)
{
    int format = formatData(ukuran);
    if (format == 0 || maks < 0)
    {
        printf("Format atau kapasitas data tidak valid untuk %s\n", file);
        return 0;
    }

    FILE *f = fopen(file, "r");
    if (f == NULL)
    {
        if (errno != ENOENT)
        {
            printf("Gagal membuka %s\n", file);
            return 0;
        }

        char *lama = namaFileLama(file);
        if (lama == NULL)
            return 0;
        f = fopen(lama, "rb");
        if (f == NULL)
        {
            free(lama);
            if (errno != ENOENT)
                printf("Gagal membuka file lama %s\n", file);
            return 0;
        }

        int jumlah = (int)fread(data, ukuran, maks, f);
        int gagalBaca = ferror(f);
        fclose(f);
        if (gagalBaca)
        {
            printf("Gagal membaca file lama %s\n", lama);
            free(lama);
            return 0;
        }

        simpanDataTeks(file, data, jumlah, format);
        free(lama);
        return jumlah;
    }

    char baris[512];
    int jumlah = 0;
    while (jumlah < maks && fgets(baris, sizeof(baris), f) != NULL)
    {
        size_t panjang = strlen(baris);
        if (panjang > 0 && baris[panjang - 1] == '\n')
            baris[--panjang] = '\0';
        if (panjang > 0 && baris[panjang - 1] == '\r')
            baris[--panjang] = '\0';

        if (!bacaRecord(baris, (char *)data + (size_t)jumlah * ukuran, format))
        {
            printf("Format data tidak valid di %s, baris %d\n", file, jumlah + 1);
            fclose(f);
            return 0;
        }
        jumlah++;
    }

    if (ferror(f))
    {
        printf("Gagal membaca %s\n", file);
        fclose(f);
        return 0;
    }

    if (jumlah == maks && fgets(baris, sizeof(baris), f) != NULL)
        printf("Peringatan: %s berisi lebih dari %d data; data tambahan diabaikan.\n", file, maks);

    fclose(f);
    return jumlah;
}

void simpanData(const char *file, const void *data, size_t ukuran, int jumlah)
{
    int format = formatData(ukuran);
    if (format == 0 || jumlah < 0)
    {
        printf("Format atau jumlah data tidak valid untuk %s\n", file);
        return;
    }
    simpanDataTeks(file, data, jumlah, format);
}

void inputTeks(const char *pesan, char *hasil, int ukuran)
{
    printf("%s", pesan);
    if (fgets(hasil, ukuran, stdin) == NULL)
        exit(0);

    if (strchr(hasil, '\n') == NULL)
    {
        int c; /* buang sisa input yang kepanjangan */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    hasil[strcspn(hasil, "\n")] = '\0';
}

int inputAngka(const char *pesan)
{
    char baris[100];
    int angka;

    while (1)
    {
        inputTeks(pesan, baris, sizeof(baris));
        if (sscanf(baris, "%d", &angka) == 1)
            return angka;
        printf("Harus berupa angka!\n");
    }
}