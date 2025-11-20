/* PROGRAM CreateStudentArchive */
/* An explanation of the program, which contains a brief description
of the problem that will be resolved, including the input and output.*/

/* DECLARATION: */
/* all names that are used globally declared here */
#include <stdio.h>
#include <conio.h>
#include <string.h>
#define NMAX 100
typedef struct {
    int id;
    char name[25];
    float grade;
} Student;

typedef Student StudentTab[NMAX+1];
typedef char String[255];

/* procedure and function prototypes declared here */

void copyStudentFileToArray (String namafile, StudentTab students, int *n);

void printStudentsArray(StudentTab students, int n);

void average ();

void main()
{
    /* DECLARATION: */
    Student aStudent;
    FILE *studentFile;
    StudentTab students;
    int n;
    String filename;

    // /* ALGORITHM: */
    studentFile = fopen("StudentFile.dat", "wb");
    printf("(Input 9999 to stop) Input Student ID = "); scanf(" %d", &aStudent.id);
    while (aStudent.id != 9999) {
             printf("Name : "); scanf(" %[^\n]s", aStudent.name);
             printf("Grade : "); scanf(" %f", &aStudent.grade);
             fwrite(&aStudent, sizeof(aStudent), 1, studentFile);
             printf("\n(Input 9999 to stop) Input Student ID = "); scanf("%d", &aStudent.id);
        }
        fclose(studentFile);

        strcpy(filename, "StudentFile.dat");
        copyStudentFileToArray(filename, students, &n);
        printf("\n-- Lihat Data Mahasiswa --\n");
        printStudentsArray(students, n);
        average();

        getch();
}

void copyStudentFileToArray(String namafile, StudentTab students, int *n)
{
    //DECLARATION
    FILE *stdFile;
    Student studentRec;
    int i; //indeks array

    //ALGORITHM
    stdFile = fopen(namafile, "rb");
    i=0;
    while (fread(&studentRec, sizeof(studentRec), 1, stdFile) == 1)
    {
        i = i + 1;
        students[i] = studentRec;
    }
    fclose(stdFile);
    *n = i;
}

void printStudentsArray(StudentTab students, int n) {
    //DECLARATION
    int i;

    //ALGORITHM
    for (i = 1; i <= n; i++) {
        printf("\nID: %d", students[i].id);
        printf("\nName: %s", students[i].name);
        printf("\nGrade: %.2f\n", students[i].grade);
    }
}

void average ()
{
    //DECLARATION
    FILE *stdFile;
    Student student;
    float total = 0;
    int count = 0;
    float average;

    stdFile = fopen("StudentFile.dat", "rb");

    while (fread(&student, sizeof(student), 1, stdFile) == 1) {
        total += student.grade;
        count++;
    }
    average = total / count;
    fclose(stdFile);

    printf("\n-- Hitung Rata-rata Grade Mahasiswa --\n");
    printf("Rata-rata Grade %d Mahasiswa adalah : %.2f\n", count, average);
}