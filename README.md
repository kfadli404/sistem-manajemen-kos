# Sistem Manajemen Kos-kosan

Tugas Besar Praktikum Dasar Pemrograman (masih dalam pengerjaan).

Program konsol berbahasa C untuk mengelola kos-kosan. Data disimpan ke file
teks (`kamar.txt`, `penghuni.txt`, `pembayaran.txt`, `keluhan.txt`) yang
dibuat otomatis saat data pertama kali disimpan.

## Cara Kerja Program

1. Jalankan program, muncul menu utama (Kamar, Penghuni, Pembayaran, Keluhan, Pencarian, Laporan).
2. Pilih angka menu, lalu pilih aksi di submenu. Pilih 0 untuk kembali.
3. Program dipakai oleh pengelola kos: admin mencatat kamar, penghuni, pembayaran, dan keluhan.
4. Semua data disimpan ke file `.txt`, jadi tetap ada setelah program ditutup.
   Setiap baris berisi satu data dengan kolom yang dipisahkan tab.
   File `.dat` dari versi sebelumnya akan dimigrasikan saat pertama kali dibaca.

Urutan penggunaan yang disarankan: tambah kamar -> tambah penghuni -> catat pembayaran -> catat keluhan -> lihat laporan.

## Cara Kompilasi dan Menjalankan (Windows)

Kompilasi:

```
gcc *.c -o kos
```

Jalankan:

```
.\kos.exe
```

## Struktur File

- `kos.h`: struct, konstanta, dan prototipe fungsi
- `main.c`: menu utama
- `utils.c`: fungsi bantu input dan simpan/muat data
- `kamar.c`, `penghuni.c`, `pembayaran.c`, `keluhan.c`, `pencarian.c`, `laporan.c`: tiap fitur

## Fitur

1. **Kamar**: tambah, ubah, hapus, dan daftar kamar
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

| Fitur            | File                     | Anggota |
| ---------------- | ------------------------ | ------- |
| Kamar            | `kamar.c`                | Radit   |
| Penghuni         | `penghuni.c`             | Jendra  |
| Pembayaran       | `pembayaran.c`           | Angel   |
| Keluhan          | `keluhan.c`              | Khairul |
| Pencarian        | `pencarian.c`            | Hamizan |
| Laporan + README | `laporan.c`, `README.md` | Martin  |

File bersama (`main.c`, `kos.h`, `utils.c`) dijaga oleh ketua.

## Catatan

- Laporan membaca `kamar.txt`, `penghuni.txt`, dan `pembayaran.txt`, jadi
  isinya baru muncul setelah fitur Kamar, Penghuni, dan Pembayaran dipakai.
- Penunggak adalah penghuni dengan status `nunggak`.
