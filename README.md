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

5 režime pasirenkama:
- didžiausias testuojamas failas (1 000 – 10 000 000 įrašų);
- konteineris: `std::vector`, `std::list`, `std::deque` arba visi;
- skirstymo strategija: 1, 2, 3 (tik `std::vector`) arba visos (žr. [v1.0](#v10));
- ar failus generuoti iš naujo ir kiek kartų kartoti testą.

Programa einamajame kataloge sukuria failus `studentaiN.txt`, `vargsiukaiN.txt` ir
`kietiakaiN.txt` ir pateikia kiekvieno žingsnio trukmę bei atminties sąnaudas.
Dėmesio: visi failai kartu užima ~1,7 GB, 10 mln. įrašų testui su 1 strategija reikia
~4 GB laisvos RAM.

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
  Skirstymas.h    studentų skirstymo į "vargšiukus" ir "kietiakus" strategijos
  Analize.h       spartos analizė
  Atmintis.h      konteinerių ir proceso atminties matavimas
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

### [v1.0](https://github.com/TadaasCirk/PazymiuKnygele/releases/tag/v1.0)

Studentų dalijimo į dvi kategorijas optimizavimas. Lyginamos trys strategijos (v0.2
realizacija sutampa su 1 strategija, todėl atskirai nenagrinėjama):

| Strategija | Aprašymas | Konteineriai |
|---|---|---|
| **1** | Bendras konteineris `studentai` skaidomas į du naujus: `vargsiukai` ir `kietiakai`. Bendras konteineris nekeičiamas – kiekvienas studentas atmintyje laikomas du kartus. | vector, list, deque |
| **2** | Naudojamas tik vienas naujas konteineris `vargsiukai`: vargšiukas į jį nukopijuojamas ir ištrinamas (`erase`) iš bendro konteinerio; jame lieka tik kietiakai. | vector, list, deque |
| **3a** | Kaip 2, bet su `std::partition`: kietiakai perstumiami į pradžią, vargšiukų „uodega“ nukopijuojama į `vargsiukai` ir pašalinama vienu `erase`. | vector |
| **3b** | Kaip 3a, bet su `std::stable_partition` (išlaikoma pradinė tvarka). | vector |
| **3c** | `std::remove_copy_if` (vargšiukai → `vargsiukai`) + `std::remove_if` / `erase` („erase-remove“ idioma). | vector |

Peržiūrėti ir kiti užduotyje nurodyti algoritmai: `std::find`/`find_if`/`search` skirti
paieškai, `std::transform` – elementų pertvarkymui, `std::copy`/`std::remove`/`std::remove_copy`
veikia pagal reikšmę, o ne pagal predikatą, todėl dalijimui tiesiogiai netinka.

Matuojama: nuskaitymas, skirstymas, išvedimas (sekundėmis), konteinerių atmintis iškart po
skirstymo (įvertinimas: `sizeof(Studentas)` + namų darbų vektorius + `vector` nepanaudota
talpa / `list` mazgų rodyklės) ir proceso privati atmintis (`GetProcessMemoryInfo`,
*PrivateUsage*). Testavimo sistema ta pati kaip v0.2 (testo metu laisva ~5,3 GB RAM),
kiekvienas matavimas kartotas 3 kartus.

#### Skirstymo trukmė (s)

| Įrašų | vector 1 | vector 2 | vector 3a | vector 3b | vector 3c | list 1 | list 2 | deque 1 | deque 2 |
|------:|------:|------:|------:|------:|------:|------:|------:|------:|------:|
| 1 000 | 0.0003 | 0.0029 | **0.0001** | **0.0001** | 0.0002 | 0.0002 | **0.0001** | 0.0003 | 0.0017 |
| 10 000 | 0.0024 | 0.3140 | 0.0007 | 0.0016 | 0.0024 | 0.0023 | **0.0004** | 0.0011 | 0.1147 |
| 100 000 | 0.0450 | 34.3732 | 0.0067 | 0.0105 | 0.0171 | 0.0136 | **0.0063** | 0.0136 | 10.7232 |
| 1 000 000 | 0.2734 | – | 0.0607 | 0.0992 | 0.1340 | 0.1124 | **0.0491** | 0.1127 | – |
| 10 000 000 | 3.0583 | – | 0.6297 | 1.0514 | 1.6277 | 1.2490 | **0.5193** | 1.2566 | – |

„–“ – netestuota: 2 strategija su `vector`/`deque` yra O(n²) (žr. išvadas), todėl testuojama
tik iki 100 000 įrašų; 1 mln. įrašų truktų ~1 val., 10 mln. – kelias paras.

#### Konteinerių atmintis po skirstymo (MB)

| Įrašų | vector 1 | vector 2 | vector 3a | vector 3b | vector 3c | list 1 | list 2 | deque 1 | deque 2 |
|------:|------:|------:|------:|------:|------:|------:|------:|------:|------:|
| 100 000 | 35.5 | 25.1 | 23.0 | 23.0 | 25.1 | 32.0 | **16.0** | 29.0 | **14.5** |
| 1 000 000 | 313.0 | – | 194.4 | 194.4 | 200.1 | 320.4 | **160.2** | 289.9 | – |
| 10 000 000 | 3459.5 | – | 2100.3 | 2100.3 | 2226.5 | 3204.3 | **1602.2** | 2899.2 | – |

Proceso privati atmintis (10 mln. įrašų): vector 1 – 3919 MB, vector 3a – 2436 MB,
list 1 – 3813 MB, list 2 – 1935 MB, deque 1 – 3743 MB.

#### Nuskaitymas ir išvedimas (s)

| Įrašų | Nuskaitymas vector | list | deque | Išvedimas vector | list | deque |
|------:|------:|------:|------:|------:|------:|------:|
| 1 000 000 | 1.01 | 0.83 | 0.82 | 0.12 | 0.15 | 0.13 |
| 10 000 000 | 10.05 | 8.20 | 8.28 | 1.42 | 2.58 | 1.58 |

(1 strategijos rezultatai; nuskaitymas ir išvedimas nuo strategijos nepriklauso.)

#### Išvados

- **Atmintis.** 1 strategija iš tiesų neefektyvi: kiekvienas studentas laikomas du kartus,
  todėl atminties reikia ~2 kartus daugiau (10 mln. įrašų: `list` 1 – 3,2 GB, `list` 2 –
  1,6 GB). Tai patvirtina ir proceso atminties matavimas.
- **2 strategija priklauso nuo konteinerio.** `std::list` elemento trynimas – O(1), todėl
  `list` + 2 strategija yra ir greičiausias (0,52 s su 10 mln.), ir taupiausias atminties
  atžvilgiu variantas. `std::vector` ir `std::deque` kiekvienas `erase` iš vidurio
  perstumia likusius elementus, todėl visas skirstymas tampa O(n²): 100 000 įrašų –
  34 s (`vector`) ir 11 s (`deque`, kuris stumia trumpesnę pusę) vietoj ~0,01 s.
- **Algoritmai išgelbsti vektorių (3 strategija).** `std::partition` (3a) perstumia
  studentus vienu perėjimu – O(n). Su 10 mln. įrašų skirstymas užtrunka 0,63 s: ~5 kartus
  greičiau nei `vector` + 1 strategija ir ~5 000 kartų greičiau nei naivus `erase`
  (100 000 įrašų: 0,0067 s vs 34,4 s). `std::stable_partition` (3b) lėtesnis, nes
  išlaiko tvarką (naudoja papildomą buferį). `remove_copy_if` + `remove_if` (3c) dar
  lėtesnis – du perėjimai, o `back_inserter` didina `vargsiukai` talpą perskirstymais.
- **Kodėl `vector` 3a vis tiek naudoja daugiau atminties nei `list` 2:** `erase` nemažina
  vektoriaus talpos (`capacity`) – atlaisvintos vietos lieka rezervuotos. Jas būtų galima
  grąžinti `shrink_to_fit()`, bet tai reikalautų dar vieno kopijavimo.
- **Trijų taisyklės kaina.** `Studentas` turi savo kopijavimo konstruktorių, todėl
  kompiliatorius nesugeneruoja perkėlimo (move) operacijų – vektoriaus perskirstymai,
  `partition` ir `remove_if` studentus *kopijuoja*. Dėl to `vector` nuskaitymas ~20 %
  lėtesnis nei `list`/`deque`. Realizavus penkių taisyklę (move konstruktorių ir
  priskyrimą), vektoriaus rezultatai dar pagerėtų.
- **Laisva RAM svarbi.** v0.2 testuose (laisva ~2,5 GB) 10 mln. įrašų nuskaitymas truko
  ~27–39 s, šiuose (laisva ~5,3 GB) – 8–10 s: anksčiau rezultatus iškraipė puslapių
  failo (swap) naudojimas.
- **Rekomendacija:** jei reikia `std::vector` – 3a (`std::partition`); jei konteinerį
  galima rinktis – `std::list` su 2 strategija.
