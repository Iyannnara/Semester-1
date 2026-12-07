#include "toko.h"

void tambahBarang(struct Barang b[], int *n, int jual[][HARI]) {
    struct Barang baru;
    if (*n >= MAX_BARANG) {
        printf("Stok penuh (maks %d).\n", MAX_BARANG);
        return;
    }

    while (1) {
        bacaTeks("Kode barang: ", baru.kode, sizeof(baru.kode));
        if (baru.kode[0] == '\0') printf("Kode tidak boleh kosong.\n");
        else if (cariBarang(b, *n, baru.kode) != -1) printf("Kode sudah dipakai.\n");
        else break;
    }

    bacaTeks("Nama barang: ", baru.nama, sizeof(baru.nama));
    if (baru.nama[0] == '\0') strcpy(baru.nama, "Barang Tanpa Nama");

    while (!bacaAngka("Harga: ", &baru.harga) || baru.harga < 0)
        printf("Harga harus angka >= 0.\n");

    while (!bacaAngka("Stok: ", &baru.stok) || baru.stok < 0)
        printf("Stok harus angka >= 0.\n");

    b[(*n)++] = baru;
    for (int j = 0; j < HARI; j++) jual[*n - 1][j] = 0;
    printf("Barang ditambahkan.\n");
}

void tampilBarang(const struct Barang b[], int n) {
    if (n == 0) {
        printf("Belum ada barang.\n");
        return;
    }
    printf("\nNo | Kode      | Nama Barang                    | Harga      | Stok\n");
    printf("---------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-2d | %-9s | %-30s | %-10d | %-4d\n",
               i + 1, b[i].kode, b[i].nama, b[i].harga, b[i].stok);
    }
}

void cariBarangMenu(const struct Barang b[], int n) {
    char kode[10];
    bacaTeks("Cari kode barang: ", kode, sizeof(kode));
    int idx = cariBarang(b, n, kode);
    if (idx == -1) printf("Barang tidak ditemukan.\n");
    else printf("%s | %s | Rp%d | Stok: %d\n", b[idx].kode, b[idx].nama, b[idx].harga, b[idx].stok);
}

void ubahBarang(struct Barang b[], int n) {
    char kode[10];
    int pilih, nilai;
    bacaTeks("Kode barang yang diubah: ", kode, sizeof(kode));
    int idx = cariBarang(b, n, kode);
    if (idx == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }

    printf("1. Ubah Harga | 2. Ubah Stok\n");
    if (!bacaAngka("Pilih: ", &pilih)) return;

    if (pilih == 1) {
        while (!bacaAngka("Harga baru: ", &nilai) || nilai < 0)
            printf("Harga harus angka >= 0.\n");
        b[idx].harga = nilai;
    } else if (pilih == 2) {
        while (!bacaAngka("Stok baru: ", &nilai) || nilai < 0)
            printf("Stok harus angka >= 0.\n");
        b[idx].stok = nilai;
    }
    printf("Data barang diperbarui.\n");
}

void hapusBarang(struct Barang b[], int *n, int jual[][HARI]) {
    char kode[10];
    bacaTeks("Kode barang yang dihapus: ", kode, sizeof(kode));
    int idx = cariBarang(b, *n, kode);
    if (idx == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }

    for (int i = idx; i < *n - 1; i++) {
        b[i] = b[i + 1];
        for (int j = 0; j < HARI; j++) jual[i][j] = jual[i + 1][j];
    }
    (*n)--;
    for (int j = 0; j < HARI; j++) jual[*n][j] = 0;
    printf("Barang berhasil dihapus.\n");
}

void menuBarang(struct Barang b[], int *n, int jual[][HARI]) {
    int p = -1;
    do {
        printf("\n--- KELOLA BARANG ---\n");
        printf("1. Tambah | 2. Tampil | 3. Cari | 4. Ubah | 5. Hapus | 0. Kembali\n");
        if (!bacaAngka("Pilih: ", &p)) {
            printf("Input harus angka.\n");
            p = -1;
            continue;
        }
        if (p == 1) tambahBarang(b, n, jual);
        else if (p == 2) tampilBarang(b, *n);
        else if (p == 3) cariBarangMenu(b, *n);
        else if (p == 4) ubahBarang(b, *n);
        else if (p == 5) hapusBarang(b, n, jual);
    } while (p != 0);
}

void transaksiPenjualan(struct Barang b[], int n, int jual[][HARI]) {
    struct Transaksi keranjang[MAX_BARANG];
    int m = 0, hari = 0, id = ambilIdBerikutnya(FILE_RIWAYAT);
    int totalItem = 0, subtotalAwal = 0, diskon = 0, totalBayar = 0, bayar = 0;
    char lagi[8];

    if (n == 0) {
        printf("Data barang kosong.\n");
        return;
    }

    while (!bacaAngka("Hari transaksi (1-7): ", &hari) || hari < 1 || hari > HARI)
        printf("Masukkan angka 1 sampai 7.\n");

    do {
        char kode[10];
        int jml;
        bacaTeks("Kode barang: ", kode, sizeof(kode));
        int idx = cariBarang(b, n, kode);

        if (idx == -1) {
            printf("Kode tidak ditemukan.\n");
        } else if (!bacaAngka("Jumlah beli: ", &jml) || jml <= 0) {
            printf("Jumlah harus > 0.\n");
        } else if (jml > b[idx].stok) {
            printf("Stok tidak cukup (sisa %d). Item batal.\n", b[idx].stok);
        } else {
            int sub = b[idx].harga * jml;
            b[idx].stok -= jml;
            jual[idx][hari - 1] += jml;

            struct Transaksi t = {id, "", jml, sub, hari};
            strcpy(t.kodeBarang, b[idx].kode);
            simpanRiwayat(FILE_RIWAYAT, &t);

            if (m < MAX_BARANG) keranjang[m++] = t;
            totalItem += jml;
            subtotalAwal += sub;
            printf("Masuk keranjang: %s x%d = Rp%d\n", b[idx].nama, jml, sub);
        }

        bacaTeks("Tambah barang lagi? (y/n): ", lagi, sizeof(lagi));
    } while (lagi[0] == 'y' || lagi[0] == 'Y');

    if (m == 0) {
        printf("Tidak ada barang terjual.\n");
        return;
    }

    /* Bonus: diskon otomatis jika total unit >= MIN_ITEM_DISKON */
    if (totalItem >= MIN_ITEM_DISKON) {
        diskon = (subtotalAwal * PERSEN_DISKON) / 100;
    }
    totalBayar = subtotalAwal - diskon;

    while (!bacaAngka("Uang bayar: ", &bayar) || bayar < totalBayar)
        printf("Uang bayar minimal Rp%d.\n", totalBayar);

    printf("\n=== STRUK TRANSAKSI #%d (Hari %d) ===\n", id, hari);
    for (int i = 0; i < m; i++) {
        int idx = cariBarang(b, n, keranjang[i].kodeBarang);
        const char *nama = (idx != -1) ? b[idx].nama : keranjang[i].kodeBarang;
        printf("- %s x%d = Rp%d\n", nama, keranjang[i].jumlah, keranjang[i].total);
    }
    printf("Subtotal : Rp%d\n", subtotalAwal);
    if (diskon > 0) printf("Diskon   : -Rp%d (%d%%, beli >= %d item)\n", diskon, PERSEN_DISKON, MIN_ITEM_DISKON);
    printf("Total    : Rp%d\n", totalBayar);
    printf("Bayar    : Rp%d\n", bayar);
    printf("Kembali  : Rp%d\n", bayar - totalBayar);
}

void laporanMingguan(const struct Barang b[], int n, const int jual[][HARI]) {
    int totBarang[MAX_BARANG] = {0}, totHari[HARI] = {0}, pendHari[HARI] = {0}, pendMinggu = 0;
    int urutan[MAX_BARANG];
    FILE *fp = fopen(FILE_LAPORAN, "w");

    if (n == 0) {
        printf("Belum ada data.\n");
        if (fp) fclose(fp);
        return;
    }

    for (int i = 0; i < n; i++) {
        urutan[i] = i;
        for (int j = 0; j < HARI; j++) {
            totBarang[i] += jual[i][j];
            totHari[j] += jual[i][j];
            pendHari[j] += jual[i][j] * b[i].harga;
        }
        pendMinggu += totBarang[i] * b[i].harga;
    }

    printf("\n=== MATRIKS PENJUALAN ===\nBarang             | H1 H2 H3 H4 H5 H6 H7 | Total\n");
    if (fp) fprintf(fp, "=== LAPORAN MINGGUAN ===\nBarang             | H1 H2 H3 H4 H5 H6 H7 | Total\n");

    for (int i = 0; i < n; i++) {
        printf("%-18.18s | ", b[i].nama);
        if (fp) fprintf(fp, "%-18.18s | ", b[i].nama);
        for (int j = 0; j < HARI; j++) {
            printf("%2d ", jual[i][j]);
            if (fp) fprintf(fp, "%2d ", jual[i][j]);
        }
        printf("| %5d\n", totBarang[i]);
        if (fp) fprintf(fp, "| %5d\n", totBarang[i]);
    }

    printf("Total/Hari         | ");
    if (fp) fprintf(fp, "Total/Hari         | ");
    for (int j = 0; j < HARI; j++) {
        printf("%2d ", totHari[j]);
        if (fp) fprintf(fp, "%2d ", totHari[j]);
    }
    printf("|\n");
    if (fp) fprintf(fp, "|\n");

    printf("\nPendapatan per Hari:\n");
    for (int j = 0; j < HARI; j++) {
        printf("Hari %d: Rp%d\n", j + 1, pendHari[j]);
        if (fp) fprintf(fp, "Hari %d: Rp%d\n", j + 1, pendHari[j]);
    }
    printf("Total Pendapatan 1 Minggu: Rp%d\n", pendMinggu);
    if (fp) fprintf(fp, "Total Pendapatan 1 Minggu: Rp%d\n", pendMinggu);

    /* Bonus: urutkan 3 barang terlaris */
    for (int i = 0; i < n - 1; i++) {
        for (int k = i + 1; k < n; k++) {
            if (totBarang[urutan[k]] > totBarang[urutan[i]]) {
                int tmp = urutan[i];
                urutan[i] = urutan[k];
                urutan[k] = tmp;
            }
        }
    }

    int batasTop = (n < 3) ? n : 3;
    printf("\nTop %d Barang Terlaris:\n", batasTop);
    if (fp) fprintf(fp, "\nTop %d Barang Terlaris:\n", batasTop);
    for (int i = 0; i < batasTop; i++) {
        int idx = urutan[i];
        printf("%d. %s (%d unit)\n", i + 1, b[idx].nama, totBarang[idx]);
        if (fp) fprintf(fp, "%d. %s (%d unit)\n", i + 1, b[idx].nama, totBarang[idx]);
    }

    printf("\nStok Menipis (< 5):\n");
    if (fp) fprintf(fp, "\nStok Menipis (< 5):\n");
    int ada = 0;
    for (int i = 0; i < n; i++) {
        if (b[i].stok < 5) {
            printf("- %s (sisa %d)\n", b[i].nama, b[i].stok);
            if (fp) fprintf(fp, "- %s (sisa %d)\n", b[i].nama, b[i].stok);
            ada = 1;
        }
    }
    if (!ada) {
        printf("- Tidak ada\n");
        if (fp) fprintf(fp, "- Tidak ada\n");
    }

    if (fp) {
        fclose(fp);
        printf("\nDiekspor ke %s\n", FILE_LAPORAN);
    }
}