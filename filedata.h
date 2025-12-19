#ifndef FILEDATA_H
#define FILEDATA_H

#include <stdio.h>

#define FILE_MHS "mahasiswa.csv"
#define FILE_MK  "matakuliah.csv"
#define FILE_KRS "krs.csv"

typedef struct {
    char nim[20];
    char nama[100];
    char prodi[50];
    float ipk;
} Mahasiswa;

typedef struct {
    char kode[20];
    char nama[100];
    int sks;
} MataKuliah;

typedef struct {
    char nim[20];
    char kodeMK[20];
    char semester[10];
} KRS;

/* Cek file kosong */
int fileKosong(const char *namaFile);

/* Input */
void inputMahasiswa();
void inputMataKuliah();
void inputKRS();

/* Helpers */
void tampilkanDaftarMK();
int cekNIM(const char *nim);
int cekKodeMK(const char *kode);
int getSKS(const char *kode);

#endif
