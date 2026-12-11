#include "kos.h"

#define NOMOR_MAKS  999
#define LANTAI_MAKS 9

static Kamar daftar[MAKS];
static int jumlah = 0;

static void muat(void) {
    jumlah = muatData(FILE_KAMAR, daftar, sizeof(Kamar), MAKS);
}

static void simpan(void) {
    simpanData(FILE_KAMAR, daftar, sizeof(Kamar), jumlah);
}


static Kamar *cariKamar(int nomor) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nomor == nomor) return &daftar[i];
    }
    return NULL;
}

static int inputRentang(const char *pesan, int min, int maks) {
    int x;
    while (1) {
        x = inputAngka(pesan);
        if (x >= min && x <= maks) return x;
        printf("Harus antara %d dan %d!\n", min, maks);
    }
}

static void tambahKamar(void) {
    if (jumlah >= MAKS) {
        printf("Data kamar sudah penuh!\n");
        return;
    }

    int nomor = inputRentang("Nomor kamar (1-99): ", 1, NOMOR_MAKS);
    if (cariKamar(nomor) != NULL) {
        printf("Kamar nomor %d sudah ada!\n", nomor);
        return;
    }

    Kamar *baru = &daftar[jumlah];
    baru->nomor  = nomor;
    baru->lantai = inputRentang("Lantai (1-9): ", 1, LANTAI_MAKS);
    baru->harga  = inputRentang("Harga per bulan: ", 1, 1000000000);
    baru->terisi = 0;
    jumlah++;

    simpan();
    printf("Kamar %d berhasil ditambahkan.\n", nomor);
}

static void ubahKamar(void) {
    int nomor = inputAngka("Nomor kamar yang diubah: ");
    Kamar *k = cariKamar(nomor);
    if (k == NULL) {
        printf("Kamar tidak ditemukan!\n");
        return;
    }

    printf("Data sekarang: lantai %d, harga %d\n", k->lantai, k->harga);
    k->lantai = inputRentang("Lantai baru (1-9): ", 1, LANTAI_MAKS);
    k->harga  = inputRentang("Harga baru: ", 1, 1000000000);

    simpan();
    printf("Kamar %d berhasil diubah.\n", nomor);
}

static void hapusKamar(void) {
    int nomor = inputAngka("Nomor kamar yang dihapus: ");
    Kamar *k = cariKamar(nomor);
    if (k == NULL) {
        printf("Kamar tidak ditemukan!\n");
        return;
    }
    if (k->terisi) {
        printf("Kamar masih terisi, tidak bisa dihapus!\n");
        return;
    }

    int idx = (int)(k - daftar);
    for (int i = idx; i < jumlah - 1; i++) {
        daftar[i] = daftar[i + 1];
    }
    jumlah--;

    simpan();
    printf("Kamar %d berhasil dihapus.\n", nomor);
}

static void denahPerLantai(void) {
    if (jumlah == 0) {
        printf("Belum ada data kamar.\n");
        return;
    }

    printf("\n=== DENAH KAMAR ===\n");
    printf("[nomor:X] = terisi, [nomor:_] = kosong\n\n");

    for (int lantai = LANTAI_MAKS; lantai >= 1; lantai--) {
        int ada = 0;
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].lantai != lantai) continue;

            if (!ada) {
                printf("Lantai %d : ", lantai);
                ada = 1;
            }
            printf("[%02d:%c] ", daftar[i].nomor, daftar[i].terisi ? 'X' : '_');
        }
        if (ada) printf("\n");
    }
}

static void daftarKamar(void) {
    if (jumlah == 0) {
        printf("Belum ada data kamar.\n");
        return;
    }

    printf("\n%-8s %-8s %-12s %s\n", "Nomor", "Lantai", "Harga", "Status");
    for (int i = 0; i < jumlah; i++) {
        printf("%-8d %-8d %-12d %s\n", daftar[i].nomor, daftar[i].lantai,
               daftar[i].harga, daftar[i].terisi ? "Terisi" : "Kosong");
    }
}

void menuKamar(void) {
    int pilih;

    muat();
    do {
        printf("\n=== MENU KAMAR ===\n");
        printf("1. Tambah kamar\n");
        printf("2. Ubah kamar\n");
        printf("3. Hapus kamar\n");
        printf("4. Daftar kamar\n");
        printf("5. Denah per lantai\n");
        printf("0. Kembali\n");
        pilih = inputAngka("Pilih: ");

        switch (pilih) {
            case 1: tambahKamar();   break;
            case 2: ubahKamar();     break;
            case 3: hapusKamar();    break;
            case 4: daftarKamar();   break;
            case 5: denahPerLantai(); break;
            case 0: break;
            default: printf("Pilihan tidak valid!\n");
        }
    } while (pilih != 0);
}
