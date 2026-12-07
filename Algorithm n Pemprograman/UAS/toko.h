#ifndef TOKO_H
#define TOKO_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BARANG 20
#define HARI 7
#define MIN_ITEM_DISKON 5
#define PERSEN_DISKON 10

#define FILE_BARANG "barang.txt"
#define FILE_PENJUALAN "penjualan.txt"
#define FILE_RIWAYAT "riwayat_transaksi.txt"
#define FILE_LAPORAN "laporan_mingguan.txt"
#define FILE_KASIR "kasir.txt"

struct Barang {
    char kode[10];
    char nama[40];
    int harga;
    int stok;
};

struct Transaksi {
    int idTransaksi;
    char kodeBarang[10];
    int jumlah;
    int total;
    int hari;
};

/* Utilitas & Login */
int bacaAngka(const char *prompt, int *hasil);
void bacaTeks(const char *prompt, char *buf, int ukuran);
int loginKasir(const char *namaFile);
int cariBarang(const struct Barang b[], int n, const char *kode);

/* Modul D: File */
void muatData(struct Barang b[], int *n, int jual[][HARI]);
void simpanData(const struct Barang b[], int n, const int jual[][HARI]);
int ambilIdBerikutnya(const char *namaFile);
void simpanRiwayat(const char *namaFile, const struct Transaksi *t);

/* Modul A + Bonus Hapus Barang */
void tambahBarang(struct Barang b[], int *n, int jual[][HARI]);
void tampilBarang(const struct Barang b[], int n);
void cariBarangMenu(const struct Barang b[], int n);
void ubahBarang(struct Barang b[], int n);
void hapusBarang(struct Barang b[], int *n, int jual[][HARI]);
void menuBarang(struct Barang b[], int *n, int jual[][HARI]);

/* Modul B + Bonus Diskon Otomatis */
void transaksiPenjualan(struct Barang b[], int n, int jual[][HARI]);

/* Modul C + Bonus 3 Barang Terlaris */
void laporanMingguan(const struct Barang b[], int n, const int jual[][HARI]);

#endif