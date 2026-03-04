#include <stdio.h>    //buat input/output printf, scanf, fopen, fprintf, dll
#include <string.h>   //buat urusan string strcspn, sprintf
#include <ctype.h>    //buat cek karakter isdigit, tolower
#include <stdlib.h>   //uat konversi atoi


//ini struct buat data mapel
typedef struct {
    char nama[30];   //array char (string) buat nama mapel
    int kkm;         //int (bilangan bulat) buat kkm mapel
} Mapel;

//ini struct buat data siswa
typedef struct {
    char nama[100];     //string (char array)
    char nisn[100];     //string juga, sengaja char biar gampang validasi "angka semua"
    char kelas[100];    //string
    char sekolah[100];  //string
    int nilai[5];       //array int buat 5 nilai mapel
} Siswa;


//procedure
void cut(char s[]) {
    s[strcspn(s, "\n")] = 0;   //hapus enter dari fgets (ganti '\n' jadi '\0')
}

//function
//dipakai buat validasi input biar harus angka semua
int angka(char s[]) {
    if (s[0] == 0) return 0;           //kalau kosong, anggap bukan angka
    for (int i = 0; s[i]; i++)         //loop tiap karakter
        if (!isdigit((unsigned char)s[i])) return 0; // kalau ada bukan angka gagal
    return 1;                          //kalau lolos semua sukses
}

//procedure
void teks(char *p, char out[], int n) {
    printf("%s", p);        //tampilkan teks
    fgets(out, n, stdin);   //ambil input
    cut(out);               //buang '\n'
}

//function
int inputNilai(char *mapel) {
    char b[30];  //buffer input (string)
    int x;       //hasil konversi ke int

    while (1) {  //while di sini buat "ulang sampai input bener"
        printf("Masukkan nilai %s (0-100): ", mapel);
        fgets(b, sizeof(b), stdin);
        cut(b);

        if (!angka(b)) {              //validasi: harus angka
            printf("Harus angka!\n");
            continue;
        }

        x = atoi(b);                  //ubah string ke int
        if (x < 0 || x > 100) {       //validasi range
            printf("Harus 0-100!\n");
            continue;
        }
        return x;                     //kalau valid, keluar function bawa nilai x
    }
}

int main() {
    //array struct untuk 5 mapel
    Mapel m[5] = {
        {"Web",76},
        {"Mobile",76},
        {"Basis Data",76},
        {"PBO",76},
        {"Kewirausahaan",79}
    };

    //variabel struct siswa
    Siswa s;

    //tabel kkm
    printf("========================================\n");
    printf("DAFTAR NILAI PELAJARAN DAN KKM\n");
    printf("========================================\n");
    printf("| No | Mapel              | KKM |\n");
    printf("========================================\n");

    //loop for untuk ngulang tampilan 5 mapel
    for (int i = 0; i < 5; i++)
        printf("| %-2d | %-18s | %-3d |\n", i + 1, m[i].nama, m[i].kkm);

    printf("========================================\n\n");

    //input identitas
    teks("Masukkan Nama    : ", s.nama, 100);

    //while dan validasi nisn harus angka semua
    while (1) {
        teks("Masukkan NISN    : ", s.nisn, 100);
        if (angka(s.nisn)) break;     // kalau valid, keluar loop
        printf("NISN harus angka!\n");
    }

    teks("Masukkan Kelas   : ", s.kelas, 100);
    teks("Masukkan Sekolah : ", s.sekolah, 100);


    char j;
    int ulang = 1;

    do {
        //input nilai 5 mapel (for loop)
        for (int i = 0; i < 5; i++)
            s.nilai[i] = inputNilai(m[i].nama);

        //hitung rata2 dan predikat
        int total = 0;                         //int buat total nilai
        for (int i = 0; i < 5; i++) total += s.nilai[i];

        float rata = (float)total / 5;       //float = desimal

        char pred;                              //char buat predikat A/B/C/D
        if (rata >= 86) pred = 'A';
        else if (rata >= 80) pred = 'B';
        else if (rata >= 76) pred = 'C';
        else pred = 'D';

        //tampil rapor di layar
        printf("\n=========== RAPOR ===========\n");
        printf("Nama    : %s\n", s.nama);
        printf("NISN    : %s\n", s.nisn);
        printf("Kelas   : %s\n", s.kelas);
        printf("Sekolah : %s\n", s.sekolah);
        printf("--------------------------------\n");

        //for loop buat nampilin nilai per mapel
        for (int i = 0; i < 5; i++) {
            char *st = (s.nilai[i] >= m[i].kkm) ? "LULUS" : "TIDAK LULUS";
            printf("%-18s : %d (%s)\n", m[i].nama, s.nilai[i], st);
        }

        printf("--------------------------------\n");
        printf("Rata-rata : %.2f\n", rata);
        printf("Predikat  : %c\n", pred);

        //konfirmasi simpan
        printf("\nSimpan raport? (y/n): ");
        scanf(" %c", &j);
        getchar(); // buang newline sisa scanf

        if (tolower((unsigned char)j) == 'y') {
            //simpan file
            char file[150];
            sprintf(file, "raport_%s.txt", s.nisn);

            FILE *fp = fopen(file, "w");
            if (fp == NULL) {
                printf("Gagal menyimpan file!\n");
                ulang = 0;  //stop loop kalau gagal simpan
            } else {
                fprintf(fp, "=========== RAPOR ===========\n");
                fprintf(fp, "Nama    : %s\n", s.nama);
                fprintf(fp, "NISN    : %s\n", s.nisn);
                fprintf(fp, "Kelas   : %s\n", s.kelas);
                fprintf(fp, "Sekolah : %s\n", s.sekolah);
                fprintf(fp, "--------------------------------\n");

                for (int i = 0; i < 5; i++) {
                    char *st = (s.nilai[i] >= m[i].kkm) ? "LULUS" : "TIDAK LULUS";
                    fprintf(fp, "%-18s : %d (%s)\n", m[i].nama, s.nilai[i], st);
                }

                fprintf(fp, "--------------------------------\n");
                fprintf(fp, "Rata-rata : %.2f\n", rata);
                fprintf(fp, "Predikat  : %c\n", pred);

                fclose(fp);

                printf("\nRaport berhasil disimpan di file: %s\n", file);
                ulang = 0;  //kalau udah simpan sukses, stop loop
            }
        } else {
            printf("\nUlang input nilai...\n\n");
            ulang = 1;      //kalau jawab n, loop jalan lagi
        }

    } while (ulang == 1);   //loop untuk mengulang
    printf("Program selesai.\n");
    return 0;
}
