#include "toko.h"

int main(void) {
    struct Barang barang[MAX_BARANG];
    int jumlahBarang = 0;
    int penjualan[MAX_BARANG][HARI];
    int menu = -1;

    if (!loginKasir(FILE_KASIR)) return 0;

    muatData(barang, &jumlahBarang, penjualan);

    do {
        printf("\n===== TOKO SEJAHTERA =====\n");
        printf("1. Kelola Barang\n");
        printf("2. Transaksi Penjualan\n");
        printf("3. Laporan Mingguan\n");
        printf("4. Simpan Data\n");
        printf("0. Keluar (simpan otomatis)\n");

        if (!bacaAngka("Pilih menu: ", &menu)) {
            printf("Input harus berupa angka.\n");
            menu = -1;
            continue;
        }

        if (menu == 1) menuBarang(barang, &jumlahBarang, penjualan);
        else if (menu == 2) transaksiPenjualan(barang, jumlahBarang, penjualan);
        else if (menu == 3) laporanMingguan(barang, jumlahBarang, penjualan);
        else if (menu == 4) {
            simpanData(barang, jumlahBarang, penjualan);
            printf("Data disimpan.\n");
        } else if (menu == 0) {
            simpanData(barang, jumlahBarang, penjualan);
            printf("Data tersimpan otomatis. Sampai jumpa!\n");
        } else {
            printf("Menu tidak valid.\n");
        }
    } while (menu != 0);

    return 0;
}