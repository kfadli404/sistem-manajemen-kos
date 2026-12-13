#include <stdlib.h>
#include <string.h>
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

/* mengembalikan jumlah data yang terbaca */
int muatData(const char *file, void *data, size_t ukuran, int maks)
{
    FILE *f = fopen(file, "rb");
    if (f == NULL)
        return 0; /* belum ada data */

    int jumlah = (int)fread(data, ukuran, maks, f);
    fclose(f);
    return jumlah;
}

void simpanData(const char *file, const void *data, size_t ukuran, int jumlah)
{
    FILE *f = fopen(file, "wb");
    if (f == NULL)
    {
        printf("Gagal menyimpan %s\n", file);
        return;
    }
    if (fwrite(data, ukuran, jumlah, f) != (size_t)jumlah)
        printf("Data %s tidak tersimpan lengkap\n", file);
    fclose(f);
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