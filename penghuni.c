/*2. Nama: Jendra
File: penghuni.c
Fitur: check-in, check-out, daftar penghuni
Materi: input string, struct, pointer (ubah status kamar), file handling*/
// #include "kos.h"
#include <stdio.h>
#include <string.h>
#define MAKSIMAL_PENGHUNI 50
#define NO_KAMAR_PERTAMA 100
#define NO_KAMAR_TERAKHIR (NO_KAMAR_PERTAMA + MAKSIMAL_PENGHUNI)

typedef enum{ 
    keluar=0, 
    aktif, 
    nunggak, 
    dp,
    ngutang 
} statusMemberSuki;


//ini untuk status check in sama check out
typedef struct
{
    //nanti ini di bikin seperti ini : 12/12/2026
    unsigned short tanggal, bulan, tahun;
} kapanNgekos;


typedef struct {
    unsigned short id, nomorKamar;
    char nama[50], noHp[20];
    statusMemberSuki status;
    kapanNgekos Masuk ;
    kapanNgekos Berakhir;
} Penghuni;

Penghuni kos1[]={
    { 
        1,
        100,  
        "jendra_winata", 
        "081234567890",
        aktif,
        { 8, 12, 2026 },
        { 30, 12, 2026}
    },
    {
        2,
        101,
        "ucup_surucup",
        "000000000000",
        keluar,
        { 9, 12, 2026 },
        { 31, 12, 2026 }
    },
    {
        3,
        102,
        "otong_surotong",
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
    unsigned short kamar;
    printf("silahkan ingin menghuni kamar no berapa (format kamar cth: 101, 109, 119): ");
    scanf("%hu",&kamar);

    //untuk ngecek apakah no kamar itu udah ada yang nempati atau gak
    for ( int i = 0; i < jumlahPenghuniSaatIni; i++){
        if ( kamar == kos1[i].nomorKamar && kos1[i].status == aktif ) {printf( "kamar sudah terisi!!" );break;}
        else if ( kamar < NO_KAMAR_PERTAMA || kamar > NO_KAMAR_TERAKHIR) {printf( "nomor kamar tidak valid ( rentang no kamar %d - %d )", NO_KAMAR_PERTAMA, NO_KAMAR_TERAKHIR);break;}
        else {printf( "====silahkan isi data====" );break;}
    }    

    //deklarasikan variabel agar nanti di masukkan ke array. ini untuk fungsi ini aja
    char Nama[50], NoHp[20], statusSementara[10];
    kapanNgekos masuk;
    kapanNgekos berakhir;

    //ini di ambil dari typedef enum di atas
    statusMemberSuki status;


    printf( "Nama Penghuni (format: Jendra_winata ): ");
    scanf("%49s", Nama);

    printf("Nomor HP aktif (cth: 081234567890): ");
    scanf("%19s", NoHp);

    printf("Status Penhuni (cth: aktif, dp atau ngutang) ");
    scanf("%9s", status);
    if (strcmp(status, "aktif" || "Aktif" || "AKTIF") == 0)
    {
        status = aktif;
    }
    else if (strcmp(status, "ngutang" || "Ngutang" || "NGUTANG") == 0){
        status = ngutang;
    }
    else if (strcmp(status, "dp" || "Dp" || "DP") == 0){
        status = dp;
    }
    else {
        printf("status tidak di ketahui");
    }

    printf("tanggal,bulan,tahun masuk (format: 23 9 2026): ");
    scanf("%2hu %2hu %4hu", &masuk.tanggal, &masuk.bulan, &masuk.tahun);
    
    printf("tanggal,bulan,tahun berakhir (format: 23 10 2026): ");
    scanf("%2hu %2hu %4hu", &berakhir.tanggal, &berakhir.bulan, &berakhir.tahun);
    

    for ( int i = 0; i < jumlahPenghuniSaatIni; i++){
        if ( kamar == kos1[i].nomorKamar && kos1[i].status != aktif ) {
            kos1[jumlahPenghuniSaatIni + 1].id = (jumlahPenghuniSaatIni + 1);
            kos1[jumlahPenghuniSaatIni + 1].nomorKamar = kamar;
            strcpy(kos1[jumlahPenghuniSaatIni + 1].nama, Nama);
            strcpy(kos1[jumlahPenghuniSaatIni + 1].noHp, NoHp);
            
            break;
        }
        else{
            printf("gagal");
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