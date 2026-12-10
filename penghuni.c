/*2. Nama: Jendra
File: penghuni.c
Fitur: check-in, check-out, daftar penghuni
Materi: input string, struct, pointer (ubah status kamar), file handling*/
// #include "kos.h"
#include <stdio.h>
#include <string.h>
#define MAKSIMAL_PENGHUNI 50

typedef enum{ 
    keluar=0, 
    aktif, 
    nunggak, 
    demo 
} statusMemberSuki;


//ini untuk status check in sama check out
typedef struct
{
    //nanti ini di bikin seperti ini : 12/12/2026
    int tanggal, bulan, tahun;
} kapanNgekos;


typedef struct {
    int id;
    char nomorKamar[4], nama[50], noHp[20];
    statusMemberSuki status;
    kapanNgekos Masuk ;
    kapanNgekos Berakhir;
} Penghuni;

Penghuni kos1[]={
    { 
        1, 
        "001", 
        "jendra_winata", 
        "081234567890",
        aktif,
        { 8, 12, 2026 },
        { 30, 12, 2026}
    },
    {
        2,
        "002",
        "hantu_bagas",
        "000000000000",
        keluar,
        { 9, 12, 2026 },
        { 31, 12, 2026 }
    },
    {
        3,
        "003",
        "bagas_bagas",
        "000000000001",
        nunggak,
        { 1, 1, 2026 },
        { 30, 1, 2026 }
    }
};


//kita mau tambah penghuni ini yang di isi pertama kali adalah no kamar yang mau di huni. kalau di nomor kamar itu ada penghuni nya berarti di tampilkan sudah di isi. kalau nomor kamarnya tidak sesuai di tampilkan tidak valid.
void tampilkanTambahPenghuni(){

    //untuk mengecek berapa penghuni saat ini
    int jumlahPenghuniSaatIni = ( sizeof(kos1) / sizeof(kos1[0]) );

    //untuk mengetahui ingin menghuni kamar berapa
    char kamar[4];
    printf("silahkan ingin menghuni kamar no berapa (format kamar cth: 001, 009, 019): ");
    scanf("%3s",kamar);

    for ( int i = 0; i < jumlahPenghuniSaatIni; i++){
        if ( kamar == kos1[i].nomorKamar ){
            printf( "kamar sudah terisi!!" );
        }
    }    


}

void tampilkanDaftarPenghuni(){

    printf("|no kamar - nama - nomor hp - status penghuni - tanggal masuk - tanggal berakhir |\n");

    for (int i = 0; i < 3; i++)
    {
        
        //BUAT PRINT NOMOR KAMAR, NAMA, SAMA NO HP
        printf("|%s - %s - %s - ", kos1[i].nomorKamar, kos1[i].nama, kos1[i].noHp);

        //BUAT PRINT STATUS KEAKTIFANNYA APAKAH KELUAR, AKTIF, DLL
        if ( kos1[i].status == 0 ) printf("keluar - ");
        else if ( kos1[i].status == 1 ) printf("aktif - ");
        else if ( kos1[i].status == 2 ) printf("nunggak - ");
        else if ( kos1[i].status == 3 ) printf("demo - ");
        else printf("belum pernah ngekos - ");

        //BUAT PRINT KAPAN MASUK DAN KAPAN BERAKHIR MASA NGEKOS NYA
        printf("%d/", kos1[i].Masuk.tanggal ); 
        printf("%d/", kos1[i].Masuk.bulan ); 
        printf("%d - ", kos1[i].Masuk.tahun ); 
        printf("%d/", kos1[i].Berakhir.tanggal );
        printf("%d/", kos1[i].Berakhir.bulan );
        printf("%d | ", kos1[i].Berakhir.tahun );
        printf("\n");
        
    }
}






void menuPenghuni(void) {
    printf("Fitur Penghuni belum dibuat\n");
    int jumlahPenghuniSaatIni = sizeof(kos1) / sizeof(kos1[4]);
    printf("%d\n",jumlahPenghuniSaatIni);


    //UNTUK MILIH MAU CEK APA. TAMBAHKAN PENGHUNI ATAU CEK PENGHUNI
    printf("====================================\n");
    printf("            MAU APA?\n");
    printf("====================================\n");

    // while (1)
    // {
        printf("\n1. Tambah Penghuni\n2. Daftar Penghuni\n");
        printf("\nMau Akses yang mana: ");
        int pilihan;
        scanf("%d",&pilihan);
        printf("\n");
        
        switch (pilihan)
        {
        case 1:
            tampilkanTambahPenghuni();
            break;
        
        case 2:
            tampilkanDaftarPenghuni();
            break;

        default:
            printf("jan lasak kali. ntah apa apa aja di tekan");
            break;
        }
    // }
    
}

int main(){

    menuPenghuni();


    return 0;
}