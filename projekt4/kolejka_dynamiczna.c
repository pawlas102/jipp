#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char imie[50];
    char nazwisko[50];
    int rok;
} Student;

typedef enum {
    DODAJ = 1, POBIERZ, SZUKAJ, WYPISZ, POLICZ, WYCZYSC, KONIEC
} Menu;

/* Jeden wezel przechowuje studenta i adres nastepnego wezla. */
typedef struct Wezel {
    Student student;
    struct Wezel *nastepny;
} Wezel;

/* Kolejka ma poczatek, koniec i liczbe studentow. */
Wezel *poczatek = NULL;
Wezel *koniec = NULL;
int liczba = 0;

void wypisz_studenta(Student student) {
    printf("%s %s, %d\n", student.imie, student.nazwisko, student.rok);
}

void dodaj(Student student) {
    Wezel *nowy = malloc(sizeof(Wezel));
    if (nowy == NULL) {
        puts("Brak pamieci.");
        return;
    }
    nowy->student = student;
    nowy->nastepny = NULL;

    if (koniec == NULL)
        poczatek = nowy;          /* Pierwszy student w pustej kolejce. */
    else
        koniec->nastepny = nowy; /* Dopisanie za dotychczasowym koncem. */

    koniec = nowy;
    liczba++;
}

void pobierz(void) {
    if (poczatek == NULL) {
        puts("Kolejka jest pusta.");
        return;
    }
    Wezel *usuwany = poczatek;
    wypisz_studenta(usuwany->student);
    poczatek = usuwany->nastepny;
    if (poczatek == NULL) koniec = NULL;
    free(usuwany);
    liczba--;
}

void szukaj(char nazwisko[]) {
    int znaleziono = 0;
    for (Wezel *wezel = poczatek; wezel != NULL; wezel = wezel->nastepny) {
        if (strcmp(wezel->student.nazwisko, nazwisko) == 0) {
            wypisz_studenta(wezel->student);
            znaleziono = 1;
        }
    }
    if (!znaleziono) puts("Nie znaleziono.");
}

void wypisz(void) {
    for (Wezel *wezel = poczatek; wezel != NULL; wezel = wezel->nastepny)
        wypisz_studenta(wezel->student);
}

void wyczysc(void) {
    while (poczatek != NULL) {
        Wezel *usuwany = poczatek;
        poczatek = poczatek->nastepny;
        free(usuwany);
    }
    koniec = NULL;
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
