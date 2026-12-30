# reverse

Ratkaisu OSTEP-projektiin [initial-reverse](https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/initial-reverse).
Ohjelma tulostaa syötteen rivit käänteisessä järjestyksessä.

## Käyttö

| Komento | Syöte | Tuloste |
|---|---|---|
| `./reverse` | näppäimistö | näyttö |
| `./reverse input.txt` | tiedosto | näyttö |
| `./reverse input.txt output.txt` | tiedosto | tiedosto |

## Kääntäminen

```bash
gcc -o reverse reverse.c -Wall -Werror
```

## Testaus

```bash
./test-reverse.sh -c
```

Kaikki 7 virallista OSTEP-testiä menevät läpi.

Kurssin testitiedostoissa virheilmoitukset ovat eri muodossa kuin
tehtävänannossa (esim. `reverse: cannot open file`). Ohjelma noudattaa
tehtävänantoa, joten testien 2–5 odotetut viestit (`.err`) on muutettu sen
mukaisiksi.

## Toiminta

- Rivit luetaan `getline`-funktiolla, joten rivin pituutta ei ole rajattu.
- Rivit tallennetaan linkitettyyn listaan (Nikula 2021, luku 6) ja
  tulostetaan lopusta alkuun.
- Ohjelma tarkistaa ennen tulostetiedoston avaamista, ovatko syöte- ja
  tulostetiedosto sama tiedosto. Vertailu tehdään inode-numerolla, joten
  myös kova linkki tunnistetaan.

| Aliohjelma | Tehtävä |
|---|---|
| `avaaTiedosto` | avaa tiedoston tai lopettaa virheilmoitukseen |
| `tarkistaTiedostot` | lopettaa, jos syöte ja tuloste ovat sama tiedosto |
| `lueRivit` | lukee rivit listaan |
| `lisaaRivi` | lisää rivin listan loppuun |
| `laskeRivienMaara` | laskee listan rivit |
| `tulostaKaanteisesti` | tulostaa listan lopusta alkuun |
| `tulostaRivi` | tulostaa rivin ja lisää puuttuvan rivinvaihdon |
| `tyhjennaRivilista` | vapauttaa listan muistin |

## Virheilmoitukset

Virheet tulostetaan stderr-virtaan, ja paluuarvo on 1.

| Tilanne | Viesti |
|---|---|
| liikaa parametreja | `usage: reverse <input> <output>` |
| tiedostoa ei voi avata | `error: cannot open file '<nimi>'` |
| syöte ja tuloste ovat sama tiedosto | `Input and output file must differ` |
| muisti loppuu | `malloc failed` |

## Lähteet

- OSTEP projects: <https://github.com/remzi-arpacidusseau/ostep-projects>
- Nikula, U. (2021). *C-ohjelmointiopas*, versio 2.1. LUT-yliopisto.
- Kasurinen, J. (2024). *Tietokoneet ja käyttöjärjestelmät*.
- Stack Overflow: <https://stackoverflow.com/questions/3501338/c-read-file-line-by-line>

