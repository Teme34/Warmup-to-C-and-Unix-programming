# Warmup-to-C-and-Unix-programming

**reverse**

Ratkaisu projektiin initial-reverse. Ohjelma tulostaa syötteen rivit käänteisessä järjestyksessä.

**Käyttö**

|---|---|
./reverse näppäimistö -> näyttö 
./reverse input.txt | tiedosto -> näyttö 
./reverse input.txt output.txt tiedosto -> tiedosto

Kääntäminen ja testaus

Toiminta
- Rivit luetaan getline-funktiolla, joten rivin pituutta ei ole rajattu.
- Rivit tallennetaan linkitettyyn listaan (Nikula 2021, luku 6) ja tulostetaan lopusta alkuun.
- Ohjelma tarkistaa, ovatko syöte- ja tulostetiedosto sama tiedosto. Vertailu tehdään inode-numerolla, joten myös kova linkki tunnistetaan.

Virheilmoitukset

Virheet tulostetaan stderr-virtaan, ja paluuarvo on 1.

Tilanne	Viesti

liikaa parametreja	usage: reverse <input> <output>
  
tiedostoa ei voi avata	error: cannot open file '<nimi>'

syöte ja tuloste ovat sama tiedosto	Input and output file must differ

muisti loppuu	malloc failed

Kuvakaappaukset

Lähteet
- OSTEP projects: https://github.com/remzi-arpacidusseau/ostep-projects
- Nikula, U. (2021). C-ohjelmointiopas, versio 2.1. LUT-yliopisto.
- Kasurinen, J. (2024). Tietokoneet ja käyttöjärjestelmät.
- Stack Overflow: https://stackoverflow.com/questions/3501338/c-read-file-line-by-line
