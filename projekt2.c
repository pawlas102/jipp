#include <stdio.h>
#include <math.h>

int texttodouble(const char tekst[], double *wynik, int *pozycja_bledu)
{
    int i = 0;
    int liczba_cyfr = 0;
    int znak = 1;
    double wartosc = 0.0;

    if (tekst[i] == '-')
    {
        znak = -1;
        i++;
    }
    else if (tekst[i] == '+')
        i++;

    while (tekst[i] >= '0' && tekst[i] <= '9')
    {
        wartosc = wartosc * 10 + (tekst[i] - '0');
        if (!isfinite(wartosc))
        {
            *pozycja_bledu = i;
            return 0;
        }
        liczba_cyfr++;
        i++;
    }

    if (tekst[i] == '.')
    {
        double miejsce = 0.1;
        i++;

        while (tekst[i] >= '0' && tekst[i] <= '9')
        {
            wartosc = wartosc + (tekst[i] - '0') * miejsce;
            if (!isfinite(wartosc))
            {
                *pozycja_bledu = i;
                return 0;
            }
            miejsce = miejsce / 10;
            liczba_cyfr++;
            i++;
        }
    }

    if (liczba_cyfr == 0)
    {
        *pozycja_bledu = 0;
        return 0;
    }

    if (tekst[i] != '\0')
    {
        *pozycja_bledu = i;
        return 0;
    }

    *pozycja_bledu = -1;
    *wynik = znak * wartosc;
    return 1;
}

int main(void)
{
    const char tekst[] = "-12.5";
    double wynik = 0;
    int pozycja_bledu = -1;

    int sukces = texttodouble(tekst, &wynik, &pozycja_bledu);

    printf("Sukces: %d\n", sukces);
    if (sukces)
        printf("Wynik: %f\n", wynik);
    else if (pozycja_bledu >= 0)
    {
        if (tekst[pozycja_bledu] == '\0')
            printf("Blad: napis konczy sie przed pelna liczba.\n");
        else
            printf("Blad na pozycji %d: %c\n", pozycja_bledu, tekst[pozycja_bledu]);
    }
    return 0;
}
