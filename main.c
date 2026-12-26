#include <conio.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define DATA_FILE   "inventory.txt"
#define MAX_ITEM    200
#define MAX_NAMA    64
#define MAX_DESK    128
#define JML_KELOMPOK 5

#define KEY_ENTER 13
#define KEY_ESC   27
#define KEY_UP    72
#define KEY_DOWN  80

static const char *KELOMPOK[JML_KELOMPOK] = {
    "Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"
};

typedef struct {
    int kelompok;
    char nama[MAX_NAMA];
    char deskripsi[MAX_DESK];
    long harga;
} Item;

typedef struct {
    Item data[MAX_ITEM];
    int jumlah;
} Inventory;

/* ===================== STORAGE (SRP: File Teks) ===================== */

static int cari_kelompok(const char *nama) {
    for (int i = 0; i < JML_KELOMPOK; i++) {
        const char *a = nama, *b = KELOMPOK[i];
        while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
            a++;
            b++;
        }
        if (*a == '\0' && *b == '\0') return i;
    }
    return -1;
}

static void muat_data(Inventory *inv) {
    inv->jumlah = 0;
    FILE *fp = fopen(DATA_FILE, "r");
    if (!fp) return;

    char baris[256], nama_kel[32];
    Item it;
    while (inv->jumlah < MAX_ITEM && fgets(baris, sizeof(baris), fp)) {
        if (sscanf(baris, "%31[^|]|%63[^|]|%127[^|]|%ld",
                   nama_kel, it.nama, it.deskripsi, &it.harga) == 4) {
            it.kelompok = cari_kelompok(nama_kel);
            if (it.kelompok >= 0 && it.harga >= 0) {
                inv->data[inv->jumlah++] = it;
            }
        }
    }
    fclose(fp);
}

static void simpan_data(const Inventory *inv) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (!fp) {
        printf("\n[!] Gagal menyimpan ke %s\n", DATA_FILE);
        return;
    }
    for (int i = 0; i < inv->jumlah; i++) {
        const Item *it = &inv->data[i];
        fprintf(fp, "%s|%s|%s|%ld\n",
                KELOMPOK[it->kelompok], it->nama, it->deskripsi, it->harga);
    }
    fclose(fp);
}

/* ===================== UI & INPUT (DRY) ===================== */

static void set_sorot(bool aktif) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, aktif ? 0x70 : 0x07);
}

static void jeda(void) {
    printf("\nTekan sembarang tombol untuk kembali...");
    _getch();
}

static int pilih_menu(const char *judul, const char *const *opsi,
                      const char *pintasan, int jumlah, bool bisa_batal) {
    int aktif = 0;
    for (;;) {
        system("cls");
        printf("=== %s ===\n\n", judul);
        for (int i = 0; i < jumlah; i++) {
            set_sorot(i == aktif);
            printf(" %s %-40s\n", (i == aktif) ? ">" : " ", opsi[i]);
        }
        set_sorot(false);
        printf("\n[Panah Atas/Bawah] Geser | [Enter] Pilih");
        if (pintasan)   printf(" | [Huruf] Pintasan");
        if (bisa_batal) printf(" | [Esc] Batal");
        printf("\n");

        int ch = _getch();
        if (ch == 0 || ch == 224) {
            int panah = _getch();
            if (panah == KEY_UP)   aktif = (aktif - 1 + jumlah) % jumlah;
            if (panah == KEY_DOWN) aktif = (aktif + 1) % jumlah;
        } else if (ch == KEY_ENTER) {
            return aktif;
        } else if (ch == KEY_ESC && bisa_batal) {
            return -1;
        } else if (pintasan) {
            char k = (char)tolower((unsigned char)ch);
            for (int i = 0; i < jumlah; i++) {
                if (tolower((unsigned char)pintasan[i]) == k) return i;
            }
        }
    }
}

static void baca_teks(const char *prompt, char *buf, int ukuran, bool boleh_kosong) {
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buf, ukuran, stdin)) {
            buf[0] = '\0';
            return;
        }
        if (!strchr(buf, '\n')) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        }
        buf[strcspn(buf, "\r\n")] = '\0';
        for (int i = 0; buf[i]; i++) {
            if (buf[i] == '|') buf[i] = '-';
        }
        if (buf[0] != '\0' || boleh_kosong) return;
        printf("[!] Tidak boleh kosong.\n");
    }
}

static bool baca_harga(const char *prompt, long *hasil, bool boleh_kosong) {
    char buf[32], ekstra;
    for (;;) {
        baca_teks(prompt, buf, sizeof(buf), true);
        if (buf[0] == '\0') {
            if (boleh_kosong) return false;
            printf("[!] Harga tidak boleh kosong.\n");
            continue;
        }
        long val;
        if (sscanf(buf, "%ld %c", &val, &ekstra) == 1 && val >= 0) {
            *hasil = val;
            return true;
        }
        printf("[!] Masukkan angka harga yang valid (>= 0).\n");
    }
}

static int pilih_item(const Inventory *inv, const char *judul) {
    if (inv->jumlah == 0) {
        system("cls");
        printf("=== %s ===\n\nBelum ada data.\n", judul);
        jeda();
        return -1;
    }

    char label[MAX_ITEM][100];
    const char *opsi[MAX_ITEM];
    int peta[MAX_ITEM], n = 0;

    for (int k = 0; k < JML_KELOMPOK; k++) {
        for (int i = 0; i < inv->jumlah; i++) {
            if (inv->data[i].kelompok == k) {
                snprintf(label[n], sizeof(label[n]), "[%s] %s (Rp %ld)",
                         KELOMPOK[k], inv->data[i].nama, inv->data[i].harga);
                opsi[n] = label[n];
                peta[n] = i;
                n++;
            }
        }
    }

    int idx = pilih_menu(judul, opsi, NULL, n, true);
    return (idx < 0) ? -1 : peta[idx];
}

/* ===================== FITUR UTAMA (SRP) ===================== */

static void tambah_data(Inventory *inv) {
    if (inv->jumlah >= MAX_ITEM) {
        system("cls");
        printf("[!] Data sudah penuh.\n");
        jeda();
        return;
    }

    int kel = pilih_menu("TAMBAH DATA - PILIH KELOMPOK", KELOMPOK, NULL, JML_KELOMPOK, true);
    if (kel < 0) return;

    Item it = { .kelompok = kel };
    system("cls");
    printf("=== TAMBAH DATA (%s) ===\n\n", KELOMPOK[kel]);
    baca_teks("Nama Menu      : ", it.nama, sizeof(it.nama), false);
    baca_teks("Deskripsi Menu : ", it.deskripsi, sizeof(it.deskripsi), false);
    baca_harga("Harga (Rp)     : ", &it.harga, false);

    inv->data[inv->jumlah++] = it;
    simpan_data(inv);
    printf("\n[OK] Data berhasil ditambahkan.\n");
    jeda();
}

static void ubah_data(Inventory *inv) {
    int idx = pilih_item(inv, "UBAH DATA - PILIH ITEM");
    if (idx < 0) return;

    Item *it = &inv->data[idx];
    char buf[MAX_DESK];
    long harga_baru;

    system("cls");
    printf("=== UBAH DATA (%s) ===\n", KELOMPOK[it->kelompok]);
    printf("Nama      : %s\n", it->nama);
    printf("Deskripsi : %s\n", it->deskripsi);
    printf("Harga     : Rp %ld\n", it->harga);
    printf("\n(Tekan Enter jika tidak ingin mengubah)\n\n");

    baca_teks("Nama Baru      : ", buf, sizeof(it->nama), true);
    if (buf[0] != '\0') strcpy(it->nama, buf);

    baca_teks("Deskripsi Baru : ", buf, sizeof(it->deskripsi), true);
    if (buf[0] != '\0') strcpy(it->deskripsi, buf);

    if (baca_harga("Harga Baru(Rp) : ", &harga_baru, true)) {
        it->harga = harga_baru;
    }

    simpan_data(inv);
    printf("\n[OK] Data berhasil diubah.\n");
    jeda();
}

static void hapus_data(Inventory *inv) {
    int idx = pilih_item(inv, "HAPUS DATA - PILIH ITEM");
    if (idx < 0) return;

    const Item *it = &inv->data[idx];
    char jawab[8];
    system("cls");
    printf("=== HAPUS DATA ===\n\n");
    printf("Hapus [%s] %s (Rp %ld)?\n", KELOMPOK[it->kelompok], it->nama, it->harga);
    baca_teks("Konfirmasi (y/n): ", jawab, sizeof(jawab), true);

    if (tolower((unsigned char)jawab[0]) == 'y') {
        for (int i = idx; i < inv->jumlah - 1; i++) {
            inv->data[i] = inv->data[i + 1];
        }
        inv->jumlah--;
        simpan_data(inv);
        printf("\n[OK] Data berhasil dihapus.\n");
    } else {
        printf("\nPenghapusan dibatalkan.\n");
    }
    jeda();
}

static void tampilkan_data(const Inventory *inv) {
    system("cls");
    printf("=== DAFTAR INVENTORY TOKO BANGUNAN ===\n");

    for (int k = 0; k < JML_KELOMPOK; k++) {
        printf("\n[%s]\n", KELOMPOK[k]);
        int no = 0;
        for (int i = 0; i < inv->jumlah; i++) {
            const Item *it = &inv->data[i];
            if (it->kelompok == k) {
                printf("  %d. %s - Rp %ld\n     %s\n", ++no, it->nama, it->harga, it->deskripsi);
            }
        }
        if (no == 0) printf("  (Kosong)\n");
    }
    jeda();
}

/* ===================== MAIN ===================== */

int main(void) {
    const char *menu_utama[5] = {
        "T (Tambah Data)",
        "U (Ubah Data)",
        "H (Hapus Data)",
        "L (Tampilkan Data)",
        "K (Keluar)"
    };
    const char pintasan[5] = {'t', 'u', 'h', 'l', 'k'};

    Inventory inv;
    muat_data(&inv);

    for (;;) {
        int pilih = pilih_menu("TOKO BANGUNAN", menu_utama, pintasan, 5, false);
        switch (pilih) {
            case 0: tambah_data(&inv);    break;
            case 1: ubah_data(&inv);      break;
            case 2: hapus_data(&inv);     break;
            case 3: tampilkan_data(&inv); break;
            case 4:
                system("cls");
                printf("Terima kasih.\n");
                return 0;
        }
    }
}
