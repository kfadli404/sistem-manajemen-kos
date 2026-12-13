#ifndef KOS_H
#define KOS_H

#include <stdio.h>

#define MAKS 100
#define FILE_KAMAR "kamar.dat"
#define FILE_PENGHUNI "penghuni.dat"
#define FILE_PEMBAYARAN "pembayaran.dat"
#define FILE_KELUHAN "keluhan.dat"

typedef struct
{
    int nomor, lantai, harga, terisi;
} Kamar;

// punya jendra

// ini untuk status di struct penghuni
typedef enum
{
    keluar = 0,
    lunas,
    belumBayar,
    dp
} status;

// ini untuk status check in sama check out
typedef struct
{
    short tanggal, bulan, tahun;
} kapanNgekos;

// buat isi penghuninya
typedef struct
{
    int id;
    int nomorKamar;
    char nama[50], noHp[20];
    status status;
    kapanNgekos Masuk, Berakhir;
} Penghuni;

// batas punya jendra

typedef struct
{
    int idPenghuni, bulan, tahun, total, denda;
    status statusPembayaran;
} Pembayaran;

typedef enum
{
    BARU,
    DIPROSES,
    SELESAI
} Status;

typedef struct
{
    int id, nomorKamar;
    char isi[100];
    Status status;
} Keluhan;

/* utils.c */
void bersihkanLayar(void);
int muatData(const char *file, void *data, size_t ukuran, int maks);
void simpanData(const char *file, const void *data, size_t ukuran, int jumlah);
int inputAngka(const char *pesan);
void inputTeks(const char *pesan, char *hasil, int ukuran);

/* satu menu untuk tiap orang */
void menuKamar(void);
void menuPenghuni(void);
void menuPembayaran(void);
void menuKeluhan(void);
void menuPencarian(void);
void menuLaporan(void);

#endif
