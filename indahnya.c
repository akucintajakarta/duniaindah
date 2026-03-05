#include <stdio.h>   // library input output (printf, scanf, fopen)
#include <stdlib.h>  // buat system("cls")

// ===== struct =====

// struct untuk nyimpen data siswa
typedef struct {
    char nama[30];    // nama siswa
    int nis;          // nis (angka)
    char kelas[20];   // kelas siswa
    char sekolah[30]; // nama sekolah
} Siswa;

// struct untuk data nilai per mapel
typedef struct {
    char nama[30];  // nama mapel
    int kkm;        // batas kkm
    int nilai;      // nilai siswa di mapel itu
} datanilai;


// ===== function declaration =====
// biar fungsi bisa dipanggil duluan sebelum dibuat di bawah

void tampilMapel(datanilai mapel[]);             // nampilin daftar mapel + kkm
void inputSiswa(Siswa *s);                       // input identitas siswa (pakai pointer)
void inputNilai(datanilai mapel[]);              // input nilai tiap mapel
float hitungRata(datanilai mapel[]);             // hitung rata-rata nilai
char predikat(float rata);                       // tentuin predikat dari rata-rata
void cetakFile(Siswa s, datanilai mapel[], float rata, char huruf); // simpan ke file


// ===== main =====
int main() {

    Siswa siswa;   // variabel untuk data siswa
    char ulang;    // buat nyimpen pilihan y/n

    // daftar mapel (default nilai masih 0 dulu)
    datanilai mapel[5] = {
        {"Pemrograman Web",76,0},
        {"Pemrograman Mobile",76,0},
        {"Basis Data",76,0},
        {"PBO",76,0},
        {"Kewirausahaan",79,0}
    };

    // tampil daftar mapel dulu
    tampilMapel(mapel);

    // input identitas siswa
    inputSiswa(&siswa);

    // do while biar minimal jalan 1x
    do {

        // input nilai per mapel
        inputNilai(mapel);

        // hitung rata-rata + predikat
        float rata = hitungRata(mapel);
        char huruf = predikat(rata);

        // bersihin layar (khusus windows biasanya)
        system("cls");

        // header rapor
        printf("\n====================================================\n");
        printf("              RAPOR SMK NEGERI 1 DENPASAR\n");
        printf("====================================================\n");

        // data siswa
        printf("Nama Siswa : %s\n", siswa.nama);
        printf("NIS        : %d\n", siswa.nis);
        printf("Kelas      : %s\n", siswa.kelas);
        printf("Sekolah    : %s\n", siswa.sekolah);

        // tabel nilai
        printf("----------------------------------------------------\n");
        printf("No  Nama Mapel           KKM  Nilai  Status\n");
        printf("----------------------------------------------------\n");

        // loop 5 mapel (karena mapel fix 5)
        for(int i=0;i<5;i++){
            printf("%-3d %-20s %-4d %-6d ",
                   i+1,
                   mapel[i].nama,
                   mapel[i].kkm,
                   mapel[i].nilai);

            // cek lulus/tidak lulus pakai kkm
            if(mapel[i].nilai >= mapel[i].kkm)
                printf("LULUS\n");
            else
                printf("TIDAK LULUS\n");
        }

        // bagian bawah rapor
        printf("----------------------------------------------------\n");
        printf("Rata-rata Nilai : %.2f\n", rata); // 2 angka di belakang koma
        printf("Predikat        : %c\n", huruf);
        printf("====================================================\n");

        // validasi input y/n biar ga aneh-aneh
        do{
            printf("\napakah data sudah benar?\n");
            printf("tekan y untuk cetak rapor\n");
            printf("tekan n untuk input ulang nilai\n");
            printf("pilihan anda: ");
            scanf(" %c", &ulang);

            // kalau input selain y/n, ulang terus
            if(ulang!='Y' && ulang!='y' && ulang!='N' && ulang!='n'){
                printf("input salah! harus y atau n.\n");
            }

        }while(ulang!='Y' && ulang!='y' && ulang!='N' && ulang!='n');

        // kalau pilih y, simpan rapor ke file
        if(ulang=='Y' || ulang=='y'){
            cetakFile(siswa, mapel, rata, huruf);
            printf("\nrapor berhasil disimpan!\n");
        }

        // kalau pilih n, program balik input nilai lagi (identitas ga diulang)
    }while(ulang!='Y' && ulang!='y');

    printf("\nprogram selesai. terima kasih!\n");
    return 0;
}


// ===== tampil mapel =====
void tampilMapel(datanilai mapel[]){

    // header daftar mapel
    printf("\n====================================================\n");
    printf("           DAFTAR MATA PELAJARAN DAN KKM\n");
    printf("====================================================\n");
    printf("No  Mata Pelajaran         KKM\n");
    printf("----------------------------------------------------\n");

    // loop 5 mapel
    for(int i=0;i<5;i++){
        printf("%-3d %-20s %-3d\n",
               i+1, mapel[i].nama, mapel[i].kkm);
    }

    printf("====================================================\n");
}


// ===== input siswa =====
void inputSiswa(Siswa *s){

    int cek;  // flag buat validasi

    printf("\n=== input identitas siswa ===\n");

    // validasi nama: jangan ada angka
    do{
        printf("Nama Siswa : ");
        scanf(" %[^\n]", s->nama);

        cek = 0;
        for(int i=0; s->nama[i]; i++){
            if(s->nama[i] >= '0' && s->nama[i] <= '9'){
                cek = 1;
                break;
            }
        }

        if(cek)
            printf("nama tidak boleh mengandung angka!\n");

    }while(cek);

    // validasi nis harus angka
    do{
        printf("NIS        : ");
        if(scanf("%d", &s->nis) != 1){
            printf("nis harus angka!\n");

            // buang input yang nyangkut (note: fflush(stdin) kadang beda hasil tiap compiler)
            fflush(stdin);

            cek = 1;
        } else cek = 0;

    }while(cek);

    // input kelas & sekolah
    printf("Kelas      : ");
    scanf(" %[^\n]", s->kelas);

    printf("Sekolah    : ");
    scanf(" %[^\n]", s->sekolah);
}


// ===== input nilai =====
void inputNilai(datanilai mapel[]){

    printf("\n=== input nilai mata pelajaran ===\n");

    // loop untuk 5 mapel
    for(int i=0;i<5;i++){

        // validasi nilai biar 0-100 dan harus angka
        while(1){
            printf("Nilai %s : ", mapel[i].nama);

            if(scanf("%d", &mapel[i].nilai) != 1){
                printf("input salah! harus angka!\n");
                fflush(stdin); // buang input yang salah
            }
            else if(mapel[i].nilai < 0 || mapel[i].nilai > 100){
                printf("nilai harus antara 0 - 100!\n");
            }
            else{
                break; // keluar kalau udah valid
            }
        }
    }
}


// ===== hitung rata =====
float hitungRata(datanilai mapel[]){

    int total = 0;

    // jumlahin semua nilai
    for(int i=0;i<5;i++){
        total += mapel[i].nilai;
    }

    // bagi 5.0 biar hasilnya float (bukan int)
    return total / 5.0;
}


// ===== predikat =====
char predikat(float rata){

    // aturan predikat dari rata-rata
    if(rata >= 86) return 'A';
    else if(rata >= 80) return 'B';
    else if(rata >= 76) return 'C';
    else return 'D';
}


// ===== cetak file =====
void cetakFile(Siswa s, datanilai mapel[], float rata, char huruf){

    char filename[30];

    // bikin nama file dari nis (contoh: rapor3201256.txt)
    sprintf(filename,"rapor%d.txt", s.nis);

    // buka file mode tulis
    FILE *fp = fopen(filename,"w");
    if(fp == NULL){
        printf("file gagal dibuat!\n");
        return;
    }

    // tulis isi rapor (mapel + status)
    for(int i=0;i<5;i++){

        fprintf(fp,"%-3d %-20s %-4d %-6d ",
                i+1,
                mapel[i].nama,
                mapel[i].kkm,
                mapel[i].nilai);

        if(mapel[i].nilai >= mapel[i].kkm)
            fprintf(fp,"LULUS\n");
        else
            fprintf(fp,"TIDAK LULUS\n");
    }

    // tulis rata-rata dan predikat
    fprintf(fp,"Rata-rata Nilai : %.2f\n", rata);
    fprintf(fp,"Predikat        : %c\n", huruf);

    fclose(fp); // wajib ditutup biar file kesimpen bener
}
