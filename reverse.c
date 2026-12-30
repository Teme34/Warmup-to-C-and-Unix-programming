/* reverse.c
 * Tulostaa syötteen rivit käänteisessä järjestyksessä.
 * Käyttö: ./reverse [syöte [tuloste]] */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>

// linkitetyn listan solmu, Nikula (2021), s. 114–117
typedef struct rivilista {
    char *pRivi;
    struct rivilista *pSeuraava;
} RIVILISTA;

// Aliohjelmien esittelyt käyttöjärjestyksessä
FILE *avaaTiedosto(char *pNimi, char *pTila);
void tarkistaTiedostot(char *pSyoteNimi, char *pTulosteNimi);
RIVILISTA *lueRivit(FILE *pSyoteVirta);
RIVILISTA *lisaaRivi(RIVILISTA *pListanAlku, char *pRivi);
int laskeRivienMaara(RIVILISTA *pListanAlku);
void tulostaRivi(char *pRivi, FILE *pTulosteVirta);
void tulostaKaanteisesti(RIVILISTA *pListanAlku, FILE *pTulosteVirta);
RIVILISTA *tyhjennaRivilista(RIVILISTA *pListanAlku);

int main(int argc, char *argv[]) {
    FILE *pSyoteVirta = stdin;
    FILE *pTulosteVirta = stdout;
    RIVILISTA *pListanAlku = NULL;

    // komentoriviparametrit, Nikula (2021) s. 85–87
    // liikaa parametreja
    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }
    // tarkistus ennen avausta
    if (argc == 3) {
        tarkistaTiedostot(argv[1], argv[2]);
    }
    if (argc >= 2) {
        pSyoteVirta = avaaTiedosto(argv[1], "r");
    }
    if (argc == 3) {
        pTulosteVirta = avaaTiedosto(argv[2], "w");
    }

    pListanAlku = lueRivit(pSyoteVirta);
    tulostaKaanteisesti(pListanAlku, pTulosteVirta);
    pListanAlku = tyhjennaRivilista(pListanAlku);

    if (pSyoteVirta != stdin) {
        fclose(pSyoteVirta);
    }
    if (pTulosteVirta != stdout) {
        fclose(pTulosteVirta);
    }
    return(0);
}

/* Avaa tiedoston, virheen sattuessa lopettaa ohjelman. */
FILE *avaaTiedosto(char *pNimi, char *pTila) {
    FILE *pTiedosto;

    // tiedoston avaus ja virheenkäsittely, Nikula (2021) s. 58–60 ja 76
    if ((pTiedosto = fopen(pNimi, pTila)) == NULL) {
        fprintf(stderr, "error: cannot open file '%s'\n", pNimi);
        exit(1);
    }
    return(pTiedosto);
}

/* Lopettaa, jos syöte ja tuloste ovat sama tiedosto (sama inode). */
void tarkistaTiedostot(char *pSyoteNimi, char *pTulosteNimi) {
    struct stat syoteTiedot, tulosteTiedot;

    // jos jompaakumpaa ei ole, ne eivät voi olla sama tiedosto
    if (stat(pSyoteNimi, &syoteTiedot) != 0 || stat(pTulosteNimi, &tulosteTiedot) != 0) {
        return;
    }
    if (syoteTiedot.st_dev == tulosteTiedot.st_dev && syoteTiedot.st_ino == tulosteTiedot.st_ino) {
        fprintf(stderr, "Input and output file must differ\n");
        exit(1);
    }
}

/* Lukee kaikki rivit listaan syötteen järjestyksessä. */
RIVILISTA *lueRivit(FILE *pSyoteVirta) {
    RIVILISTA *pListanAlku = NULL;
    char *pRivi = NULL;
    size_t iKoko = 0;

    errno = 0;
    // getline-silmukka rivien lukuun, lähde:
    // https://stackoverflow.com/questions/3501338/c-read-file-line-by-line
    while (getline(&pRivi, &iKoko, pSyoteVirta) != -1) {
        pListanAlku = lisaaRivi(pListanAlku, pRivi);
        pRivi = NULL;
        iKoko = 0;
    }
    free(pRivi);
    // getline palauttaa -1 myös silloin, kun muisti loppuu
    if (errno == ENOMEM) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    return(pListanAlku);
}

/* Lisää uuden solmun listan loppuun */
RIVILISTA *lisaaRivi(RIVILISTA *pListanAlku, char *pRivi) {
    RIVILISTA *pUusi, *pKohta;

    // muistinvaraus ja tarkistus, Nikula (2021) s. 100–102
    if ((pUusi = (RIVILISTA*)malloc(sizeof(RIVILISTA))) == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    pUusi->pRivi = pRivi;
    pUusi->pSeuraava = NULL;

    if (pListanAlku == NULL) {
        pListanAlku = pUusi;
    } else {
        pKohta = pListanAlku;
        while (pKohta->pSeuraava != NULL) {
            pKohta = pKohta->pSeuraava;
        }
        pKohta->pSeuraava = pUusi;
    }
    return(pListanAlku);
}

/* Palauttaa listan solmujen määrän  */
int laskeRivienMaara(RIVILISTA *pListanAlku) {
    RIVILISTA *pKohta = pListanAlku;
    int iRivienMaara = 0;

    while (pKohta != NULL) {
        iRivienMaara++;
        pKohta = pKohta->pSeuraava;
    }
    return(iRivienMaara);
}

/* Tulostaa rivin ja lisää rivinvaihdon, jos se puuttuu. */
void tulostaRivi(char *pRivi, FILE *pTulosteVirta) {
    int iPituus = strlen(pRivi);

    fprintf(pTulosteVirta, "%s", pRivi);
    if (iPituus == 0 || pRivi[iPituus - 1] != '\n') {
        fprintf(pTulosteVirta, "\n");
    }
}

/* Tulostaa listan lopusta alkuun. Jokaista riviä varten lista
 * kuljetaan alusta oikeaan kohtaan asti. */
void tulostaKaanteisesti(RIVILISTA *pListanAlku, FILE *pTulosteVirta) {
    RIVILISTA *pKohta;
    int i, j;

    for (i = laskeRivienMaara(pListanAlku) - 1; i >= 0; i--) {
        pKohta = pListanAlku;
        for (j = 0; j < i; j++) {
            pKohta = pKohta->pSeuraava;
        }
        tulostaRivi(pKohta->pRivi, pTulosteVirta);
    }
}

/* Vapauttaa listan muistin ja palauttaa NULL, Nikula (2021) s. 116. */
RIVILISTA *tyhjennaRivilista(RIVILISTA *pListanAlku) {
    RIVILISTA *pKohta = pListanAlku;

    while (pKohta != NULL) {
        pListanAlku = pKohta->pSeuraava;
        free(pKohta->pRivi);
        free(pKohta);
        pKohta = pListanAlku;
    }
    return(pListanAlku);
}
