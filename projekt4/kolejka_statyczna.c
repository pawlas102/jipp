#include <stdio.h>
#include <string.h>

#define MAKS 1000

typedef struct {
    char imie[50];
    char nazwisko[50];
    int rok;
} Student;

typedef enum {
    DODAJ = 1, POBIERZ, SZUKAJ, WYPISZ, POLICZ, WYCZYSC, KONIEC
} Menu;

/* Kolejka to tablica i liczba zajetych miejsc. */
Student kolejka[MAKS];
int liczba = 0;

void wypisz_studenta(Student student) {
    printf("%s %s, %d\n", student.imie, student.nazwisko, student.rok);
}

void dodaj(Student student) {
    if (liczba == MAKS) {
        puts("Kolejka jest pelna.");
        return;
    }
    kolejka[liczba] = student;
    liczba++;
}

void pobierz(void) {
    if (liczba == 0) {
        puts("Kolejka jest pusta.");
        return;
    }
    wypisz_studenta(kolejka[0]);
    for (int i = 1; i < liczba; i++)
        kolejka[i - 1] = kolejka[i];
    liczba--;
}

void szukaj(char nazwisko[]) {
    int znaleziono = 0;
    for (int i = 0; i < liczba; i++) {
        if (strcmp(kolejka[i].nazwisko, nazwisko) == 0) {
            wypisz_studenta(kolejka[i]);
            znaleziono = 1;
        }
    }
    if (!znaleziono) puts("Nie znaleziono.");
}

void wypisz(void) {
    for (int i = 0; i < liczba; i++)
        wypisz_studenta(kolejka[i]);
}

void wyczysc(void) {
    liczba = 0;
}

int main(void) {
    Student student;
    char nazwisko[50];
    int wybor;

    FILE *plik = fopen("dane.txt", "r");
    if (plik == NULL) plik = fopen("../dane.txt", "r");
    if (plik == NULL) {
        puts("Nie mozna otworzyc dane.txt");
        return 1;
    }
    while (fscanf(plik, "%49s %49s %d", student.imie, student.nazwisko, &student.rok) == 3)
        dodaj(student);
    fclose(plik);
    printf("Wczytano %d studentow.\n", liczba);

    do {
        puts("\n1 Dodaj  2 Pobierz  3 Szukaj  4 Wypisz  5 Policz  6 Wyczysc  7 Koniec");
        printf("Wybor: ");
        if (scanf("%d", &wybor) != 1) break;
        switch (wybor) {
        case DODAJ:
            printf("Imie nazwisko rok: ");
            if (scanf("%49s %49s %d", student.imie, student.nazwisko, &student.rok) == 3)
                dodaj(student);
            else
                puts("Bledne dane.");
            break;
        case POBIERZ: pobierz(); break;
        case SZUKAJ:
            printf("Nazwisko: ");
            if (scanf("%49s", nazwisko) == 1) szukaj(nazwisko);
            break;
        case WYPISZ: wypisz(); break;
        case POLICZ: printf("Liczba: %d\n", liczba); break;
        case WYCZYSC: wyczysc(); break;
        case KONIEC: break;
        default: puts("Nie ma takiej opcji.");
        }
    } while (wybor != KONIEC);

    wyczysc();
    return 0;
}
