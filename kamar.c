/* Nama: Radit
File: kamar.c
Fitur: tambah, ubah, hapus, daftar kamar, denah per lantai
Materi: struct, array, pointer, perulangan, file handling */
#include "kos.h"       // Struct Kamar, konstanta, dan fungsi bantu dari utils.c.

#define NOMOR_MAKS  20 // Nomor kamar paling besar.
#define LANTAI_MAKS 5  // Lantai paling tinggi.
#define HARGA_DASAR   900000 // Harga kamar di lantai 1.
#define SELISIH_HARGA 50000  // Potongan harga tiap naik 1 lantai.

// static: hanya bisa diakses dari kamar.c.
static Kamar daftar[MAKS]; // Array untuk menampung data kamar.
static int jumlah = 0;     // Banyak kamar yang tersimpan.

// Membaca data dari kamar.dat ke array.
static void muat(void) {
    jumlah = muatData(FILE_KAMAR, daftar, sizeof(Kamar), MAKS);
}

// Menyimpan isi array ke kamar.dat.
static void simpan(void) {
    simpanData(FILE_KAMAR, daftar, sizeof(Kamar), jumlah);
}


// Mencari kamar berdasarkan nomor, hasilnya alamat (pointer) kamar.
static Kamar *cariKamar(int nomor) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nomor == nomor) return &daftar[i];
    }
    return NULL; // Kamar tidak ditemukan.
}

// Meminta angka sampai nilainya berada di antara min dan maks.
static int inputRentang(const char *pesan, int min, int maks) {
    int x;
    while (1) {
        x = inputAngka(pesan);
        if (x >= min && x <= maks) return x;
        printf("Harus antara %d dan %d!\n", min, maks);
    }
}

// Makin tinggi lantai, makin murah harganya.
static int hargaLantai(int lantai) {
    return HARGA_DASAR - (lantai - 1) * SELISIH_HARGA;
}

// Menambahkan kamar baru.
static void tambahKamar(void) {
    // Cek apakah array sudah penuh.
    if (jumlah >= MAKS) {
        printf("Data kamar sudah penuh!\n");
        return;
    }

    // Nomor kamar tidak boleh sama dengan yang sudah ada.
    int nomor = inputRentang("Nomor kamar (1-20): ", 1, NOMOR_MAKS);
    if (cariKamar(nomor) != NULL) {
        printf("Kamar nomor %d sudah ada!\n", nomor);
        return;
    }

    Kamar *baru = &daftar[jumlah]; // Pointer ke slot kosong berikutnya.
    baru->nomor  = nomor;
    baru->lantai = inputRentang("Lantai (1-5): ", 1, LANTAI_MAKS);
    baru->harga  = hargaLantai(baru->lantai); // Harga otomatis dari lantai.
    baru->terisi = 0;              // Kamar baru masih kosong.
    jumlah++;

    simpan();
    printf("Kamar %d berhasil ditambahkan, harga %d.\n", nomor, baru->harga);
}

// Mengubah lantai kamar, harganya ikut menyesuaikan.
static void ubahKamar(void) {
    int nomor = inputAngka("Nomor kamar yang diubah: ");
    Kamar *k = cariKamar(nomor);
    if (k == NULL) {
        printf("Kamar tidak ditemukan!\n");
        return;
    }

    // Tampilkan data lama, lalu isi dengan data baru lewat pointer.
    printf("Data sekarang: lantai %d, harga %d\n", k->lantai, k->harga);
    k->lantai = inputRentang("Lantai baru (1-9): ", 1, LANTAI_MAKS);
    k->harga  = hargaLantai(k->lantai);

    simpan();
    printf("Kamar %d berhasil diubah, harga %d.\n", nomor, k->harga);
}

// Menghapus kamar yang kosong.
static void hapusKamar(void) {
    int nomor = inputAngka("Nomor kamar yang dihapus: ");
    Kamar *k = cariKamar(nomor);
    if (k == NULL) {
        printf("Kamar tidak ditemukan!\n");
        return;
    }
    // Kamar yang ada penghuninya tidak boleh dihapus.
    if (k->terisi) {
        printf("Kamar masih terisi, tidak bisa dihapus!\n");
        return;
    }

    int idx = (int)(k - daftar); // Posisi kamar di dalam array.
    // Geser data setelahnya satu langkah ke depan.
    for (int i = idx; i < jumlah - 1; i++) {
        daftar[i] = daftar[i + 1];
    }
    jumlah--;

    simpan();
    printf("Kamar %d berhasil dihapus.\n", nomor);
}

// Menampilkan denah kamar dari lantai paling atas.
static void denahPerLantai(void) {
    if (jumlah == 0) {
        printf("Belum ada data kamar.\n");
        return;
    }

    printf("\n=== DENAH KAMAR ===\n");
    printf("[nomor:X] = terisi, [nomor:_] = kosong\n\n");

    for (int lantai = LANTAI_MAKS; lantai >= 1; lantai--) {
        int ada = 0; // Penanda apakah lantai ini punya kamar.
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].lantai != lantai) continue; // Lewati lantai lain.

            // Judul lantai dicetak sekali saja.
            if (!ada) {
                printf("Lantai %d : ", lantai);
                ada = 1;
            }
            printf("[%02d:%c] ", daftar[i].nomor, daftar[i].terisi ? 'X' : '_');
        }
        if (ada) printf("\n");
    }
}

// Menampilkan semua kamar dalam bentuk tabel.
static void daftarKamar(void) {
    if (jumlah == 0) {
        printf("Belum ada data kamar.\n");
        return;
    }

    // %-8s artinya rata kiri dengan lebar 8 karakter.
    printf("\n%-8s %-8s %-12s %s\n", "Nomor", "Lantai", "Harga", "Status");
    for (int i = 0; i < jumlah; i++) {
        printf("%-8d %-8d %-12d %s\n", daftar[i].nomor, daftar[i].lantai,
               daftar[i].harga, daftar[i].terisi ? "Terisi" : "Kosong");
    }
}

// Menu kamar, dipanggil dari main.c (tidak static).
void menuKamar(void) {
    int pilih;

    muat(); // Ambil data terbaru setiap menu dibuka.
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
            case 0: break; // Kembali ke menu utama.
            default: printf("Pilihan tidak valid!\n");
        }
    } while (pilih != 0);
}
