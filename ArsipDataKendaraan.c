/* PROGRAM ArsipDataKendaraan */
/* An explanation of the program, which contains a brief description
of the problem that will be resolved, including the input and output.*/

/* DECLARATION: */
/* all names that are used globally declared here */
#include <stdio.h>
#include <string.h>
#include <conio.h>

typedef struct
{
    int id;
    char noplat[25];
    char jenis[25];
    int tahun;
}DataKendaraan;

void tambahData();
void lihatData();
void ubahData();
void hapusData();

int main()
{
    int menu;

    do {
        printf("\n****** DATA KENDARAAN ******\n\n");
        printf("[1] Tambah Data Kendaraan\n");
        printf("[2] Lihat Data Kendaraan\n");
        printf("[3] Ubah Data Kendaraan\n");
        printf("[4] Hapus Data Kendaraan\n");
        printf("[5] Keluar Program\n");
        printf("Pilih Menu : "); scanf("%d", &menu);

        switch (menu)
        {
            case 1: tambahData(); break;
            case 2: lihatData(); break;
            case 3: ubahData(); break;
            case 4: hapusData(); break;
            case 5: return 0;
            default: printf("Menu tidak valid!\n\n");
        }
    } while (menu != 5);
    getch();
}

void tambahData()
{
    //DECLARATION
    DataKendaraan aKendaraan;

    //ALGORITHM
    FILE *f = fopen("kendaraan.dat","wb");
    printf("\n*** Tambah Data Kendaraan ***\n");
    printf("\nID Kendaraan\t: "); scanf("%d",&aKendaraan.id);
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    while(aKendaraan.id != 9999)
    {
        printf("Nomor Plat\t: "); fgets(aKendaraan.noplat, sizeof(aKendaraan.noplat), stdin);
        printf("Jenis Kendaraan\t: "); fgets(aKendaraan.jenis, sizeof(aKendaraan.jenis), stdin);
        printf("Tahun Produksi\t: "); scanf("%d", &aKendaraan.tahun);

        while ((ch = getchar()) != '\n' && ch != EOF);

        aKendaraan.noplat[strcspn(aKendaraan.noplat, "\n")] = 0;
        aKendaraan.jenis[strcspn(aKendaraan.jenis, "\n")] = 0;
        fwrite(&aKendaraan,sizeof(aKendaraan),1,f);

        printf("\nID Kendaraan\t: "); scanf("%d",&aKendaraan.id);
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
    fclose(f);
}

void lihatData()
{
    DataKendaraan aKendaraan;
    FILE *f = fopen("kendaraan.dat","rb");

    printf("\n*** Lihat Data Kendaraan ***\n\n");
    while(fread(&aKendaraan,sizeof(aKendaraan),1,f))
    {
        printf("ID Kendaraan\t: %d \n",aKendaraan.id);
        printf("Nomor Plat\t: %s \n",aKendaraan.noplat);
        printf("Jenis Kendaraan\t: %s \n",aKendaraan.jenis);
        printf("Tahun Produksi\t: %d \n",aKendaraan.tahun);
        printf("\n");
    }
    fclose(f);
}

void ubahData()
{
    DataKendaraan aKendaraan;
    int idTarget, found =0;
    char newNoplat[20];
    FILE *f = fopen("kendaraan.dat","rb");
    FILE *f2 = fopen("tempkendaraan.dat","wb");
    printf("\n*** Ubah Data Kendaraan ***\n");
    printf("ID Kendaraan\t: ");scanf("%d", &idTarget);
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    while (fread(&aKendaraan,sizeof(aKendaraan),1,f))
    {
        if(aKendaraan.id == idTarget)
        {
            printf("\nMasukan nomor plat baru : ");
            fgets(newNoplat, sizeof(newNoplat), stdin);
            newNoplat[strcspn(newNoplat, "\n")] = 0;
            strcpy(aKendaraan.noplat, newNoplat);
            printf("Data Kendaraan berhasil diperbarui!\n");
            found = 1;
        }
        fwrite(&aKendaraan,sizeof(aKendaraan),1, f2);
    }
    fclose(f);
    fclose(f2);

    if (!found)
    {
        printf("\nData Kendaraan dengan ID %d tidak ditemukan!\n", idTarget);
        remove("tempkendaraan.dat");
    }
    else
    {
        remove("kendaraan.dat");
        rename("tempkendaraan.dat", "kendaraan.dat");
    }
}

void hapusData()
{
    DataKendaraan aKendaraan;
    int idTarget, found=0;
    FILE *f = fopen("kendaraan.dat","rb");
    FILE *f2 = fopen("tempkendaraan.dat","wb");

    if (!f || !f2)
    {
        printf("File tidak ada.\n");
    }

    printf("\n*** Hapus Data Kendaraan ***\n");
    printf("ID Kendaraan\t: ");scanf("%d",&idTarget);

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    while(fread(&aKendaraan,sizeof(aKendaraan),1,f))
    {
        if(aKendaraan.id == idTarget)
        {
            found = 1;
            continue;
        }
        fwrite(&aKendaraan,sizeof(aKendaraan),1,f2);
    }
    fclose(f);
    fclose(f2);

    if (found)
    {
        printf("Data berhasil dihapus!\n");
    }
    else
    {
        printf("Data tidak ditemukan!\n");
    }

    remove("kendaraan.dat");
    rename("tempkendaraan.dat", "kendaraan.dat");
}