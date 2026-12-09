# objektinis-programavimas-2
![C++](https://img.shields.io/badge/C%2B%2B-17-blue) ![Build](https://img.shields.io/badge/build-Makefile-green) ![Release](https://img.shields.io/badge/release-v2.0-orange)

VU objektinio programavimo projektas. Programa skaičiuoja studentų galutinius balus (pagal vidurkį arba medianą), skirsto juos į **vargšiukus** (galutinis < 5) ir **kietiakus** (galutinis ≥ 5), generuoja didelius testinius failus ir matuoja programos greitį su `std::vector` ir `std::list`.

## Funkcionalumas
- Studentų duomenų įvedimas ranka arba atsitiktinis pažymių generavimas;
- Duomenų nuskaitymas iš failo (pvz. `kursiokai.txt`);
- Galutinio balo skaičiavimas pagal vidurkį, medianą arba abu;
- Rikiavimas pagal vardą, pavardę arba galutinį balą (didėjančiai / mažėjančiai);
- Rezultatų išvedimas į ekraną arba į failą;
- Skirstymas į vargšiukus ir kietiakus trimis strategijomis;
- Testinių failų generavimas (1,000 – 10,000,000 studentų);
- Greičio analizė su viena arba visomis strategijomis;
- Konteinerio pasirinkimas programos pradžioje: `std::vector` arba `std::list`;
- Perdengti įvesties (`>>`) ir išvesties (`<<`) operatoriai;
- Abstrakti bazinė klasė `Zmogus` ir išvestinė klasė `studentas`;
- Rule of three, abstrakčios klasės ir polimorfizmo demonstracija (7 meniu punktas);
- Doxygen dokumentacija (`doxygen/html`);
- Unit testai su Catch2 (`make test`).

## Diegimas ir paleidimas

Reikia: C++17 kompiliatoriaus (`g++` arba `clang++`) ir `make`.

```bash
git clone -b v2.0 https://github.com/mantasjeznas/objektinis-programavimas-2.git
cd objektinis-programavimas-2
make
./programa
```

Išvalyti sukompiliuotus failus:
```bash
make clean
```

Be `make` galima kompiliuoti ir ranka:
```bash
g++ -std=c++17 -O2 *.cpp -o programa
```

## Naudojimas

Paleidus programą pirmiausia pasirenkamas konteineris:
```
1 - vector
2 - list
```

Tada atidaromas pagrindinis meniu:

| Nr. | Veiksmas | Aprašymas |
|---|---|---|
| 1 | Pažymių įvedimas | Studentų vardai, pavardės, namų darbų ir egzamino pažymiai (ranka arba atsitiktinai) |
| 2 | Rodyti rezultatus | Galutinis balas pagal vidurkį / medianą / abu, į ekraną arba į failą |
| 3 | Skirstymas pagal balą | Skirstymas viena iš 3 strategijų ir grupių įrašymas į `vargsiukai.txt` ir `kietiakai.txt` |
| 4 | Nuskaityti duomenis iš failo | Studentų sąrašas nuskaitomas iš nurodyto failo |
| 5 | Failų generavimas | Sugeneruojami `stud1000.txt` – `stud10000000.txt` |
| 6 | Greičio analizė | Matuojami skaitymo, skirstymo, rašymo ir rūšiavimo laikai |
| 7 | Rule of three ir `Zmogus` demonstracija | Kopijavimo konstruktorius, priskyrimo operatorius, destruktorius, operatoriai `<<` / `>>`, abstrakti klasė `Zmogus` ir polimorfizmas per `Zmogus*` |
| 0 | Išeiti | Uždaryti programą |

Įvesties failo formatas:
```
Pavarde     Vardas         ND1 ND2 ND3 ... Egzaminas
Pavarde1    Vardas1        8   9   10  ... 9
```

## Failų struktūra

| Failas | Paskirtis |
|---|---|
| `main.cpp` | Konteinerio pasirinkimas ir programos paleidimas |
| `Meniu.h` | Pagrindinis meniu (`programa()`) |
| `Zmogus.h` | Abstrakti bazinė klasė `Zmogus` (vardas, pavardė, grynai virtualus `spausdinti`) |
| `Studentas.h` | Išvestinė klasė `studentas` (`public Zmogus`), galutinio balo skaičiavimas, operatoriai `<<` / `>>`, skirstymo strategijos |
| `Failai.h`, `Failai.cpp` | Failų skaitymas, rašymas, generavimas ir greičio analizė |
| `Pagalbiniai.h`, `Pagalbiniai.cpp` | Įvesties tikrinimas ir pagalbinės funkcijos |
| `Makefile` | Kompiliavimo taisyklės |
| `Doxyfile` | Doxygen nustatymai |
| `doxygen/html/` | Sugeneruota Doxygen HTML dokumentacija |
| `tests/catch.hpp` | Catch2 v2.13.10 unit testų biblioteka (vienas antraštinis failas) |
| `tests/testai.cpp` | Unit testai su Catch2 |

## Galutinio balo formulė

$$
Galutinis = 0.4 \cdot ND + 0.6 \cdot Egz.
$$

kur ND yra namų darbų vidurkis arba mediana.

## Skirstymo strategijos

| Strategija | Kaip veikia | Atmintis | Greitis `vector` | Greitis `list` |
|---|---|---|---|---|
| 1 | Studentai kopijuojami į du naujus konteinerius `vargsiukai` ir `kietiakai`, pradinis lieka | Daugiausia (duomenys du kartus) | Greita, O(n) | Greita, O(n) |
| 2 | Vargšiukai perkeliami į `vargsiukai` ir pašalinami iš pradinio, jame lieka kietiakai. `vector`: rikiuojama mažėjančiai, tada vargšiukai imami iš galo (`push_back(back())` ir `pop_back()`). `list`: `erase` | Mažiau | Greita, O(n log n) | Greita, O(n) |
| 3 | `vector`: `partition`, `copy` ir vienas `erase`. `list`: perkėlimas su `splice` | Mažiausia | Greita | Greita |

## v1.0 greičio rezultatai

Testuota su sugeneruotais failais `stud1000.txt` – `stud10000000.txt`. Kiekvienas matavimas kartotas **3 kartus**, lentelėse pateikti vidurkiai. Failų generavimas į laiką neįtrauktas. Matuota su v1.0 kodu: 2 strategija su `erase` (O(n²)), 3 strategija su `stable_partition`. Nuo v1.1 strategijos pakeistos (žr. [Skirstymo strategijos](#skirstymo-strategijos)).

Etapai:
- **Skaitymas:** failas nuskaitomas į konteinerį
- **Skirstymas:** studentai suskirstomi pasirinkta strategija
- **Rašymas:** grupės surašomos į `vargsiukai.txt` ir `kietiakai.txt`
- **Rūšiavimas:** grupės surikiuojamos pagal galutinį balą

Kompiliuota su `-O2` (`make`).

### `std::vector`

#### 1 strategija: kopijavimas į du naujus konteinerius

| Failas | Skaitymas, s | Skirstymas, s | Rašymas, s | Rūšiavimas, s | Bendras laikas, s |
|---|---:|---:|---:|---:|---:|
| stud1000.txt | 0.00166236 | 0.000128486 | 0.00141181 | 0.000495153 | 0.00369781 |
| stud10000.txt | 0.00853769 | 0.000647389 | 0.00332496 | 0.0040701 | 0.0165801 |
| stud100000.txt | 0.0590816 | 0.00410125 | 0.0221474 | 0.0352927 | 0.120623 |
| stud1000000.txt | 0.600851 | 0.0583466 | 0.286208 | 0.438094 | 1.3835 |
| stud10000000.txt | 7.02892 | 0.814064 | 3.06168 | 6.32382 | 17.2285 |

#### 2 strategija: perkėlimas ir ištrynimas iš pradinio

| Failas | Skaitymas, s | Skirstymas, s | Rašymas, s | Rūšiavimas, s | Bendras laikas, s |
|---|---:|---:|---:|---:|---:|
| stud1000.txt | 0.00160661 | 0.00100056 | 0.000603027 | 0.000232236 | 0.00344243 |
| stud10000.txt | 0.00897553 | 0.0820286 | 0.00207 | 0.00294568 | 0.0960198 |
| stud100000.txt | 0.0658027 | 7.89967 | 0.0199381 | 0.0349212 | 8.02033 |
| stud1000000.txt | netestuota\* | netestuota\* | netestuota\* | netestuota\* | netestuota\* |
| stud10000000.txt | netestuota\* | netestuota\* | netestuota\* | netestuota\* | netestuota\* |

\* Netestuota, nes `erase` iš `vector` vidurio perstumia visus tolesnius elementus (O(n²)): 100 000 studentų jau užtrunka apie 8 s, todėl 1 000 000 ir 10 000 000 užtrunka labai ilgai.

#### 3 strategija: `stable_partition` + vienas `erase`

| Failas | Skaitymas, s | Skirstymas, s | Rašymas, s | Rūšiavimas, s | Bendras laikas, s |
|---|---:|---:|---:|---:|---:|
| stud1000.txt | 0.0019156 | 0.0000686113 | 0.000755125 | 0.000319944 | 0.00305928 |
| stud10000.txt | 0.00734597 | 0.000399334 | 0.00228926 | 0.00333069 | 0.0133653 |
| stud100000.txt | 0.0621963 | 0.00431856 | 0.0241329 | 0.0370303 | 0.127678 |
| stud1000000.txt | 0.621766 | 0.0473635 | 0.298968 | 0.45158 | 1.41968 |
| stud10000000.txt | 6.83245 | 1.05131 | 3.19419 | 5.74443 | 16.8224 |

<details>
<summary>VECTOR NUOTRAUKA</summary>

![vector_v1.0 rezultatai](images/vector_laikai_v1.0.png)

<b>Pavyzdinis</b> paleidimas, laikai gali šiek tiek <b>skirtis</b> nuo lentelėse pateiktų vidurkių.
</details>

### `std::list`

#### 1 strategija: kopijavimas į du naujus konteinerius

| Failas | Skaitymas, s | Skirstymas, s | Rašymas, s | Rūšiavimas, s | Bendras laikas, s |
|---|---:|---:|---:|---:|---:|
| stud1000.txt | 0.00250989 | 0.000162028 | 0.000584611 | 0.000216819 | 0.00347335 |
| stud10000.txt | 0.00821425 | 0.00128315 | 0.00264278 | 0.00306733 | 0.0152075 |
| stud100000.txt | 0.0729754 | 0.0184745 | 0.0476881 | 0.0496302 | 0.188768 |
| stud1000000.txt | 0.730854 | 0.215097 | 0.502551 | 0.967457 | 2.41596 |
| stud10000000.txt | 8.59808 | 3.35207 | 5.75018 | 15.9527 | 33.6531 |

#### 2 strategija: perkėlimas ir ištrynimas iš pradinio

| Failas | Skaitymas, s | Skirstymas, s | Rašymas, s | Rūšiavimas, s | Bendras laikas, s |
|---|---:|---:|---:|---:|---:|
| stud1000.txt | 0.00455385 | 0.00168822 | 0.00363021 | 0.000195639 | 0.0100679 |
| stud10000.txt | 0.00753026 | 0.000903403 | 0.0027271 | 0.00269275 | 0.0138535 |
| stud100000.txt | 0.076625 | 0.0139822 | 0.0456875 | 0.0484222 | 0.184717 |
| stud1000000.txt | 0.790967 | 0.164971 | 0.586792 | 0.97368 | 2.51641 |
| stud10000000.txt | 9.2135 | 2.71603 | 6.3762 | 16.5684 | 34.8741 |

#### 3 strategija: perkėlimas su `splice`

| Failas | Skaitymas, s | Skirstymas, s | Rašymas, s | Rūšiavimas, s | Bendras laikas, s |
|---|---:|---:|---:|---:|---:|
| stud1000.txt | 0.0046824 | 0.0000328193 | 0.00362018 | 0.000182375 | 0.00851778 |
| stud10000.txt | 0.00721651 | 0.000414472 | 0.00288299 | 0.00281499 | 0.013329 |
| stud100000.txt | 0.0768458 | 0.00836858 | 0.0425281 | 0.0474834 | 0.175226 |
| stud1000000.txt | 0.796779 | 0.112994 | 0.574513 | 1.14597 | 2.63025 |
| stud10000000.txt | 9.98341 | 1.71177 | 7.24059 | 18.2413 | 37.177 |

<details>
<summary>LIST NUOTRAUKA</summary>

![list_v1.0 rezultatai](images/list_laikai_v1.0.png)

<b>Pavyzdinis</b> paleidimas, laikai gali šiek tiek <b>skirtis</b> nuo lentelėse pateiktų vidurkių.
</details>

### Išvados

- **`vector` 2 strategija** yra lėčiausia: kiekvienas `erase` perstumia visus tolesnius elementus, todėl skirstymo laikas auga kvadratiškai. Su 10 000 studentų skirstymas trunka 0.082 s, su 100 000 jau 7.9 s (apie 100 kartų ilgiau). Todėl 1 000 000 ir 10 000 000 įrašų failai su ja netestuoti.
- **`vector` 3 strategija** (`stable_partition` + vienas `erase`) ištaiso 2 strategijos problemą: 100 000 studentų suskirstomi per 0.0043 s, t. y. apie 1800 kartų greičiau nei 2 strategija. Su 1 000 000 ji šiek tiek greitesnė už 1 strategiją (0.047 s ir 0.058 s), su 10 000 000 šiek tiek lėtesnė (1.05 s ir 0.81 s), bet naudoja mažiau atminties, nes studentai nelaikomi du kartus.
- **`list`** su 2 strategija veikia greitai, nes trynimas iš sąrašo yra O(1). Su 10 000 000 studentų skirstymas: 1 strategija 3.35 s, 2 strategija 2.72 s, 3 strategija (`splice`) 1.71 s, tad greičiausia yra 3 strategija.
- **`vector` prieš `list`:** skaitymas, rašymas ir ypač rūšiavimas su `vector` greitesni. Su 10 000 000 studentų ir 1 strategija bendras laikas su `vector` yra 17.2 s, su `list` 33.7 s, o rūšiavimas atitinkamai 6.3 s ir 16.0 s.
- **Apibendrinant:** greičiausias variantas yra `vector` su 1 arba 3 strategija. Jei svarbi atmintis, geriausia 3 strategija. 2 strategija tinka tik `list` konteineriui.

## v1.1: `struct` pakeista klase

`studentas` iš struktūros (`struct`) pakeistas į klasę (`class`):
- duomenys (`vardas_`, `pavarde_`, `paz_`, `egz_`) perkelti į `private` dalį;
- numatytasis konstruktorius (`egz_ = 0`), konstruktorius su parametrais ir konstruktorius iš srauto `studentas(std::istream &)`;
- kopijavimo ir perkėlimo konstruktoriai, kopijavimo ir perkėlimo priskyrimo operatoriai, destruktorius;
- `const` getteriai: `vardas()`, `pavarde()`, `pazymiai()`, `egz()`;
- `vidurkis()`, `mediana()`, `galutinis()`, `nuskaityti()`, `ivesti()` ir `isvesti()` tapo klasės metodais;
- palyginimo (rikiavimo) funkcijos liko už klasės ribų ir naudoja getterius.

### `struct` ir `class` spartos palyginimas

Lyginta `struct` versija (commitas [fc33b24](https://github.com/mantasjeznas/objektinis-programavimas-2/commit/fc33b24)) ir v1.1 versija su `class`. Naudotas `std::vector`, 3 strategija, `-O2`, kiekvienas matavimas kartotas 3 kartus, lentelėje pateikti vidurkiai.

| failas | etapas | `struct`, s | `class`, s | skirtumas |
|---|---|---:|---:|---:|
| stud100000.txt | skaitymas | 0.0669887 | 0.0667419 | -0.4 % |
| | skirstymas | 0.00329871 | 0.0033576 | +1.8 % |
| | rašymas | 0.0214914 | 0.0210205 | -2.2 % |
| | rūšiavimas | 0.0344833 | 0.0358422 | +3.9 % |
| | **bendras laikas** | **0.126262** | **0.126962** | **+0.6 %** |
| stud1000000.txt | skaitymas | 0.593358 | 0.596703 | +0.6 % |
| | skirstymas | 0.0451883 | 0.0511193 | +13.1 % |
| | rašymas | 0.256929 | 0.256017 | -0.4 % |
| | rūšiavimas | 0.422674 | 0.436174 | +3.2 % |
| | **bendras laikas** | **1.31815** | **1.34001** | **+1.7 %** |

**Išvada.** Bendras laikas su klase skiriasi tik 0.6 % (100 000 studentų) ir 1.7 % (1 000 000 studentų), o tai patenka į matavimų paklaidą. Skirstymo +13.1 % atrodo daug, bet tai trumpiausias etapas (apie 0.05 s), todėl net mažas laiko svyravimas duoda didelį procentą. Perėjimas prie klasės programos nesulėtino: getteriai yra trumpos funkcijos, kurias kompiliatorius įterpia tiesiai į kodą, todėl duomenų pasiekimas per juos kainuoja tiek pat, kiek tiesioginis kreipimasis į struktūros laukus.

### Optimizavimo flag'ų (`-O1`, `-O2`, `-O3`) palyginimas

Abi versijos (`struct` ir `class`) sukompiliuotos su `-O1`, `-O2` ir `-O3`. Naudotas `std::vector`, 3 strategija, kiekvienas matavimas kartotas 3 kartus, lentelėje pateikti vidurkiai (bendras laikas). `struct` versija kompiliuota `g++ -std=c++17 -O1 *.cpp -o programa`, o `class` versija `make OPT=-O1` (atitinkamai su `-O2` ir `-O3`).

| versija | flag | exe dydis, B | stud100000.txt, s | stud1000000.txt, s |
|---|---|---:|---:|---:|
| `struct` | `-O1` | 107528 | 0.128472 | 1.3573 |
| `struct` | `-O2` | 124184 | 0.126851 | 1.30143 |
| `struct` | `-O3` | 124072 | 0.132353 | 1.37839 |
| `class` | `-O1` | 107912 | 0.132438 | 1.35843 |
| `class` | `-O2` | 124856 | 0.129048 | 1.39813 |
| `class` | `-O3` | 124872 | 0.126077 | 1.34971 |

**Išvados.**
- **Exe dydis:** su `-O1` failas mažiausias (apie 107.5 KB), su `-O2` ir `-O3` apie 15 % didesnis (apie 124 KB), nes kompiliatorius daugiau funkcijų įterpia tiesiai į kodą. `-O2` ir `-O3` dydžiai beveik vienodi. `class` versijos failas tik 0.4–0.6 % didesnis nei `struct`, nes pridėti konstruktoriai ir getteriai.
- **Greitis:** skirtumai tarp flag'ų maži ir nepastovūs: su 1 000 000 studentų greičiausias `struct` buvo su `-O2` (1.30 s), o `class` su `-O3` (1.35 s), bet visi rezultatai telpa į maždaug 1.30–1.40 s ribas. Tos pačios `-O2` versijos pakartotinis matavimas (žr. lentelę aukščiau) skyrėsi keliais procentais, todėl tokio dydžio skirtumai yra matavimų paklaida.
- Optimizavimo lygis šiai programai daug įtakos neturi, nes didžiąją laiko dalį užima failo skaitymas ir rašymas (apie 2/3 bendro laiko), o juos labiau riboja diskas ir failų srautai nei kompiliatoriaus optimizacijos. Tarp `struct` ir `class` versijų su visais flag'ais esminio skirtumo nėra.

## v1.2: Rule of three ir perdengti operatoriai

### Rule of three metodai

Klasėje įgyvendinti ir 7 meniu punkte demonstruojami šie metodai:

| Metodas | Ką daro |
|---|---|
| `studentas(const studentas &)` | Kopijavimo konstruktorius: sukuria naują objektą ir nukopijuoja visus kito objekto laukus |
| `operator=` | Kopijavimo priskyrimo operatorius: nukopijuoja duomenis į jau egzistuojantį objektą. Priskyrimas sau (`c = c`) ignoruojamas |
| `~studentas()` | Destruktorius: išvalo vardą, pavardę ir pažymius, egzaminą nustato į 0 ir sumažina objektų skaitliuką |
| `studentas(studentas &&)` | Perkėlimo konstruktorius: perima kito objekto duomenis be kopijavimo |
| `operator=(studentas &&)` | Perkėlimo priskyrimo operatorius: perima duomenis į jau egzistuojantį objektą |
| `objektu_kiekis()` | Statinis metodas: grąžina, kiek `studentas` objektų šiuo metu egzistuoja |
| `tuscias()` | Patikrina, ar objektas tuščias (nėra vardo, pavardės, pažymių, o egzaminas lygus 0) |

Demonstracijoje matyti, kad kopijuotas objektas turi tuos pačius duomenis, bet kitą adresą, o `objektu_kiekis()` bloke padidėja vienetu ir po bloko vėl sumažėja — tai rodo, kad destruktorius tikrai įvykdytas.

<img src="images/v1.2_rule_of_three.png" alt="Rule of three demonstracija" width="400">

### Perdengti įvesties ir išvesties operatoriai

`>>` ir `<<` veikia visais reikalaujamais atvejais:

| Atvejis | Kaip naudojama | Kur programoje |
|---|---|---|
| 1. Įvestis rankiniu būdu | `std::cin >> A`, pasirinkus `1` | 1 meniu punktas, `Meniu.h` |
| 2. Įvestis automatiniu būdu | `std::cin >> A`, pasirinkus `2` | 1 meniu punktas, `Meniu.h` |
| 3. Įvestis iš failo | `failas >> A` | `nuskaityti_faila()` faile `Failai.h`, tiesiogiai iš `std::ifstream` |
| 4. Išvestis į ekraną | `std::cout << s` | Pvz. 7 meniu punkto demonstracijoje, `Meniu.h` |
| 5. Išvestis į failą | `buf << s << '\n'` | `failo_generavimas()` faile `Failai.cpp` |

**Kaip veikia `operator>>`.** Jei srautas yra `std::cin` (`&is == &std::cin`), kviečiamas `ivesti()`: tas pats operatorius tinka ir rankiniam (pasirinkus `1`), ir automatiniam (pasirinkus `2`) įvedimui. Kitais atvejais kviečiamas `nuskaityti()`, kuris nuskaito vieną eilutę su `getline` ir ją išanalizuoja. Todėl `>>` veikia ir su `std::istringstream`, ir tiesiogiai su `std::ifstream` (`failas >> A`). Jei eilutės nuskaityti nepavyksta, nustatomas `failbit`, objektas išvalomas ir `if (failas >> s)` tampa `false`. Jei pavyksta, `failbit` nenustatomas, todėl `if (failas >> s)` yra `true` (net jei tai paskutinė failo eilutė be naujos eilutės ženklo).

**Kaip veikia `operator<<`.** Tai laisva funkcija, kuri per getterius `pavarde()`, `vardas()`, `pazymiai()` ir `egz()` išveda studentą formatu `Pavarde Vardas ND1 ND2 ... Egz`. `friend` nereikia, nes getterių užtenka, ir klasės duomenys lieka `private`. Operatorius naujos eilutės neprideda, todėl tinka ir išvedimui į ekraną (`std::cout << s`), ir rašymui į failą (`failas << s`).

**Įvestis rankiniu būdu** (`std::cin >> A`, pasirinkus `1`):

<img src="images/v1.2_ivestis_ranka.png" alt="Įvestis rankiniu būdu" width="400">
<br><br>

**Įvestis automatiniu būdu** (`std::cin >> A`, pasirinkus `2`):

<img src="images/v1.2_ivestis_auto.png" alt="Įvestis automatiniu būdu" width="400">

**Įvestis iš failo** (`failas >> A` funkcijoje `nuskaityti_faila()`, tiesiogiai iš `std::ifstream`):

<p><img src="images/v1.2_ivestis_failas_1.png" alt="Pirma" width="400"></p>
<p><img src="images/v1.2_ivestis_failas_2.png" alt="Antra" width="400"></p>

**Išvestis į ekraną ir į failą.** `operator<<` naudojamas žalių studento duomenų išvedimui: `std::cout << s` 7 meniu punkto demonstracijoje ir `buf << s << '\n'` generuojant testinius failus. Rezultatų lentelės (tiek į ekraną, tiek į failą) rašomos su `isvesti()`, nes joms reikia sulygiuotų stulpelių ir apskaičiuotų galutinių balų. Failo generavimo pavyzdys:

<p><img src="images/v1.2_isvestis_failas_1.png" alt="Pirma" width="400"></p>
<p><img src="images/v1.2_isvestis_failas_2.png" alt="Antra" width="400"></p>


## v1.5: abstrakti klasė `Zmogus`

Vietoj vienos klasės `studentas` sukurta hierarchija: bazinė abstrakti klasė `Zmogus` (`Zmogus.h`) ir išvestinė klasė `studentas` (`Studentas.h`), kuri paveldi `Zmogus`.

### Kodėl `Zmogus` yra abstrakti

`Zmogus` saugo tai, kas bendra žmogui — vardą ir pavardę. Objekto išvedimas į srautą priklauso nuo išvestinės klasės (pvz. studentas turi ir pažymius), todėl metodas `spausdinti(std::ostream &out)` klasėje `Zmogus` yra grynai virtualus (`= 0`). Klasė su bent vienu grynai virtualiu metodu yra abstrakti: objekto `Zmogus z;` sukurti negalima, o išvestinė klasė šį metodą privalo įgyvendinti. Galutinio balo skaičiavimas (`galutinis`) lieka tik `studentas` klasėje, nes žmogus neturi „galutinio balo pagal medianą“. Virtualus destruktorius `virtual ~Zmogus()` užtikrina, kad objektą naikinant per `Zmogus*` rodyklę būtų kviečiamas tikrasis `~studentas()` destruktorius ir objektų skaitliukas sumažėtų.

### Klasių hierarchija

| Klasė | Tipas | Ką saugo | Paveldėjimas |
|---|---|---|---|
| `Zmogus` | abstrakti bazinė (`Zmogus.h`) | `vardas_`, `pavarde_` (`protected`) | — |
| `studentas<Pazymiai>` | išvestinė (`Studentas.h`) | `paz_`, `egz_`, skaitliukas `kiekis_` | `public Zmogus` |

### Paveldėti ir virtualūs metodai

| Metodas | Klasė | Ką daro |
|---|---|---|
| `Zmogus()`, `Zmogus(const string &, const string &)` | `Zmogus` | Numatytasis ir parametrų konstruktoriai |
| `Zmogus(const Zmogus &)`, `operator=` | `Zmogus` | Kopijavimo konstruktorius ir priskyrimo operatorius |
| `Zmogus(Zmogus &&)`, `operator=(Zmogus &&)` | `Zmogus` | Perkėlimo konstruktorius ir priskyrimo operatorius, kuriuos kviečia `studentas` |
| `virtual ~Zmogus()` | `Zmogus` | Virtualus destruktorius |
| `vardas()`, `pavarde()` | `Zmogus` | Getteriai, kuriuos paveldi `studentas` |
| `spausdinti(ostream &) = 0` | `Zmogus` | Grynai virtualus metodas objektui išvesti į srautą |
| `spausdinti(ostream &) override` | `studentas` | Išveda `Pavarde Vardas ND1 ... Egz`; `operator<<` kviečia `s.spausdinti(out)` |
| `galutinis(bool)` | `studentas` | Galutinis balas pagal vidurkį arba medianą |
| Konstruktoriai, `operator=`, `~studentas()`, `<<`, `>>` | `studentas` | Visas v1.2 funkcionalumas išsaugotas |

### Demonstracija (7 meniu punktas)

7 meniu punkte palikta Rule of three ir operatorių `<<` / `>>` demonstracija, ir papildomai parodoma:
- kad `Zmogus` yra abstrakti klasė (`std::is_abstract<Zmogus>::value` lygu 1) ir kad `studentas` yra išvestas iš `Zmogus` (`std::is_base_of<Zmogus, studentas>::value` lygu 1);
- polimorfizmas per bazinės klasės rodyklę: `Zmogus *z = new studentas<Pazymiai>(a);`, tada kviečiami `z->vardas()`, `z->pavarde()`, `z->spausdinti(std::cout)`, o `delete z;` per virtualų destruktorių sumažina `objektu_kiekis()`.

<img src="images/v1.5_demonstracija.png" alt="Rule of three ir Zmogus demonstracija" width="400">

### Kaip patikrinti, kad `Zmogus z;` nesikompiliuoja

Jei programoje parašytume `Zmogus z;`, kompiliatorius išvestų klaidą, nes `Zmogus` turi grynai virtualų metodą `spausdinti`. Tai galima patikrinti atskiru failu, pavyzdžiui `test_abstrakti.cpp`:

```cpp
#include "Zmogus.h"
int main() {
    Zmogus z;
    return 0;
}
```

```bash
g++ -std=c++17 -fsyntax-only test_abstrakti.cpp
```

Kompiliatorius praneš, kad negalima sukurti kintamojo `z`, nes `Zmogus` yra abstrakti klasė, ir nurodys neįgyvendintą grynai virtualų metodą `spausdinti`.

<img src="images/v1.5_kompiliavimo_klaida.png" alt="Kompiliavimo klaida kuriant Zmogus objekta" width="400">

## v2.0: Doxygen dokumentacija ir unit testai

Šioje versijoje pridėta Doxygen dokumentacija ir unit testai su Catch2.

### Doxygen dokumentacija

Klasių ir funkcijų komentarai parašyti Doxygen formatu. Doxygen nustatymai yra faile `Doxyfile`, o sugeneruota HTML dokumentacija yra aplanke `doxygen/html`.

Dokumentaciją galima atsidaryti naršyklėje, atidarius failą `doxygen/html/index.html`. Norint ją sugeneruoti iš naujo, projekto aplanke paleidžiama komanda:

```bash
doxygen Doxyfile
```

### Unit testai su Catch2

Testams naudojamas Catch2 v2.13.10, kuris yra vienas antraštinis failas `tests/catch.hpp`. Testai parašyti faile `tests/testai.cpp`. Jie tikrina:
- konstruktorius;
- Rule of three: kopijavimo konstruktorių, kopijavimo priskyrimą ir destruktorių;
- `galutinis` pagal vidurkį ir pagal medianą;
- įvesties (`>>`) ir išvesties (`<<`) operatorius.

Testus galima paleisti su `make`:

```bash
make test
```

Arba sukompiliuoti ir paleisti ranka:

```bash
g++ -std=c++17 tests/testai.cpp Pagalbiniai.cpp -o testai && ./testai
```

Jei visi testai praeina, išvedama:

```
All tests passed (25 assertions in 12 test cases)
```

`make clean` ištrina ir sukompiliuotą testų programą `testai`.

## Testavimo sistemos parametrai

- **CPU:** Apple M1 Pro
- **RAM:** 16 GB
- **Disk:** SSD

## Release'ų istorija

### [v2.0](https://github.com/mantasjeznas/objektinis-programavimas-2/tree/v2.0)
- Pridėti Doxygen komentarai klasių ir funkcijų failuose, sukurtas `Doxyfile` ir sugeneruota HTML dokumentacija (`doxygen/html`)
- Pridėti unit testai su Catch2 (`tests/catch.hpp`, `tests/testai.cpp`): konstruktoriams, Rule of three, `galutinis` pagal vidurkį ir medianą, operatoriams `>>` ir `<<`
- `Makefile` papildytas taikiniu `test` (`make test`)
- Išsamus `README.md` su v2.0 aprašymu (žr. [v2.0 skyrių](#v20-doxygen-dokumentacija-ir-unit-testai))

### [v1.5](https://github.com/mantasjeznas/objektinis-programavimas-2/tree/v1.5)
- Abstrakti bazinė klasė `Zmogus` ir išvestinė klasė `studentas` (`public Zmogus`)
- `Zmogus` saugo vardą ir pavardę, turi kopijavimo ir perkėlimo operacijas, virtualų destruktorių ir grynai virtualų metodą `spausdinti`
- `studentas` įgyvendina `spausdinti`, o `operator<<` kviečia `s.spausdinti(out)`; `galutinis` lieka tik `studentas` klasėje
- 7 meniu punkte rodoma, kad klasė abstrakti (`std::is_abstract`, `std::is_base_of`) ir veikia polimorfizmas per `Zmogus*`
- Visas v1.2 funkcionalumas (Rule of three, operatoriai `<<` / `>>`, strategijos, failai) išsaugotas
- Išsamus `README.md` su hierarchijos ir metodų lentelėmis bei nuotraukomis (žr. [v1.5 skyrių](#v15-abstrakti-klasė-zmogus))

### [v1.2](https://github.com/mantasjeznas/objektinis-programavimas-2/tree/v1.2)
- Perdengti įvesties (`>>`) ir išvesties (`<<`) operatoriai visiems atvejams: rankinis, automatinis ir failo įvedimas, išvestis į ekraną ir į failą
- Rule of three metodų demonstracija 7 meniu punkte (kopijavimo konstruktorius, priskyrimas, destruktorius)
- Objektų skaitliukas `objektu_kiekis()` ir metodas `tuscias()`
- `vector` 2 strategija pagal dėstytojo pavyzdį (`sort` ir `pop_back`), aiški laukų inicializacija ir griežtesnis įvesties tikrinimas
- Pasibaigus įvesčiai (EOF) programa tvarkingai išeina
- Išsamus `README.md` su lentelėmis ir nuotraukomis (žr. [v1.2 skyrių](#v12-rule-of-three-ir-perdengti-operatoriai))

### [v1.1](https://github.com/mantasjeznas/objektinis-programavimas-2/tree/v1.1)
- `struct studentas` pakeistas į klasę su `private` duomenimis, konstruktoriais, destruktoriumi, getteriais ir metodais
- `vector` 2 strategija: `swap` + `pop_back` vietoj `erase` (O(n) vietoj O(n²)), 3 strategija: `partition` vietoj `stable_partition`
- `Makefile` papildytas `OPT` kintamuoju (`make OPT=-O1`, `-O2`, `-O3`)
- Meniu ir skaičių įvestis per `skaicius_input()` atmeta reikšmes su simboliais (pvz. `8s`)
- `struct` ir `class` spartos palyginimas ir optimizavimo flag'ų tyrimas (žr. [v1.1 skyrių](#v11-struct-pakeista-klase))

### [v1.0](https://github.com/mantasjeznas/objektinis-programavimas-2/tree/v1.0)
- Skirstymas iškeltas į atskiras funkcijas, pridėtos 3 skirstymo strategijos `vector` ir `list` konteineriams
- Strategijos pasirinkimas skirstymo meniu ir greičio analizėje
- Greičio analizėje galima paleisti visas 3 strategijas su tais pačiais failais, rezultatai išvedami lentelėmis
- Meniu iškeltas į `Meniu.h`, failai pervadinti į `stud*.txt`, kodas supaprastintas
- Pridėtas `Makefile`

### [v0.3](https://github.com/mantasjeznas/objektinis-programavimas-2/tree/v0.3)
- Konteinerio (`vector` / `list`) pasirinkimas programos pradžioje
- Šablonai (`template`) rikiavimui, išvedimui ir pažymiams
- Objekto adreso spausdinimas įvedus studentą
- Greičio analizė su pasirinktu konteineriu, atskiras rūšiavimo laikas

<details>
<summary>v0.3 greičio rezultatai</summary>

#### \<vector\>
| failas | studentų | skaitymas, s | skirstymas, s | rašymas, s | rūšiavimas, s | bendras laikas s |
|---|---:|---:|---:|---:|---:|---:|
| stud1000.txt | 1000 | 0.0019629 | 0.0001115 | 0.0012659 | 0.0005125 | 0.0038528 |
| stud10000.txt | 10000 | 0.0100717 | 0.0005161 | 0.0023294 | 0.0037051 | 0.0166223 |
| stud100000.txt | 100000 | 0.058124 | 0.0037096 | 0.0204477 | 0.034671 | 0.116952 |
| stud1000000.txt | 1000000 | 0.592253 | 0.0546006 | 0.279484 | 0.440726 | 1.36706 |
| stud10000000.txt | 10000000 | 6.49013 | 0.629851 | 2.99189 | 5.94023 | 16.0521 |

Bendras visų failų laikas 17,5566 s

<img src="images/vector_laikai.png" width="400">
<br>

**Išvada**. Kuo didesnis failas, tuo ilgiau trunka visi etapai. Nuo 1 000 000 iki 10 000 000 studentų kiekvienas etapas išauga maždaug 11–14 kartų. Mažuose failuose ilgiausiai trunka skaitymas. Faile su 10 000 000 studentų skaitymas (6,49 s) ir rūšiavimas (5,94 s) užima daugiausiai laiko, rašymas trunka 2,99 s, o trumpiausiai trunka skirstymas (0,63 s).
<br>

#### \<list\>
| failas | studentų | skaitymas, s | skirstymas, s | rašymas, s | rūšiavimas, s | bendras laikas s |
|---|---:|---:|---:|---:|---:|---:|
| stud1000.txt | 1000 | 0.0019173 | 0.0001745 | 0.0035289 | 0.0002285 | 0.005849 |
| stud10000.txt | 10000 | 0.0106939 | 0.0013119 | 0.0026378 | 0.0032017 | 0.0178453 |
| stud100000.txt | 100000 | 0.0724235 | 0.0182655 | 0.041369 | 0.0445372 | 0.176595 |
| stud1000000.txt | 1000000 | 0.744151 | 0.230315 | 0.540531 | 0.991579 | 2.50658 |
| stud10000000.txt | 10000000 | 8.38451 | 2.81153 | 8.12095 | 16.0895 | 35.4065 |

Bendras visų failų laikas 38,1134 s

<img src="images/list_laikai.png" width="400">
<br>


**Išvada**. Su `std::list` didžiausiame faile bendras laikas yra 35,41 s, o su `vector` 16,05 s, todėl `list` apie 2,2 karto lėtesnis. Skaitymas lėtesnis apie 1,3 karto (8,38 s ir 6,49 s), skirstymas apie 4,5 karto (2,81 s ir 0,63 s), rašymas apie 2,7 karto (8,12 s ir 2,99 s). Rūšiavimas su `list` trunka 16,09 s ir yra ilgiausias etapas, o su `vector` 5,94 s (apie 2,7 karto). Su 1 000 ir 10 000 studentų `list` rūšiavimas buvo šiek tiek greitesnis, tačiau nuo 100 000 studentų `vector` greitesnis visuose etapuose. Tikėtina, kad taip yra todėl, kad `list` laiko kiekvieną studentą atskiroje atminties vietoje, o `vector` iš eilės, todėl kompiuteriui juos greičiau pasiekti.

#### Bendra išvada
`std::vector` yra tinkamesnis pasirinkimas didelėms studentų grupėms, nes visi etapai su juo trunka trumpiau, kai failuose yra 100 000 ir daugiau įrašų. Su mažesniais failais skirtumas nedidelis. Greitis didėjant failui auga maždaug proporcingai duomenų kiekiui abiem konteineriams.

<sub>laikai matuoti sekundėmis</sub>

</details>

### [v0.2](https://github.com/mantasjeznas/objektinis-programavimas-2/tree/v0.2)
- Rezultatų išvedimas į failą, atsitiktinių studentų failų generavimas
- Skirstymas į vargšiukus ir kietiakus, grupių išvedimas į failus
- Failų reorganizavimas (`.h` / `.cpp`)
- Greičio (spartos) analizė

### [v0.1](https://github.com/mantasjeznas/objektinis-programavimas-2/tree/v0.1)
- Duomenų nuskaitymas iš failo (`kursiokai.txt`), failo pavadinimą galima įvesti ranka
- Rikiavimas pagal vardą arba pavardę
- Rezultatų lentelė sulygiuota pagal duomenis

### [v.pradinė](https://github.com/mantasjeznas/objektinis-programavimas-2/tree/v.pradine)
- Galutinio balo skaičiavimas pagal vidurkį arba medianą
- Namų darbų įvedimas, kai pažymių skaičius nežinomas iš anksto
- Atsitiktinių pažymių generavimas
- Apsaugos nuo netinkamų reikšmių įvedimo
- Veiksmų meniu
