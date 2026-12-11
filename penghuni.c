/*2. Nama: Jendra
File: penghuni.c
Fitur: check-in, check-out, daftar penghuni
Materi: input string, struct, pointer (ubah status kamar), file handling*/
#include "kos.h"       // Memakai struct, konstanta, dan fungsi bantuan yang didefinisikan proyek.
#include <string.h>    // Menyediakan memset dan strncpy untuk mengolah data string/struct.
#include <stdlib.h>    // Menyediakan atoi untuk mengubah nomorKamar (teks) menjadi angka.

// Array global static ini hanya dapat diakses dari penghuni.c; kapasitasnya mengikuti MAKS di kos.h.
static Kamar daftarKamar[MAKS];
static Penghuni daftarPenghuni[MAKS];
static int jumlahKamar = 0;      // Banyak data kamar yang berhasil dibaca dari file.
static int jumlahPenghuni = 0;   // Banyak data penghuni yang berhasil dibaca dari file.

// Membaca data kamar dan penghuni dari file biner ke array di atas.
static void muatPenghuni(void) {
    // muatData mengembalikan jumlah elemen yang berhasil dibaca.
    jumlahKamar = muatData(FILE_KAMAR, daftarKamar, sizeof(Kamar), MAKS);
    jumlahPenghuni = muatData(FILE_PENGHUNI, daftarPenghuni, sizeof(Penghuni), MAKS);
}

// Mencari kamar berdasarkan nomor dan mengembalikan alamat datanya.
static Kamar *cariKamar(int nomor) {
    // Periksa setiap kamar yang benar-benar sudah dimuat.
    for (int i = 0; i < jumlahKamar; i++) {
        // Gunakan . karena daftarKamar[i] adalah struct, bukan pointer.
        if (daftarKamar[i].nomor == nomor) return &daftarKamar[i];
    }
    return NULL; // NULL menandakan kamar dengan nomor tersebut tidak ada.
}

// Mencari penghuni berdasarkan ID dan mengembalikan alamat datanya.
static Penghuni *cariPenghuni(int id) {
    for (int i = 0; i < jumlahPenghuni; i++) {
        if (daftarPenghuni[i].id == id) return &daftarPenghuni[i];
    }
    return NULL; // Tidak ada penghuni yang memiliki ID tersebut.
}

// Menentukan ID terbesar agar ID penghuni baru tidak memakai ID yang sudah ada.
static int idTerbesar(void) {
    int id = 0; // ID dimulai dari 1 bila data penghuni masih kosong.
    for (int i = 0; i < jumlahPenghuni; i++) {
        // Simpan nilai terbesar sejauh ini.
        if (daftarPenghuni[i].id > id) id = daftarPenghuni[i].id;
    }
    return id; // Check-in akan menambahkan 1 ke nilai ini.
}

// Mengubah enum status menjadi teks yang dapat ditampilkan kepada pengguna.
static const char *namaStatus(statusMemberSuki status) {
    switch (status) {
        case aktif: return "Aktif";             // Status penghuni masih tinggal.
        case nunggak: return "Nunggak";         // Status pembayaran penghuni menunggak.
        case demo: return "Demo";               // Status sesuai nilai enum demo di kos.h.
        default: return "Tidak aktif";          // Termasuk status tidakAktif atau nilai tak dikenal.
    }
}

// Mencatat penghuni baru dan menandai kamarnya sebagai terisi.
static void checkIn(void) {
    // Jangan menulis melewati kapasitas array.
    if (jumlahPenghuni >= MAKS) {
        printf("Data penghuni sudah penuh!\n");
        return;
    }

    // Nomor kamar harus cocok dengan kamar yang telah ditambahkan melalui menu Kamar.
    int nomor = inputAngka("Nomor kamar (harus sudah ditambahkan dan kosong): ");
    // Pointer kamar menunjuk langsung ke data kamar yang ditemukan di daftarKamar.
    Kamar *kamar = cariKamar(nomor);
    if (kamar == NULL) {
        printf("Kamar %d tidak ditemukan. Tambahkan kamar terlebih dahulu!\n", nomor);
        return;
    }
    // Kamar terisi tidak boleh dipakai untuk check-in penghuni lain.
    if (kamar->terisi) {
        printf("Kamar %d sudah terisi!\n", nomor);
        return;
    }

    // Siapkan buffer string; ukuran menyisakan 1 karakter untuk penutup '\0'.
    char nama[50];
    char noHp[20];
    inputTeks("Nama penghuni (maks. 49 karakter): ", nama, sizeof(nama));
    inputTeks("Nomor HP (maks. 19 karakter): ", noHp, sizeof(noHp));
    // Nama wajib diisi; indeks 0 adalah karakter pertama string.
    if (nama[0] == '\0') {
        printf("Nama tidak boleh kosong!\n");
        return;
    }

    // Ambil slot kosong setelah data penghuni terakhir.
    Penghuni *baru = &daftarPenghuni[jumlahPenghuni];
    // Kosongkan seluruh field untuk menghindari nilai sisa pada struct.
    memset(baru, 0, sizeof(*baru));
    // Operator -> mengakses field struct melalui pointer.
    baru->id = idTerbesar() + 1;
    // nomorKamar bertipe char[10], jadi diisi dengan snprintf (array tidak bisa di-assign dengan =).
    snprintf(baru->nomorKamar, sizeof(baru->nomorKamar), "%d", nomor);
    baru->status = aktif;
    // Salin teks dengan batas ukuran agar tidak melewati kapasitas field struct.
    strncpy(baru->nama, nama, sizeof(baru->nama) - 1);
    // Pastikan string selalu diakhiri karakter null.
    baru->nama[sizeof(baru->nama) - 1] = '\0';
    strncpy(baru->noHp, noHp, sizeof(baru->noHp) - 1);
    baru->noHp[sizeof(baru->noHp) - 1] = '\0';
    jumlahPenghuni++; // Slot ini sekarang termasuk data penghuni yang valid.

    kamar->terisi = 1; // Ubah status kamar melalui pointer ke data kamar yang ditemukan.
    // Simpan kedua array agar penghuni baru dan status kamar tersimpan permanen.
    simpanData(FILE_PENGHUNI, daftarPenghuni, sizeof(Penghuni), jumlahPenghuni);
    simpanData(FILE_KAMAR, daftarKamar, sizeof(Kamar), jumlahKamar);
    // Tampilkan ID yang dibuat dan nomor kamar yang dipakai.
    printf("Check-in berhasil. ID penghuni: %d, kamar: %d\n", baru->id, nomor);
}

// Menonaktifkan penghuni dan menandai kamarnya sebagai kosong.
static void checkOut(void) {
    // ID bisa dilihat lebih dulu melalui pilihan Daftar penghuni.
    int id = inputAngka("ID penghuni aktif (lihat menu Daftar penghuni): ");
    Penghuni *penghuni = cariPenghuni(id);
    if (penghuni == NULL) {
        printf("Penghuni tidak ditemukan!\n");
        return;
    }
    // Mencegah check-out berulang untuk data penghuni yang sudah tidak aktif.
    if (penghuni->status == tidakAktif) {
        printf("Penghuni sudah tidak aktif!\n");
        return;
    }

    // Temukan kamar yang sebelumnya ditempati penghuni tersebut.
    Kamar *kamar = cariKamar(atoi(penghuni->nomorKamar)); // ubah teks nomor kamar menjadi int
    // Tandai penghuni sudah keluar agar modul lain mengenalinya.
    penghuni->status = tidakAktif;

    // Jika kamar masih tercatat, tandai kosong agar bisa digunakan kembali.
    if (kamar != NULL) kamar->terisi = 0;
    // Simpan perubahan status penghuni dan kamar ke file masing-masing.
    simpanData(FILE_PENGHUNI, daftarPenghuni, sizeof(Penghuni), jumlahPenghuni);
    simpanData(FILE_KAMAR, daftarKamar, sizeof(Kamar), jumlahKamar);
    printf("Check-out berhasil untuk %s.\n", penghuni->nama);
}

// Menampilkan semua penghuni yang tersimpan, termasuk yang sudah check-out.
static void tampilkanDaftarPenghuni(void) {
    // Berhenti lebih awal jika belum ada data untuk ditampilkan.
    if (jumlahPenghuni == 0) {
        printf("Belum ada data penghuni.\n");
        return;
    }

    // Header kolom; format %-Ns meratakan teks ke kiri dengan lebar N.
    printf("\n%-5s %-20s %-12s %-12s %s\n",
           "ID", "Nama", "Kamar", "Status", "No HP");
    // Tampilkan satu baris untuk setiap penghuni.
    for (int i = 0; i < jumlahPenghuni; i++) {
        printf("%-5d %-20s %-12s %-12s %s\n",
               daftarPenghuni[i].id,
               daftarPenghuni[i].nama,
               daftarPenghuni[i].nomorKamar,
               // Terjemahkan enum status ke teks sebelum dicetak.
               namaStatus(daftarPenghuni[i].status),
               daftarPenghuni[i].noHp);
    }
}

// Fungsi publik yang dipanggil dari menu utama di main.c.
void menuPenghuni(void) {
    int pilih; // Menyimpan pilihan menu yang dimasukkan pengguna.
    // Muat ulang data setiap kali submenu Penghuni dibuka.
    muatPenghuni();

    // do-while memastikan menu ditampilkan setidaknya satu kali.
    do {
        printf("\n=== MENU PENGHUNI ===\n");
        printf("1. Check-in penghuni\n");
        printf("2. Check-out penghuni\n");
        printf("3. Daftar penghuni\n");
        printf("0. Kembali\n");
        // inputAngka membaca pilihan angka dari pengguna.
        pilih = inputAngka("Pilih: ");

        // Jalankan fungsi yang sesuai dengan pilihan menu.
        switch (pilih) {
            case 1: checkIn(); break;
            case 2: checkOut(); break;
            case 3: tampilkanDaftarPenghuni(); break;
            case 0: break; // Keluar dari submenu; main.c akan menampilkan menu utama lagi.
            default: printf("Pilihan tidak valid!\n");
        }
    // Ulangi menu sampai pengguna memilih 0.
    } while (pilih != 0);
}
