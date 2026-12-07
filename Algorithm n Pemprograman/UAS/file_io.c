#include "toko.h"

int bacaAngka(const char *prompt, int *hasil) {
    char buf[64], *sisa;
    long val;
    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    buf[strcspn(buf, "\r\n")] = '\0';
    if (buf[0] == '\0') return 0;
    val = strtol(buf, &sisa, 10);
    if (*sisa != '\0') return 0;
    *hasil = (int)val;
    return 1;
}

void bacaTeks(const char *prompt, char *buf, int ukuran) {
    printf("%s", prompt);
    if (fgets(buf, ukuran, stdin)) {
        buf[strcspn(buf, "\r\n")] = '\0';
    } else if (ukuran > 0) {
        buf[0] = '\0';
    }
}

int cariBarang(const struct Barang b[], int n, const char *kode) {
    for (int i = 0; i < n; i++) {
        if (strcmp(b[i].kode, kode) == 0) return i;
    }
    return -1;
}

int loginKasir(const char *namaFile) {
    FILE *fp = fopen(namaFile, "r");
    char userFile[30], passFile[30], userInput[30], passInput[30];

    if (fp == NULL) {
        fp = fopen(namaFile, "w");
        if (fp == NULL) return 1; /* gagal buat file, tetap lanjut */
        fprintf(fp, "kasir;1234\n");
        fclose(fp);
        printf("File kasir dibuat otomatis (default -> user: kasir, pass: 1234)\n");
        fp = fopen(namaFile, "r");
        if (fp == NULL) return 1;
    }

    if (fscanf(fp, "%29[^;];%29s", userFile, passFile) != 2) {
        fclose(fp);
        return 1;
    }
    fclose(fp);

    for (int coba = 1; coba <= 3; coba++) {
        bacaTeks("Username kasir: ", userInput, sizeof(userInput));
        bacaTeks("Password kasir: ", passInput, sizeof(passInput));
        if (strcmp(userInput, userFile) == 0 && strcmp(passInput, passFile) == 0) {
            printf("Login berhasil. Selamat datang, %s!\n", userInput);
            return 1;
        }
        printf("Username atau password salah (%d/3).\n", coba);
    }
    printf("Gagal login 3 kali. Program dihentikan.\n");
    return 0;
}

void muatData(struct Barang b[], int *n, int jual[][HARI]) {
    FILE *fp;
    int jumlah = 0;
    *n = 0;

    for (int i = 0; i < MAX_BARANG; i++)
        for (int j = 0; j < HARI; j++)
            jual[i][j] = 0;

    fp = fopen(FILE_BARANG, "r");
    if (fp != NULL) {
        if (fscanf(fp, "%d\n", &jumlah) == 1) {
            if (jumlah < 0) jumlah = 0;
            if (jumlah > MAX_BARANG) jumlah = MAX_BARANG;
            for (int i = 0; i < jumlah; i++) {
                if (fscanf(fp, "%9[^;];%39[^;];%d;%d\n",
                           b[i].kode, b[i].nama, &b[i].harga, &b[i].stok) == 4) {
                    (*n)++;
                } else {
                    break;
                }
            }
        }
        fclose(fp);
    }

    fp = fopen(FILE_PENJUALAN, "r");
    if (fp != NULL) {
        int m = 0;
        if (fscanf(fp, "%d", &m) == 1) {
            if (m > MAX_BARANG) m = MAX_BARANG;
            for (int i = 0; i < m; i++) {
                for (int j = 0; j < HARI; j++) {
                    if (fscanf(fp, "%d", &jual[i][j]) != 1) jual[i][j] = 0;
                }
            }
        }
        fclose(fp);
    }
}

void simpanData(const struct Barang b[], int n, const int jual[][HARI]) {
    FILE *fp = fopen(FILE_BARANG, "w");
    if (fp != NULL) {
        fprintf(fp, "%d\n", n);
        for (int i = 0; i < n; i++) {
            fprintf(fp, "%s;%s;%d;%d\n", b[i].kode, b[i].nama, b[i].harga, b[i].stok);
        }
        fclose(fp);
    }

    fp = fopen(FILE_PENJUALAN, "w");
    if (fp != NULL) {
        fprintf(fp, "%d\n", n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < HARI; j++) {
                fprintf(fp, "%d%s", jual[i][j], (j < HARI - 1) ? " " : "");
            }
            fprintf(fp, "\n");
        }
        fclose(fp);
    }
}

int ambilIdBerikutnya(const char *namaFile) {
    FILE *fp = fopen(namaFile, "r");
    struct Transaksi t;
    int maxId = 0;
    if (fp == NULL) return 1;

    while (fscanf(fp, "%d;%9[^;];%d;%d;%d\n",
                  &t.idTransaksi, t.kodeBarang, &t.jumlah, &t.total, &t.hari) == 5) {
        if (t.idTransaksi > maxId) maxId = t.idTransaksi;
    }
    fclose(fp);
    return maxId + 1;
}

void simpanRiwayat(const char *namaFile, const struct Transaksi *t) {
    FILE *fp = fopen(namaFile, "a");
    if (fp == NULL) return;
    fprintf(fp, "%d;%s;%d;%d;%d\n", t->idTransaksi, t->kodeBarang, t->jumlah, t->total, t->hari);
    fclose(fp);
}