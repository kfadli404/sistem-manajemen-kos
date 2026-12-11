#include <string.h>
#include "kos.h"

/* ---------- fungsi bantu (hanya berlaku di file ini) ---------- */

/* mengubah enum Status menjadi teks */
static const char *namaStatus(Status s) {
    switch (s) {
        case BARU:     return "BARU";
        case DIPROSES: return "DIPROSES";
        case SELESAI:  return "SELESAI";
        default:       return "?";
    }
}

/* mengecek nomor kamar ada di kamar.dat: 1 = ada, 0 = tidak */
static int kamarAda(int nomor) {
    Kamar km[MAKS];
    int n = muatData(FILE_KAMAR, km, sizeof(Kamar), MAKS);

    for (int i = 0; i < n; i++) {
        if (km[i].nomor == nomor) return 1;
    }
    return 0;
}

/* mencari keluhan berdasarkan id, mengembalikan pointer (NULL jika tidak ada) */
static Keluhan *cariKeluhan(Keluhan data[], int jumlah, int id) {
    for (int i = 0; i < jumlah; i++) {
        if (data[i].id == id) return &data[i];
    }
    return NULL;
}

/* mengubah status lewat pointer */
static void setStatus(Keluhan *k, Status baru) {
    k->status = baru;
}

/* mencetak satu baris keluhan (pointer const: hanya dibaca) */
static void cetakBaris(const Keluhan *k) {
    printf("| %-3d | %-6d | %-45.45s | %-8s |\n",
           k->id, k->nomorKamar, k->isi, namaStatus(k->status));
}

static void cetakGaris(void) {
    printf("+-----+--------+-----------------------------------------------+----------+\n");
}

static void cetakJudul(void) {
    cetakGaris();
    printf("| ID  | Kamar  | Keluhan                                       | Status   |\n");
    cetakGaris();
}

/* ---------- fitur ---------- */

static void catatKeluhan(void) {
    Keluhan data[MAKS];
    int jumlah = muatData(FILE_KELUHAN, data, sizeof(Keluhan), MAKS);

    if (jumlah >= MAKS) {
        printf("Data keluhan penuh!\n");
        return;
    }

    printf("\n--- Catat Keluhan Baru ---\n");
    int nomor = inputAngka("Nomor kamar: ");
    if (!kamarAda(nomor)) {
        printf("Kamar %d tidak ditemukan. Tambah kamar dulu di menu Kamar.\n", nomor);
        return;
    }

    Keluhan baru;
    int idTerbesar = 0;
    for (int i = 0; i < jumlah; i++) {
        if (data[i].id > idTerbesar) idTerbesar = data[i].id;
    }

    baru.id = idTerbesar + 1;
    baru.nomorKamar = nomor;
    inputTeks("Isi keluhan: ", baru.isi, sizeof(baru.isi));
    if (strlen(baru.isi) == 0) {
        printf("Isi keluhan tidak boleh kosong!\n");
        return;
    }
    baru.status = BARU;

    data[jumlah] = baru;
    simpanData(FILE_KELUHAN, data, sizeof(Keluhan), jumlah + 1);
    printf("Keluhan tersimpan dengan ID %d (status BARU).\n", baru.id);
}

/* filter: -1 = semua status, selain itu hanya status tersebut */
static void tampilkanKeluhan(int filter) {
    Keluhan data[MAKS];
    int jumlah = muatData(FILE_KELUHAN, data, sizeof(Keluhan), MAKS);
    int tampil = 0;

    if (jumlah == 0) {
        printf("Belum ada keluhan.\n");
        return;
    }

    cetakJudul();
    for (int i = 0; i < jumlah; i++) {
        if (filter == -1 || (int)data[i].status == filter) {
            cetakBaris(&data[i]);
            tampil++;
        }
    }
    cetakGaris();

    if (tampil == 0) printf("Tidak ada keluhan dengan status tersebut.\n");
    else             printf("Total ditampilkan: %d keluhan\n", tampil);
}

static void lihatPerStatus(void) {
    printf("\n1. BARU\n2. DIPROSES\n3. SELESAI\n");
    int p = inputAngka("Pilih status: ");

    switch (p) {
        case 1: tampilkanKeluhan(BARU);     break;
        case 2: tampilkanKeluhan(DIPROSES); break;
        case 3: tampilkanKeluhan(SELESAI);  break;
        default: printf("Pilihan tidak ada!\n");
    }
}

static void ubahStatusKeluhan(void) {
    Keluhan data[MAKS];
    int jumlah = muatData(FILE_KELUHAN, data, sizeof(Keluhan), MAKS);

    if (jumlah == 0) {
        printf("Belum ada keluhan.\n");
        return;
    }

    tampilkanKeluhan(-1);
    int id = inputAngka("Masukkan ID keluhan (0 = batal): ");
    if (id == 0) return;

    Keluhan *k = cariKeluhan(data, jumlah, id);
    if (k == NULL) {
        printf("Keluhan dengan ID %d tidak ditemukan.\n", id);
        return;
    }

    printf("Status sekarang: %s\n", namaStatus(k->status));
    printf("1. BARU\n2. DIPROSES\n3. SELESAI\n");
    int p = inputAngka("Status baru: ");

    switch (p) {
        case 1: setStatus(k, BARU);     break;
        case 2: setStatus(k, DIPROSES); break;
        case 3: setStatus(k, SELESAI);  break;
        default:
            printf("Pilihan tidak ada, status tidak diubah.\n");
            return;
    }

    simpanData(FILE_KELUHAN, data, sizeof(Keluhan), jumlah);
    printf("Status keluhan %d diubah menjadi %s.\n", k->id, namaStatus(k->status));
}

static void hapusKeluhanSelesai(void) {
    Keluhan data[MAKS];
    int jumlah = muatData(FILE_KELUHAN, data, sizeof(Keluhan), MAKS);
    int baru = 0;

    /* salin hanya yang belum selesai ke depan array */
    for (int i = 0; i < jumlah; i++) {
        if (data[i].status != SELESAI) data[baru++] = data[i];
    }

    if (baru == jumlah) {
        printf("Tidak ada keluhan berstatus SELESAI.\n");
        return;
    }

    simpanData(FILE_KELUHAN, data, sizeof(Keluhan), baru);
    printf("%d keluhan selesai dihapus dari catatan.\n", jumlah - baru);
}

static void ringkasan(void) {
    Keluhan data[MAKS];
    int jumlah = muatData(FILE_KELUHAN, data, sizeof(Keluhan), MAKS);
    int hitung[3] = {0, 0, 0};

    for (int i = 0; i < jumlah; i++) hitung[data[i].status]++;

    printf("\nRingkasan: BARU %d | DIPROSES %d | SELESAI %d\n",
           hitung[BARU], hitung[DIPROSES], hitung[SELESAI]);
}

/* ---------- menu (nama fungsi jangan diubah) ---------- */

void menuKeluhan(void) {
    int pilih;

    do {
        ringkasan();
        printf("\n===== MENU KELUHAN =====\n");
        printf("1. Catat keluhan baru\n");
        printf("2. Lihat semua keluhan\n");
        printf("3. Lihat keluhan per status\n");
        printf("4. Ubah status keluhan\n");
        printf("5. Hapus keluhan yang sudah selesai\n");
        printf("0. Kembali\n");
        pilih = inputAngka("Pilih: ");

        switch (pilih) {
            case 1: catatKeluhan();        break;
            case 2: tampilkanKeluhan(-1);  break;
            case 3: lihatPerStatus();      break;
            case 4: ubahStatusKeluhan();   break;
            case 5: hapusKeluhanSelesai(); break;
            case 0: break;
            default: printf("Pilihan tidak ada!\n");
        }
    } while (pilih != 0);
}
