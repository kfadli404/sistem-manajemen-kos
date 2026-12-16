#include "kos.h"

/* mengubah enum Status menjadi teks */
static const char *namaStatus(Status s)
{
    switch (s)
    {
    case BARU:
        return "BARU";
    case DIPROSES:
        return "DIPROSES";
    default:
        return "SELESAI";
    }
}

/* mengecek nomor kamar ada di kamar.txt: 1 = ada, 0 = tidak */
static int kamarAda(int nomor)
{
    Kamar km[MAKS];
    int n = muatData(FILE_KAMAR, km, sizeof(Kamar), MAKS);

    for (int i = 0; i < n; i++)
    {
        if (km[i].nomor == nomor)
            return 1;
    }
    return 0;
}

/* mencari keluhan berdasarkan id, hasilnya pointer (NULL jika tidak ada) */
static Keluhan *cariKeluhan(Keluhan data[], int jumlah, int id)
{
    for (int i = 0; i < jumlah; i++)
    {
        if (data[i].id == id)
            return &data[i];
    }
    return NULL;
}

static void catatKeluhan(void)
{
    bersihkanLayar();

    Keluhan data[MAKS];
    int jumlah = muatData(FILE_KELUHAN, data, sizeof(Keluhan), MAKS);

    if (jumlah >= MAKS)
    {
        printf("Data keluhan penuh!\n");
        return;
    }

    int nomor = inputAngka("Nomor kamar: ");
    if (!kamarAda(nomor))
    {
        printf("Kamar %d tidak ditemukan!\n", nomor);
        return;
    }

    Keluhan *baru = &data[jumlah];
    baru->id = jumlah + 1;
    baru->nomorKamar = nomor;
    inputTeks("Isi keluhan: ", baru->isi, sizeof(baru->isi));
    if (baru->isi[0] == '\0')
    {
        printf("Isi keluhan tidak boleh kosong!\n");
        return;
    }
    baru->status = BARU;

    simpanData(FILE_KELUHAN, data, sizeof(Keluhan), jumlah + 1);
    printf("Keluhan tersimpan dengan ID %d.\n", baru->id);
}

static void lihatKeluhan(void)
{
    bersihkanLayar();

    Keluhan data[MAKS];
    int jumlah = muatData(FILE_KELUHAN, data, sizeof(Keluhan), MAKS);

    if (jumlah == 0)
    {
        printf("Belum ada keluhan.\n");
        return;
    }

    for (int i = 0; i < jumlah; i++)
    {
        printf("%d. Kamar %d | %s | %s\n", data[i].id, data[i].nomorKamar,
               data[i].isi, namaStatus(data[i].status));
    }
}

static void ubahStatus(void)
{
    bersihkanLayar();

    Keluhan data[MAKS];
    int jumlah = muatData(FILE_KELUHAN, data, sizeof(Keluhan), MAKS);

    int id = inputAngka("ID keluhan: ");
    Keluhan *k = cariKeluhan(data, jumlah, id);
    if (k == NULL)
    {
        printf("ID %d tidak ditemukan!\n", id);
        return;
    }

    printf("1. BARU\n2. DIPROSES\n3. SELESAI\n");
    int pilih = inputAngka("Status baru: ");

    switch (pilih)
    {
    case 1:
        k->status = BARU;
        break;
    case 2:
        k->status = DIPROSES;
        break;
    case 3:
        k->status = SELESAI;
        break;
    default:
        printf("Pilihan tidak ada!\n");
        return;
    }

    simpanData(FILE_KELUHAN, data, sizeof(Keluhan), jumlah);
    printf("Status keluhan %d diubah menjadi %s.\n", k->id, namaStatus(k->status));
}

void menuKeluhan(void)
{
    int pilih;

    bersihkanLayar();
    do
    {
        printf("\n=== MENU KELUHAN ===\n");
        printf("1. Catat keluhan\n");
        printf("2. Lihat keluhan\n");
        printf("3. Ubah status\n");
        printf("0. Kembali\n");
        pilih = inputAngka("Pilih: ");

        switch (pilih)
        {
        case 1:
            catatKeluhan();
            break;
        case 2:
            lihatKeluhan();
            break;
        case 3:
            ubahStatus();
            break;
        case 0:
            break;
        default:
            printf("Pilihan tidak ada!\n");
        }
    } while (pilih != 0);
}
