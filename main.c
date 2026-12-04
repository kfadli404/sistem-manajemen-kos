#include "kos.h"

int main(void) {
    int pilih;

    printf("====================================\n");
    printf("    SISTEM MANAJEMEN KOS-KOSAN\n");
    printf("====================================\n");

    do {
        printf("\n1. Kamar\n2. Penghuni\n3. Pembayaran\n");
        printf("4. Keluhan\n5. Pencarian\n6. Laporan\n0. Keluar\n");
        pilih = inputAngka("Pilih: ");

        switch (pilih) {
            case 1: menuKamar(); break;
            case 2: menuPenghuni(); break;
            case 3: menuPembayaran(); break;
            case 4: menuKeluhan(); break;
            case 5: menuPencarian(); break;
            case 6: menuLaporan(); break;
            case 0: printf("Terima kasih!\n"); break;
            default: printf("Pilihan tidak ada!\n");
        }
    } while (pilih != 0);

    return 0;
}