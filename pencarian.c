#include <string.h>
#include "kos.h"

/* Pointer (swap): menukar dua data Penghuni langsung di memori */
static void tukar(Penghuni *a, Penghuni *b)
{
    Penghuni temp = *a;
    *a = *b;
    *b = temp;
}

/* Bubble sort (nested loop): mode 1 = urut ID, mode 2 = urut Nama */
static void urutkanPenghuni(Penghuni daftar[], int jumlah, int mode)
{
    for (int i = 0; i < jumlah - 1; i++)
    {
        for (int j = 0; j < jumlah - 1 - i; j++)
        {
            int perluTukar = (mode == 1)
                                 ? (daftar[j].id > daftar[j + 1].id)
                                 : (strcmp(daftar[j].nama, daftar[j + 1].nama) > 0);

            if (perluTukar)
            {
                tukar(&daftar[j], &daftar[j + 1]);
            }
        }
    }
}

/* Rekursif (binary search by ID): mengembalikan indeks, atau -1 jika tidak ada */
static int cariBinaryId(const Penghuni daftar[], int kiri, int kanan, int targetId)
{
    if (kiri > kanan)
        return -1;

    int tengah = kiri + (kanan - kiri) / 2;
    if (daftar[tengah].id == targetId)
        return tengah;

    if (targetId < daftar[tengah].id)
        return cariBinaryId(daftar, kiri, tengah - 1, targetId);
    return cariBinaryId(daftar, tengah + 1, kanan, targetId);
}

static void cetakPenghuni(const Penghuni *p)
{
    const char *status;
    switch (p->status)
    {
    case lunas:
        status = "Lunas";
        break;
    case belumBayar:
        status = "Belum Bayar";
        break;
    case dp:
        status = "DP";
        break;
    case keluar:
    default:
        status = "Keluar";
        break;
    }

    printf("ID: %d | Nama: %s | Kamar: %d | HP: %s | Status: %s\n",
           p->id, p->nama, p->nomorKamar, p->noHp, status);
}

void menuPencarian(void)
{
    Penghuni daftar[MAKS];
    int pilih;

    bersihkanLayar();
    do
    {
        printf("\n--- PENCARIAN & URUTKAN PENGHUNI ---\n");
        printf("1. Cari by ID\n2. Cari by Nama\n3. Urutkan by ID\n4. Urutkan by Nama\n0. Kembali\n");
        pilih = inputAngka("Pilih: ");
        if (pilih == 0)
            break;

        if (pilih < 1 || pilih > 4)
        {
            printf("Pilihan tidak ada!\n");
            continue;
        }

        bersihkanLayar();
        int jumlah = muatData(FILE_PENGHUNI, daftar, sizeof(Penghuni), MAKS);
        if (jumlah == 0)
        {
            printf("Data penghuni kosong!\n");
            continue;
        }

        if (pilih == 1)
        {
            int id = inputAngka("Masukkan ID: ");
            urutkanPenghuni(daftar, jumlah, 1); /* Wajib urut sebelum binary search */
            int idx = cariBinaryId(daftar, 0, jumlah - 1, id);
            if (idx != -1)
                cetakPenghuni(&daftar[idx]);
            else
                printf("ID %d tidak ditemukan!\n", id);
        }
        else if (pilih == 2)
        {
            char cari[50];
            int ketemu = 0;
            inputTeks("Masukkan Nama: ", cari, sizeof(cari));
            for (int i = 0; i < jumlah; i++)
            {
                if (strstr(daftar[i].nama, cari) != NULL)
                {
                    cetakPenghuni(&daftar[i]);
                    ketemu = 1;
                }
            }
            if (!ketemu)
                printf("Nama \"%s\" tidak ditemukan!\n", cari);
        }
        else if (pilih == 3 || pilih == 4)
        {
            urutkanPenghuni(daftar, jumlah, pilih == 3 ? 1 : 2);
            for (int i = 0; i < jumlah; i++)
                cetakPenghuni(&daftar[i]);
        }
    } while (pilih != 0);
}
