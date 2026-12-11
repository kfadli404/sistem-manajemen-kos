# Sistem Manajemen Kos-kosan

Tugas Besar Praktikum Dasar Pemrograman (masih dalam pengerjaan).

Program konsol berbahasa C untuk mengelola kos-kosan. Data disimpan ke file
biner (`kamar.dat`, `penghuni.dat`, `pembayaran.dat`, `keluhan.dat`) yang
dibuat otomatis saat data pertama kali disimpan.

## Cara Kompilasi dan Menjalankan (Windows)

Kompilasi:

```
gcc *.c -o kos
```

Jalankan:

```
.\kos.exe
```

## Fitur

1. **Kamar**: tambah, ubah, hapus kamar, denah per lantai
2. **Penghuni**: check-in, check-out, daftar penghuni
3. **Pembayaran**: hitung tagihan, denda, kembalian, cetak struk (`struk_pembayaran.txt`)
4. **Keluhan**: lapor kerusakan, ubah status, daftar keluhan
5. **Pencarian & Urutkan**: cari dan urutkan penghuni
6. **Laporan**:
   - total pemasukan (dipisah sewa dan denda)
   - daftar penunggak
   - kamar terisi dan persentase hunian
   - ekspor laporan ke `laporan.txt`

## Pembagian Tugas

| Fitur | File | Anggota |
|-------|------|---------|
| Kamar | `kamar.c` | - |
| Penghuni | `penghuni.c` | Jendra |
| Pembayaran | `pembayaran.c` | Angel |
| Keluhan | `keluhan.c` | Khairul |
| Pencarian | `pencarian.c` | Hamizan |
| Laporan + README | `laporan.c`, `README.md` | Martin |

File bersama (`main.c`, `kos.h`, `utils.c`) dijaga oleh ketua.

## Catatan

- Laporan membaca `kamar.dat`, `penghuni.dat`, dan `pembayaran.dat`, jadi
  isinya baru muncul setelah fitur Kamar, Penghuni, dan Pembayaran dipakai.
- Penunggak adalah penghuni dengan status `nunggak`.
