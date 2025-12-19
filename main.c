#include <stdio.h>
#include "filedata.h"

int main() {
    int pilih;

    while (1) {
        printf("\n=== MENU AKADEMIK ===\n");
        printf("1. Input Mahasiswa\n");
        printf("2. Input Mata Kuliah\n");
        printf("3. Input KRS\n");
        printf("4. Keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilih);
        getchar();

        if (pilih == 1) inputMahasiswa();
        else if (pilih == 2) inputMataKuliah();
        else if (pilih == 3) inputKRS();
        else if (pilih == 4) break;
        else printf("Pilihan salah!\n");
    }

    return 0;
}