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
ir pasirinkite darbo režimą:

| Nr. | Režimas |
|-----|---------|
| 1 | Viskas įvedama ranka. Vienas studentas – viena eilutė: `Vardas Pavarde ND1 ND2 ... Egzaminas`. Namų darbų kiekis neribojamas, paskutinis skaičius – egzaminas. |
| 2 | Įvedamas vardas ir pavardė, pažymiai generuojami atsitiktinai. |
| 3 | Generuojama viskas: vardai, pavardės ir pažymiai. |
| 4 | Duomenys nuskaitomi iš failo (numatytasis – `kursiokai.txt`). |
| 5 | Testinių failų generavimas ir spartos analizė (žr. [v0.2](#v02)). |

1–4 režimuose po to pasirenkama, kurį galutinį balą rodyti (vidurkis, mediana ar abu) ir
pagal ką rikiuoti (pavardę ar vardą). Rezultatas:

```
Pavarde         Vardas            Galutinis (Vid.)  Galutinis (Med.)
--------------------------------------------------------------------
Ilgauskas       Zydrunas                      4.76              4.60
Jasikevicius    Sarunas                       8.24              8.40
...
```

5 režime pasirenkamas didžiausias testuojamas failas (1 000 – 10 000 000 įrašų),
konteineris (`std::vector`, `std::list`, `std::deque` arba visi), ar failus generuoti iš
naujo, ir kiek kartų kartoti testą. Programa einamajame kataloge sukuria failus
`studentaiN.txt`, `vargsiukaiN.txt` ir `kietiakaiN.txt` ir pateikia kiekvieno žingsnio
trukmę. Dėmesio: visi failai kartu užima ~1,7 GB, 10 mln. įrašų testui reikia ~4 GB RAM.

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
include/
  Studentas.h     klasė Studentas (trijų taisyklė, >> ir <<, galutinio balo skaičiavimas)
  Generatorius.h  atsitiktiniai pažymiai, testinių failų generavimas
  Failai.h        skaitymas iš failo ir rašymas į failą (šablonai bet kuriam konteineriui)
  Skirstymas.h    studentų skirstymas į "vargšiukus" ir "kietiakus" (šablonas)
  Analize.h       spartos analizė
  Ivestis.h       vartotojo įvesties funkcijos
  Laikmatis.h     laiko matavimas (std::chrono::steady_clock)
src/              realizacija (*.cpp) ir main.cpp
kursiokai.txt     pavyzdinis duomenų failas
CMakeLists.txt    kompiliavimo instrukcijos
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

### [v0.2](https://github.com/TadaasCirk/PazymiuKnygele/releases/tag/v0.2)

- Testinių failų generavimas: 1 000, 10 000, 100 000, 1 000 000 ir 10 000 000 įrašų
  (`VardasN PavardeN`, 10 namų darbų + egzaminas).
- Studentų skirstymas pagal galutinį balą (pagal vidurkį): `< 5.0` – „vargšiukai“,
  `>= 5.0` – „kietiakai“; abi grupės išvedamos į atskirus failus.
- Kiekvieno žingsnio trukmės matavimas (`std::chrono::steady_clock`).
- Skaitymo, skirstymo ir rašymo funkcijos – šablonai, veikiantys su `std::vector`,
  `std::list` ir `std::deque`.
- Spartesnis failų apdorojimas: 1 MiB buferiai skaitymui ir rašymui, eilutės skaidomos
  `std::from_chars` (be `std::istringstream`), skaičiai rašomi `std::to_chars`.

#### Testavimo sistema

| | |
|---|---|
| CPU | Intel Core i7-1355U (10 branduolių, 12 gijų) |
| RAM | 16 GB (testo metu laisva ~2,5 GB) |
| Diskas | Samsung NVMe SSD (MZVL4512HBLU) |
| Kompiliatorius | MSVC (Visual Studio 2026), Release (`/O2`), C++17 |

Kiekvienas matavimas kartotas 3 kartus, lentelėse pateiktas vidurkis (sekundėmis).
Studentų skirstymui naudojamas galutinis balas pagal vidurkį.

#### Spartos analizė (`std::vector`)

| Įrašų | Failo kūrimas | Nuskaitymas | Skirstymas | Išvedimas į 2 failus | Viso (be kūrimo) |
|------:|-------:|-------:|-------:|-------:|-------:|
| 1 000 | 0.0040 | 0.0096 | 0.0006 | 0.0019 | 0.0122 |
| 10 000 | 0.0043 | 0.0244 | 0.0033 | 0.0045 | 0.0322 |
| 100 000 | 0.0281 | 0.1521 | 0.0403 | 0.0185 | 0.2108 |
| 1 000 000 | 0.2433 | 3.0156 | 0.9882 | 0.5868 | 4.5906 |
| 10 000 000 | 23.9708 | 38.6411 | 13.4025 | 21.0871 | 73.1307 |

Failų dydžiai: `studentai1000000.txt` – 84 MB, `studentai10000000.txt` – 841 MB.

#### Konteinerių palyginimas

Matuojami tik nuo konteinerio priklausantys žingsniai: nuskaitymas į konteinerį,
skirstymas į du naujus konteinerius ir rezultatų išvedimas į du naujus failus.

| Įrašų | Konteineris | Nuskaitymas | Skirstymas | Išvedimas | Viso |
|------:|------|-------:|-------:|-------:|-------:|
| 1 000 | vector | 0.0021 | 0.0003 | 0.0009 | 0.0033 |
| | list | 0.0013 | 0.0002 | 0.0013 | 0.0028 |
| | deque | 0.0012 | 0.0001 | 0.0008 | **0.0021** |
| 10 000 | vector | 0.0124 | 0.0023 | 0.0026 | 0.0173 |
| | list | 0.0095 | 0.0011 | 0.0025 | **0.0130** |
| | deque | 0.0090 | 0.0013 | 0.0040 | 0.0143 |
| 100 000 | vector | 0.1140 | 0.0279 | 0.0171 | 0.1590 |
| | list | 0.0910 | 0.0140 | 0.0205 | **0.1255** |
| | deque | 0.1032 | 0.0143 | 0.0249 | 0.1424 |
| 1 000 000 | vector | 2.4270 | 0.9698 | 0.4866 | **3.8835** |
| | list | 2.8770 | 0.4797 | 0.5407 | 3.8974 |
| | deque | 3.4239 | 0.5055 | 0.6081 | 4.5376 |
| 10 000 000 | vector | 27.2945 | 10.3100 | 14.2080 | 51.8125 |
| | list | 26.2215 | 4.5944 | 10.8762 | 41.6921 |
| | deque | 27.1777 | 3.9158 | 7.9819 | **39.0754** |

#### Išvados

- **Skirstymas** su `std::vector` yra ~2 kartus lėtesnis nei su `std::list` ar
  `std::deque`. Priežastis – `push_back` metu vektorius kartais perskirsto atmintį ir
  perkelia visus elementus. Kadangi `Studentas` realizuoja trijų taisyklę (savo
  kopijavimo konstruktorių), kompiliatorius nesugeneruoja perkėlimo (move)
  konstruktoriaus, todėl kiekvieno perskirstymo metu visi studentai **kopijuojami**
  (kartu su jų namų darbų vektoriais). `list` ir `deque` elementų niekada neperkelia.
- **Nuskaitymas** su visais konteineriais panašus – didžiąją laiko dalį sudaro failo
  skaitymas ir eilučių skaidymas. Su mažesniais failais `vector` šiek tiek lėtesnis dėl tų
  pačių perskirstymų.
- **Išvedimas** nuo konteinerio beveik nepriklauso (nuoseklus perėjimas per elementus).
- **10 mln. įrašų** testuose laikas išauga daugiau nei 10 kartų lyginant su 1 mln., nes
  duomenys (~1,7 GB bendrame konteineryje + tiek pat suskirstytuose) nebetelpa į laisvą
  RAM ir operacinė sistema naudoja puslapių failą (swap). Todėl šie rezultatai labiau
  atspindi atminties trūkumą nei konteinerio savybes; 1 mln. įrašų rezultatai svyruoja
  dėl tos pačios priežasties.
- Šioje versijoje kiekvienas studentas laikomas dviejuose konteineriuose (bendrame ir
  viename iš suskirstytų) – atminties poreikis ir skirstymo strategijos bus nagrinėjami
  v1.0.
