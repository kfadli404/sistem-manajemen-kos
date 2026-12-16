/*2. Nama: Jendra
File: penghuni.c
Fitur: check-in, check-out, daftar penghuni
Materi: input string, struct, file handling*/
#include "kos.h"
#include <string.h>
#define TAHUN_SEKARANG 2026

// daftar penghuni saat ini
static Penghuni kos1[MAKS] = {0};

static int jumlahPenghuniSaatIni;

static void muatDaftarPenghuni(void)
{
    jumlahPenghuniSaatIni = muatData(FILE_PENGHUNI, kos1, sizeof(Penghuni), MAKS);
    if (jumlahPenghuniSaatIni == 0)
    {
        FILE *file = fopen(FILE_PENGHUNI, "rb");
        if (file != NULL)
        {
            fclose(file);
            printf("File penghuni sudah ada tetapi kosong atau tidak terbaca.\n");
            return;
        }

        while (jumlahPenghuniSaatIni < MAKS &&
               kos1[jumlahPenghuniSaatIni].id != 0)
        {
            jumlahPenghuniSaatIni++;
        }
        simpanData(FILE_PENGHUNI, kos1, sizeof(Penghuni), jumlahPenghuniSaatIni);
    }
}

// ini beberapa fungsi yang dipakai

// ini batas beberapa funngsi yang di pakai

// ini kedua
//  kita mau tambah penghuni ini yang di isi pertama kali adalah no kamar yang mau di huni. kalau di nomor kamar itu ada penghuni nya berarti di tampilkan sudah di isi. kalau nomor kamarnya tidak sesuai di tampilkan tidak valid.
void tampilkanTambahPenghuni()
{
    bersihkanLayar();

    while (1)
    {
        if (jumlahPenghuniSaatIni >= MAKS)
        {
            printf("Data penghuni sudah penuh!\n");
            return;
        }

        int penghuniSelanjutnya = jumlahPenghuniSaatIni;

        // untuk mengetahui ingin menghuni kamar berapa
        int kamar, statusKamar = 1;
        printf("\t====Ketik 0 untuk kembali====\n\n");
        kamar = inputAngka("Silahkan pilih nomor kamar (1-100): ");

        // jika user tekan 0 maka bakal kembali ke menu sebelumnya
        if (kamar == 0)
        {
            return;
        }

        // antisipasi kalau user nginput tidak sesuai
        if (kamar < 1 || kamar > MAKS)
        {
            printf("Nomor kamar harus antara 1 dan %d!\n\n", MAKS);
            continue;
        }

        Kamar daftarKamar[MAKS];
        int jumlahKamar = muatData(FILE_KAMAR, daftarKamar, sizeof(Kamar), MAKS);
        int indeksKamar = -1;
        for (int i = 0; i < jumlahKamar; i++)
        {
            if (daftarKamar[i].nomor == kamar)
            {
                indeksKamar = i;
                break;
            }
        }
        if (indeksKamar == -1)
        {
            printf("Kamar %d belum terdaftar. Tambahkan dulu di menu Kamar.\n\n", kamar);
            continue;
        }

        // untuk ngecek apakah no kamar itu udah ada yang nempati atau gak
        for (int i = 0; i < jumlahPenghuniSaatIni; i++)
        {
            if (kamar == kos1[i].nomorKamar && kos1[i].status != keluar)
            {
                statusKamar = 0;
                break;
            }
        }
        if (daftarKamar[indeksKamar].terisi)
            statusKamar = 0;
        if (statusKamar == 0)
        {
            printf("sudah terisi!\n\n");
            continue;
        }

        // untuk memasukkan data yang di perlukan
        kos1[penghuniSelanjutnya].id = penghuniSelanjutnya + 1;
        kos1[penghuniSelanjutnya].nomorKamar = kamar;
        kos1[penghuniSelanjutnya].status = belumBayar;

        printf("Nama Penghuni (format: Jendra_winata ): ");
        scanf("%49s", kos1[penghuniSelanjutnya].nama);

        // validasi nomor hp. karena rata rata no hp indonesia saat ini panjangnya 10 atau 13
        while (1)
        {
            printf("Nomor HP aktif (cth: 081234567890): ");
            scanf("%19s", kos1[penghuniSelanjutnya].noHp);

            if (strlen(kos1[penghuniSelanjutnya].noHp) < 10 || strlen(kos1[penghuniSelanjutnya].noHp) > 13)
            {
                printf("\nmasukkan no hp dengan benar!\n\ns");
                continue;
            }
            break;
        }

        // untuk validasi kapan masuk ke kos
        while (1)
        {

            printf("tanggal,bulan,tahun masuk kos (format: 23 9 2026): ");
            scanf("%2hd %2hd %4hd", &kos1[penghuniSelanjutnya].Masuk.tanggal, &kos1[penghuniSelanjutnya].Masuk.bulan, &kos1[penghuniSelanjutnya].Masuk.tahun);

            // ini untuk mengatasi inputan kapan dia masuk ke kos agar gak di masukkan dia pulak tahun lalu, angka negatif, dll
            if (kos1[penghuniSelanjutnya].Masuk.tahun == TAHUN_SEKARANG)
            {
                if ((kos1[penghuniSelanjutnya].Masuk.tahun % 4 == 0 && kos1[penghuniSelanjutnya].Masuk.tahun % 100 != 0) || (kos1[penghuniSelanjutnya].Masuk.tahun % 400 == 0))
                {

                    // untuk bulan januari, maret, mei, juli, agustus, oktober, dan desember. karena tanggal mereka mentok 31
                    if (kos1[penghuniSelanjutnya].Masuk.bulan == 1 || kos1[penghuniSelanjutnya].Masuk.bulan == 3 || kos1[penghuniSelanjutnya].Masuk.bulan == 5 || kos1[penghuniSelanjutnya].Masuk.bulan == 7 || kos1[penghuniSelanjutnya].Masuk.bulan == 8 || kos1[penghuniSelanjutnya].Masuk.bulan == 10 || kos1[penghuniSelanjutnya].Masuk.bulan == 12)
                    {
                        if (kos1[penghuniSelanjutnya].Masuk.tanggal <= 31 && kos1[penghuniSelanjutnya].Masuk.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    // untuk bulan april, juni, september, dan november. karena tanggal mereka mentok 30
                    else if (kos1[penghuniSelanjutnya].Masuk.bulan == 4 || kos1[penghuniSelanjutnya].Masuk.bulan == 6 || kos1[penghuniSelanjutnya].Masuk.bulan == 9 || kos1[penghuniSelanjutnya].Masuk.bulan == 11)
                    {
                        if (kos1[penghuniSelanjutnya].Masuk.tanggal <= 30 && kos1[penghuniSelanjutnya].Masuk.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    // untuk bulan februari karena spesial. kadang 28 kadang 29
                    else if (kos1[penghuniSelanjutnya].Masuk.bulan == 2)
                    {
                        if (kos1[penghuniSelanjutnya].Masuk.tanggal <= 29 && kos1[penghuniSelanjutnya].Masuk.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    else
                    {
                        printf("\nmasukkan bulan yang valid!!\n\n");
                        continue;
                    }
                }
                else
                {
                    // untuk bulan januari, maret, mei, juli, agustus, oktober, dan desember. karena tanggal mereka mentok 31
                    if (kos1[penghuniSelanjutnya].Masuk.bulan == 1 || kos1[penghuniSelanjutnya].Masuk.bulan == 3 || kos1[penghuniSelanjutnya].Masuk.bulan == 5 || kos1[penghuniSelanjutnya].Masuk.bulan == 7 || kos1[penghuniSelanjutnya].Masuk.bulan == 8 || kos1[penghuniSelanjutnya].Masuk.bulan == 10 || kos1[penghuniSelanjutnya].Masuk.bulan == 12)
                    {
                        if (kos1[penghuniSelanjutnya].Masuk.tanggal <= 31 && kos1[penghuniSelanjutnya].Masuk.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    // untuk bulan april, juni, september, dan november. karena tanggal mereka mentok 30
                    else if (kos1[penghuniSelanjutnya].Masuk.bulan == 4 || kos1[penghuniSelanjutnya].Masuk.bulan == 6 || kos1[penghuniSelanjutnya].Masuk.bulan == 9 || kos1[penghuniSelanjutnya].Masuk.bulan == 11)
                    {
                        if (kos1[penghuniSelanjutnya].Masuk.tanggal <= 30 && kos1[penghuniSelanjutnya].Masuk.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    // untuk bulan februari karena spesial. kadang 28 kadang 29
                    else if (kos1[penghuniSelanjutnya].Masuk.bulan == 2)
                    {
                        if (kos1[penghuniSelanjutnya].Masuk.tanggal <= 28 && kos1[penghuniSelanjutnya].Masuk.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    else
                    {
                        printf("\nmasukkan bulan yang valid!!\n\n");
                        continue;
                    }
                }
            }
            else
            {
                printf("\nmasukkan tahun yang valid!!\n\n");
                continue;
            }
        }

        // untuk validasi kapan berakhir kos nya
        while (1)
        {

            printf("tanggal,bulan,tahun berakhir kos (format: 23 9 2026): ");
            scanf("%2hd %2hd %4hd", &kos1[penghuniSelanjutnya].Berakhir.tanggal, &kos1[penghuniSelanjutnya].Berakhir.bulan, &kos1[penghuniSelanjutnya].Berakhir.tahun);

            // minimal penghuni ngekos 1 bulan dong
            if (kos1[penghuniSelanjutnya].Berakhir.bulan <= kos1[penghuniSelanjutnya].Masuk.bulan)
            {
                printf("\nminimal 1 bulan!!\n\n");
                continue;
            }

            // ini untuk mengatasi
            if (kos1[penghuniSelanjutnya].Berakhir.tahun == TAHUN_SEKARANG)
            {
                if ((kos1[penghuniSelanjutnya].Berakhir.tahun % 4 == 0 && kos1[penghuniSelanjutnya].Berakhir.tahun % 100 != 0) || (kos1[penghuniSelanjutnya].Berakhir.tahun % 400 == 0))
                {

                    // untuk bulan januari, maret, mei, juli, agustus, oktober, dan desember. karena tanggal mereka mentok 31
                    if (kos1[penghuniSelanjutnya].Berakhir.bulan == 1 || kos1[penghuniSelanjutnya].Berakhir.bulan == 3 || kos1[penghuniSelanjutnya].Berakhir.bulan == 5 || kos1[penghuniSelanjutnya].Berakhir.bulan == 7 || kos1[penghuniSelanjutnya].Berakhir.bulan == 8 || kos1[penghuniSelanjutnya].Berakhir.bulan == 10 || kos1[penghuniSelanjutnya].Berakhir.bulan == 12)
                    {
                        if (kos1[penghuniSelanjutnya].Berakhir.tanggal <= 31 && kos1[penghuniSelanjutnya].Berakhir.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    // untuk bulan april, juni, september, dan november. karena tanggal mereka mentok 30
                    else if (kos1[penghuniSelanjutnya].Berakhir.bulan == 4 || kos1[penghuniSelanjutnya].Berakhir.bulan == 6 || kos1[penghuniSelanjutnya].Berakhir.bulan == 9 || kos1[penghuniSelanjutnya].Berakhir.bulan == 11)
                    {
                        if (kos1[penghuniSelanjutnya].Berakhir.tanggal <= 30 && kos1[penghuniSelanjutnya].Berakhir.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    // untuk bulan februari karena spesial. kadang 28 kadang 29
                    else if (kos1[penghuniSelanjutnya].Berakhir.bulan == 2)
                    {
                        if (kos1[penghuniSelanjutnya].Berakhir.tanggal <= 29 && kos1[penghuniSelanjutnya].Berakhir.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    else
                    {
                        printf("\nmasukkan bulan yang valid!!\n\n");
                        continue;
                    }
                }
                else
                {
                    // untuk bulan januari, maret, mei, juli, agustus, oktober, dan desember. karena tanggal mereka mentok 31
                    if (kos1[penghuniSelanjutnya].Berakhir.bulan == 1 || kos1[penghuniSelanjutnya].Berakhir.bulan == 3 || kos1[penghuniSelanjutnya].Berakhir.bulan == 5 || kos1[penghuniSelanjutnya].Berakhir.bulan == 7 || kos1[penghuniSelanjutnya].Berakhir.bulan == 8 || kos1[penghuniSelanjutnya].Berakhir.bulan == 10 || kos1[penghuniSelanjutnya].Berakhir.bulan == 12)
                    {
                        if (kos1[penghuniSelanjutnya].Berakhir.tanggal <= 31 && kos1[penghuniSelanjutnya].Berakhir.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    // untuk bulan april, juni, september, dan november. karena tanggal mereka mentok 30
                    else if (kos1[penghuniSelanjutnya].Berakhir.bulan == 4 || kos1[penghuniSelanjutnya].Berakhir.bulan == 6 || kos1[penghuniSelanjutnya].Berakhir.bulan == 9 || kos1[penghuniSelanjutnya].Berakhir.bulan == 11)
                    {
                        if (kos1[penghuniSelanjutnya].Berakhir.tanggal <= 30 && kos1[penghuniSelanjutnya].Berakhir.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    // untuk bulan februari karena spesial. kadang 28 kadang 29
                    else if (kos1[penghuniSelanjutnya].Berakhir.bulan == 2)
                    {
                        if (kos1[penghuniSelanjutnya].Berakhir.tanggal <= 28 && kos1[penghuniSelanjutnya].Berakhir.tanggal > 0)
                        {
                            break;
                        }
                        else
                        {
                            printf("\ntidak ada tanggal tersebut di kalender!!\n\n");
                            continue;
                        }
                    }

                    else
                    {
                        printf("\nmasukkan bulan yang valid!!\n\n");
                        continue;
                    }
                }
            }
            else
            {
                printf("\nmasukkan tahun yang valid!!\n\n");
                continue;
            }
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }

        jumlahPenghuniSaatIni++;
        daftarKamar[indeksKamar].terisi = 1;
        simpanData(FILE_PENGHUNI, kos1, sizeof(Penghuni), jumlahPenghuniSaatIni);
        simpanData(FILE_KAMAR, daftarKamar, sizeof(Kamar), jumlahKamar);
        printf("\ndata berhasil di tambahkan\n\n");
        return;
    }
}

// ini ketiga
void tampilkanDaftarRiwayatPenghuni()
{
    bersihkanLayar();

    printf("|id - no kamar - nama - nomor hp - status penghuni - tanggal masuk - tanggal berakhir | \n");

    for (int i = 0; i < jumlahPenghuniSaatIni; i++)
    {

        // BUAT PRINT NOMOR KAMAR, NAMA, SAMA NO HP
        printf("|%d - %d - %s - %s - ", kos1[i].id, kos1[i].nomorKamar, kos1[i].nama, kos1[i].noHp);

        // BUAT PRINT STATUS KEAKTIFANNYA APAKAH KELUAR, AKTIF, DLL
        if (kos1[i].status == keluar)
            printf("keluar - ");
        else if (kos1[i].status == lunas)
            printf("lunas - ");
        else if (kos1[i].status == belumBayar)
            printf("belum bayar - ");
        else if (kos1[i].status == dp)
            printf("dp - ");
        else
            printf("belum pernah ngekos - ");

        // BUAT PRINT KAPAN MASUK DAN KAPAN BERAKHIR MASA NGEKOS NYA
        printf("%d/", kos1[i].Masuk.tanggal);
        printf("%d/", kos1[i].Masuk.bulan);
        printf("%d - ", kos1[i].Masuk.tahun);
        printf("%d/", kos1[i].Berakhir.tanggal);
        printf("%d/", kos1[i].Berakhir.bulan);
        printf("%d | ", kos1[i].Berakhir.tahun);
        printf("\n");
    }
}

// ini pertama
//  ini fungsi utamanya
void menuPenghuni(void)
{

    bersihkanLayar();
    muatDaftarPenghuni();

    // UNTUK MILIH MAU CEK APA. TAMBAHKAN PENGHUNI ATAU CEK PENGHUNI
    Kamar daftarKamar[MAKS];
    int jumlahKamar = muatData(FILE_KAMAR, daftarKamar, sizeof(Kamar), MAKS);
    printf("%d\n", sizeof(Kamar));
    printf("%d\n", jumlahKamar);
    printf("%d\n", daftarKamar);
    printf("====================================\n");
    printf("            MAU APA?\n");
    printf("====================================\n");

    while (1)
    {
        printf("\n1. Tambah Penghuni\n2. Daftar Riwayat Penghuni\n0. Kembali\n");
        int pilihan = inputAngka("Mau akses yang mana: ");
        printf("\n");

        switch (pilihan)
        {
        case 1:
            tampilkanTambahPenghuni();
            break;

        case 2:
            tampilkanDaftarRiwayatPenghuni();
            break;

        case 0:
            return;

        default:
            printf("jan lasak kali. ntah apa apa aja di tekan");
            break;
        }
    }
}
