#include "filedata.h"
#include <string.h>

/* -------------------------------------- */
/* Cek apakah file kosong / belum ada     */
/* -------------------------------------- */
int fileKosong(const char *namaFile) {
    FILE *fp = fopen(namaFile, "r");
    if (!fp) return 1;  // file belum ada

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fclose(fp);

    return size == 0;
}

/* -------------------------------------- */
/* Input Data Mahasiswa                   */
/* -------------------------------------- */
void inputMahasiswa() {
    FILE *fp = fopen(FILE_MHS, "a");
    if (!fp) return;

    /* Tulis header kalau file kosong */
    if (fileKosong(FILE_MHS)) {
        fprintf(fp, "NIM,Nama,Prodi,IPK\n");
    }

    Mahasiswa m;

    printf("NIM   : ");
    fgets(m.nim, sizeof(m.nim), stdin);
    m.nim[strcspn(m.nim, "\n")] = 0;

    printf("Nama  : ");
    fgets(m.nama, sizeof(m.nama), stdin);
    m.nama[strcspn(m.nama, "\n")] = 0;

    printf("Prodi : ");
    fgets(m.prodi, sizeof(m.prodi), stdin);
    m.prodi[strcspn(m.prodi, "\n")] = 0;

    printf("IPK   : ");
    scanf("%f", &m.ipk);
    getchar();

    fprintf(fp, "%s,%s,%s,%.2f\n",
            m.nim, m.nama, m.prodi, m.ipk);

    fclose(fp);
    printf("Data mahasiswa disimpan.\n");
}

/* -------------------------------------- */
/* Input Data Mata Kuliah                  */
/* -------------------------------------- */
void inputMataKuliah() {
    FILE *fp = fopen(FILE_MK, "a");
    if (!fp) return;

    if (fileKosong(FILE_MK)) {
        fprintf(fp, "KodeMK,NamaMK,SKS\n");
    }

    MataKuliah mk;

    printf("Kode MK  : ");
    fgets(mk.kode, sizeof(mk.kode), stdin);
    mk.kode[strcspn(mk.kode, "\n")] = 0;

    printf("Nama MK  : ");
    fgets(mk.nama, sizeof(mk.nama), stdin);
    mk.nama[strcspn(mk.nama, "\n")] = 0;

    printf("SKS      : ");
    scanf("%d", &mk.sks);
    getchar();

    fprintf(fp, "%s,%s,%d\n",
            mk.kode, mk.nama, mk.sks);

    fclose(fp);
    printf("Data mata kuliah disimpan.\n");
}

/* -------------------------------------- */
/* Tampilkan Daftar Mata Kuliah            */
/* -------------------------------------- */
void tampilkanDaftarMK() {
    FILE *fp = fopen(FILE_MK, "r");
    if (!fp) {
        printf("Belum ada data mata kuliah.\n");
        return;
    }

    char kode[30], nama[100];
    int sks;

    /* Skip header */
    fscanf(fp, "%*[^\n]\n");

    printf("\n=== DAFTAR MATA KULIAH ===\n");

    while (fscanf(fp, "%[^,],%[^,],%d\n",
                  kode, nama, &sks) == 3) {
        printf("%s - %s - %d SKS\n", kode, nama, sks);
    }

    fclose(fp);
}

/* -------------------------------------- */
/* Validasi NIM                            */
/* -------------------------------------- */
int cekNIM(const char *nim) {
    FILE *fp = fopen(FILE_MHS, "r");
    if (!fp) return 0;

    char fileNIM[30], nama[100], prodi[50];
    float ipk;

    fscanf(fp, "%*[^\n]\n"); // skip header

    while (fscanf(fp, "%[^,],%[^,],%[^,],%f\n",
                  fileNIM, nama, prodi, &ipk) == 4) {
        if (strcmp(fileNIM, nim) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* -------------------------------------- */
/* Validasi Kode MK                        */
/* -------------------------------------- */
int cekKodeMK(const char *kode) {
    FILE *fp = fopen(FILE_MK, "r");
    if (!fp) return 0;

    char fileKode[30], nama[100];
    int sks;

    fscanf(fp, "%*[^\n]\n"); // skip header

    while (fscanf(fp, "%[^,],%[^,],%d\n",
                  fileKode, nama, &sks) == 3) {
        if (strcmp(fileKode, kode) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* -------------------------------------- */
/* Ambil SKS dari Kode MK                  */
/* -------------------------------------- */
int getSKS(const char *kode) {
    FILE *fp = fopen(FILE_MK, "r");
    if (!fp) return -1;

    char fileKode[20], nama[100];
    int sks;

    fscanf(fp, "%*[^\n]\n");

    while (fscanf(fp, "%[^,],%[^,],%d\n",
                  fileKode, nama, &sks) == 3) {
        if (strcmp(fileKode, kode) == 0) {
            fclose(fp);
            return sks;
        }
    }

    fclose(fp);
    return -1;
}

/* -------------------------------------- */
/* Input KRS                                */
/* -------------------------------------- */
void inputKRS() {
    FILE *fp = fopen(FILE_KRS, "a");
    if (!fp) return;

    if (fileKosong(FILE_KRS)) {
        fprintf(fp, "NIM,KodeMK,Semester,SKS\n");
    }

    KRS krs;

    /* Input NIM + Validasi */
    while (1) {
        printf("Masukkan NIM mahasiswa: ");
        fgets(krs.nim, sizeof(krs.nim), stdin);
        krs.nim[strcspn(krs.nim, "\n")] = 0;

        if (cekNIM(krs.nim)) break;
        printf("NIM tidak ditemukan.\n");
    }

    /* Tampilkan daftar MK */
    tampilkanDaftarMK();

    /* Input Kode MK + Validasi */
    while (1) {
        printf("Masukkan kode MK: ");
        fgets(krs.kodeMK, sizeof(krs.kodeMK), stdin);
        krs.kodeMK[strcspn(krs.kodeMK, "\n")] = 0;

        if (cekKodeMK(krs.kodeMK)) break;
        printf("Kode MK tidak ditemukan.\n");
    }

    /* Input Semester */
    printf("Semester: ");
    fgets(krs.semester, sizeof(krs.semester), stdin);
    krs.semester[strcspn(krs.semester, "\n")] = 0;

    /* Ambil SKS otomatis */
    int sks = getSKS(krs.kodeMK);

    fprintf(fp, "%s,%s,%s,%d\n",
            krs.nim, krs.kodeMK, krs.semester, sks);

    fclose(fp);
    printf("Data KRS disimpan.\n");
}
