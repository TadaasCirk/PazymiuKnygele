# PazymiuKnygele

Programa nuskaito studentų duomenis (vardą, pavardę, namų darbų ir egzamino rezultatus)
ir apskaičiuoja galutinį balą:

```
galutinis = 0.4 * vidurkis (arba mediana) + 0.6 * egzaminas
```

## Įdiegimas

Reikalinga: C++17 kompiliatorius (GCC, Clang arba MSVC) ir [CMake](https://cmake.org/) ≥ 3.16.

```bash
git clone https://github.com/TadaasCirk/PazymiuKnygele.git
cd PazymiuKnygele
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Sukompiliuota programa:
- Linux / macOS: `build/PazymiuKnygele`
- Windows (Visual Studio generatorius): `build\Release\PazymiuKnygele.exe`

Visual Studio vartotojams: *File → Open → Folder* ir pasirinkti repozitorijos katalogą –
VS projektą sukurs automatiškai iš `CMakeLists.txt`.

## Naudojimas

Paleiskite programą iš repozitorijos šakninio katalogo (kad būtų rastas `kursiokai.txt`)
ir pasirinkite duomenų įvedimo būdą:

| Nr. | Būdas |
|-----|-------|
| 1 | Viskas įvedama ranka. Vienas studentas – viena eilutė: `Vardas Pavarde ND1 ND2 ... Egzaminas`. Namų darbų kiekis neribojamas, paskutinis skaičius – egzaminas. |
| 2 | Įvedamas vardas ir pavardė, pažymiai generuojami atsitiktinai. |
| 3 | Generuojama viskas: vardai, pavardės ir pažymiai. |
| 4 | Duomenys nuskaitomi iš failo (numatytasis – `kursiokai.txt`). |

Po to pasirenkama, kurį galutinį balą rodyti (vidurkis, mediana ar abu) ir pagal ką
rikiuoti (pavardę ar vardą). Rezultatas:

```
Pavarde         Vardas            Galutinis (Vid.)  Galutinis (Med.)
--------------------------------------------------------------------
Ilgauskas       Zydrunas                      4.76              4.60
Jasikevicius    Sarunas                       8.24              8.40
...
```

### Duomenų failo formatas

Pirmoji eilutė – antraštė (praleidžiama), toliau kiekvienoje eilutėje vienas studentas:

```
Vardas          Pavarde         ND1  ND2  ND3  ND4  ND5  Egz.
Arvydas         Sabonis         8    9    10   6    10   9
```

Namų darbų skaičius gali skirtis. Netinkamos eilutės (pvz. pažymys ne iš intervalo 1–10)
praleidžiamos, apie jas pranešama.

## Projekto struktūra

```
include/   antraštiniai failai (Studentas.h, Generatorius.h, Failai.h, Ivestis.h)
src/       realizacija (*.cpp) ir main.cpp
kursiokai.txt   pavyzdinis duomenų failas
CMakeLists.txt  kompiliavimo instrukcijos
```

## Versijos (releases)

### [v0.1](https://github.com/TadaasCirk/PazymiuKnygele/releases/tag/v0.1)

- Klasė `Studentas`: vardas, pavardė, namų darbai (`std::vector<int>`), egzaminas,
  galutiniai balai. Realizuota trijų taisyklė (kopijavimo konstruktorius,
  priskyrimo-kopijavimo operatorius, destruktorius), perdengti `operator>>` ir `operator<<`.
- Galutinis balas skaičiuojamas pagal vidurkį arba medianą (renkasi vartotojas).
- Namų darbų kiekis iš anksto nežinomas – vartotojas pats nusprendžia, kiek jų įvesti.
- Atsitiktinis pažymių (ir vardų/pavardžių) generavimas.
- Duomenų nuskaitymas iš failo, rezultatų rikiavimas pagal pavardę arba vardą,
  formatuotas (išlygiuotas) išvedimas.
- Kodas išskaidytas į `*.h` ir `*.cpp` failus.
- Išimčių valdymas: neegzistuojantis failas (`std::runtime_error` – vartotojo
  paprašoma įvesti kitą failą), netinkami pažymiai (`std::invalid_argument` – eilutė
  įvedama iš naujo arba praleidžiama), netikėta įvesties pabaiga.
