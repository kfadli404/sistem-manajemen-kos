/*2. Nama: Jendra
File: penghuni.c
Fitur: check-in, check-out, daftar penghuni
Materi: input string, struct, pointer (ubah status kamar), file handling*/
// #include "kos.h"
#include <stdio.h>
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

void tampilkanTambah(){

    //untuk mengecek kapasitas penghuni saat ini
    int jumlahPenghuniSaatIni = ( sizeof(kos1) / sizeof(kos1[0]) );

    //untuk mengetahui ingin menambahkan penghuni ke berapa (sementara aja nanti di ganti)
    int penghuniKe;
    printf("penghuni ke- (tidak boleh kurang dari %d):\t", jumlahPenghuniSaatIni);
    scanf("%d",&penghuniKe);

    //nah gak tau menjelaskannya. intinya ini logika ngecek penghuni no berapa ada atau gak. kalau gak isi lah
    if ( penghuniKe > jumlahPenghuniSaatIni && penghuniKe < MAKSIMAL_PENGHUNI ){
        printf("no kamar:\t");
        scanf("%3s", kos1[penghuniKe].nomorKamar);

        printf("nama (format: jendra_winata):\t");
        scanf("%49s", kos1[penghuniKe].nama);

        printf("nomor hp:\t");
        scanf("%19s", kos1[penghuniKe].noHp);

        printf("status penghuni (keluar, aktfi, nunggak, atau demo):\t");
        scanf("%d", &kos1[penghuniKe].status);

        printf("tanggal masuk (format: tanggal bulan tahun):\t");
        scanf("%d %d %d", &kos1[penghuniKe].Masuk.tanggal, &kos1[penghuniKe].Masuk.bulan, &kos1[penghuniKe].Masuk.tahun);
        
        printf("tanggal masuk (format: tanggal bulan tahun):\t");
        scanf("%d %d %d", &kos1[penghuniKe].Berakhir.tanggal, &kos1[penghuniKe].Berakhir.bulan, &kos1[penghuniKe].Berakhir.tahun);

    } 
    //ini kalau penghuni nya kurang dari penghuni yang sudah ada maka ini jalan
    else if ( penghuniKe < jumlahPenghuniSaatIni ) printf("sudah ada penghuni nya");
    //ini kalau di ketik nya penghuni = -10 atau gak lebih dari kapasitas kos = 50
    else printf("tidak boleh kurang dari 1 atau negatif! dan tidak melebihi %d", MAKSIMAL_PENGHUNI);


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
            tampilkanTambah();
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