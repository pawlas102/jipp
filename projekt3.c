#include <stdio.h>
#include <math.h>

#define MAX 20

int main(void)
{
    /* n: rzeczywisty rozmiar ukladu (od 1 do MAX).
       a i b: dane od uzytkownika, czyli A i b w rownaniu Ax = b.
       l i y: wyniki pomocnicze; x: szukane rozwiazanie.
       Indeksy w C zaczynaja sie od 0, np. a[0][0] to pierwsze pole A. */
    int n, i, j, k;
    double a[MAX][MAX], l[MAX][MAX] = {0};
    double b[MAX], y[MAX], x[MAX];
    double suma, pod_pierwiastkiem;

    printf("Podaj liczbe niewiadomych n (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
    {
        printf("Niepoprawna liczba niewiadomych.\n");
        return 1;
    }

    /* Wczytujemy n*n liczb do A: i oznacza wiersz, j kolumne. */
    printf("Podaj macierz A, wiersz po wierszu:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (scanf("%lf", &a[i][j]) != 1)
            {
                printf("Niepoprawne dane macierzy A.\n");
                return 1;
            }

    /* Wczytujemy n liczb do b. Wektora x nie podajemy: jest wynikiem. */
    printf("Podaj wektor b:\n");
    for (i = 0; i < n; i++)
        if (scanf("%lf", &b[i]) != 1)
        {
            printf("Niepoprawne dane wektora b.\n");
            return 1;
        }

    /* Sprawdzamy A[i][j] = A[j][i]. Wystarczy porownac pola
       po przeciwnych stronach przekatnej; 1e-9 to tolerancja dla double. */
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (fabs(a[i][j] - a[j][i]) > 1e-9)
            {
                printf("Macierz A nie jest symetryczna.\n");
                return 1;
            }

    /* Szukamy L takiej, aby A = L * L^T.
       L jest dolnotrojkatna: pola nad przekatna zostaja zerami.
       Liczymy kolejne pola od lewej do prawej, od gory do dolu. */
    for (i = 0; i < n; i++)
    {
        for (j = 0; j <= i; j++)
        {
            /* Czesc pola A[i][j] pochodzaca z juz obliczonych pol L. */
            suma = 0.0;
            for (k = 0; k < j; k++)
                suma += l[i][k] * l[j][k];

            if (i == j)
            {
                /* Pole na przekatnej: A[i][i] = suma + L[i][i]^2.
                   Stad L[i][i] = sqrt(A[i][i] - suma). */
                pod_pierwiastkiem = a[i][i] - suma;
                if (pod_pierwiastkiem <= 0.0)
                {
                    printf("Nie mozna wykonac rozkladu LL^T dla tej macierzy.\n");
                    return 1;
                }
                l[i][j] = sqrt(pod_pierwiastkiem);
            }
            else
                /* Pole pod przekatna: A[i][j] = suma + L[i][j]*L[j][j].
                   Dzielimy przez znane juz L[j][j]. */
                l[i][j] = (a[i][j] - suma) / l[j][j];
        }
    }

    /* Skoro A = L*L^T, to Ax = b oznacza L*(L^T*x) = b.
       Wynik w nawiasie nazywamy y. Najpierw rozwiazujemy L*y = b.
       L jest dolnotrojkatna, wiec liczymy y od pierwszego wiersza:
       kazde nastepne y korzysta tylko z poprzednich y. */
    for (i = 0; i < n; i++)
    {
        /* b[i] = suma poprzednich skladnikow + L[i][i]*y[i]. */
        suma = 0.0;
        for (j = 0; j < i; j++)
            suma += l[i][j] * y[j];
        y[i] = (b[i] - suma) / l[i][i];
    }

    /* Teraz rozwiazujemy L^T*x = y, aby dostac szukane x.
       L^T jest gornotrojkatna, wiec liczymy od ostatniego wiersza.
       Element L^T[i][j] to L[j][i]; nie tworzymy osobnej macierzy L^T. */
    for (i = n - 1; i >= 0; i--)
    {
        /* y[i] = suma znanych juz skladnikow + L[i][i]*x[i]. */
        suma = 0.0;
        for (j = i + 1; j < n; j++)
            suma += l[j][i] * x[j];
        x[i] = (y[i] - suma) / l[i][i];
    }

    /* W C pierwszy element to x[0], ale pokazujemy go jako x1. */
    printf("Wynik:\n");
    for (i = 0; i < n; i++)
        printf("x%d = %.10g\n", i + 1, x[i]);

    return 0;
}
