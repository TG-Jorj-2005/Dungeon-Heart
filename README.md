# Dungeon Heart

Proiect C++17 cu joc puzzle 2D în raylib. Personajul în formă de inimă împinge cheia spre lacăt; pereții blochează mișcarea, iar găurile pierd nivelul atât când cheia este împinsă în ele, cât și când inima pășește într-o gaură. Găurile sunt invizibile: arată mereu ca podeaua, chiar și după ce cazi în ele. Grafica este desenată procedural, deci jocul nu are nevoie de asset-uri externe.

## Funcționalități

- Meniu principal, selectare nivel, pauză și ecrane de victorie/pierdere.
- 12 niveluri cu dificultate crescătoare (EASY → MEDIUM → HARD → EXPERT), încărcate din fișiere text validate la încărcare, plus fabrică cu aceleași niveluri incluse pentru fallback.
- Mișcare animată, desen procedural pentru inimă, cheie argintie, lacăt, pereți și găuri.
- Tastatură și mouse: WASD/săgeți, `R` restart, `U` sau `Ctrl+Z` undo, `Esc` pauză.
- MVC și cinci GoF: Factory Method, Command, Observer, State și Memento.
- Teste GoogleTest fără fereastră grafică, inclusiv un solver BFS care demonstrează că fiecare nivel are soluție și că dificultatea crește.

## Cerințe și compilare

Este necesar CMake 3.20+ și un compilator C++17. CMake descarcă raylib **6.2** și GoogleTest **1.17.0** la prima configurare, deci prima configurare cere acces la internet. Pe Fedora, instalează dependențele ferestrei raylib cu `sudo dnf install libX11-devel libXcursor-devel libXrandr-devel libXinerama-devel libXi-devel libXxf86vm-devel mesa-libGL-devel`. Pentru a configura și rula doar testele modelului, fără raylib sau fereastră, folosește `-DBUILD_GRAPHICAL_GAME=OFF -DBUILD_TESTING=ON`.

### Linux / macOS

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/dungeon_heart
```

### Windows 10/11, Visual Studio 2022

Instalează workload-ul **Desktop development with C++** și CMake. Din Developer PowerShell, în directorul proiectului:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\dungeon_heart.exe
```

Proiectul poate fi deschis în Visual Studio prin `File > Open > Folder`, în VS Code cu extensia CMake Tools sau în CLion prin `CMakeLists.txt`.

Pentru capturi sau pornire directă în nivel: `./build/dungeon_heart --start-game`.

## Controale

- `W/A/S/D` sau săgeți: mută inima.
- `R`: reia nivelul.
- `U` sau `Ctrl+Z`: anulează ultima comandă.
- `Esc`: pauză / continuare.
- Mouse: butoanele din meniuri și panoul jocului.

## Hărți

`#` perete, `.` podea, `O` gaură (invizibilă în joc), `L` lacăt, `@` inimă, `K` cheie. Rândurile care încep cu `;` sunt comentarii, iar primul comentariu este numele nivelului (de exemplu `; The First Key`). Nivelurile se încarcă în ordine din `levels/level1.txt`, `level2.txt`, … până la primul număr lipsă, deci pentru un nivel nou ajunge să adaugi `level13.txt`. Toate rândurile trebuie să aibă aceeași lățime, iar fiecare hartă trebuie să conțină o inimă, o cheie și cel puțin un lacăt.

## Niveluri și dificultate

Inima moare dacă intră într-o gaură. Cheia se pierde dacă este împinsă într-o gaură. Ambele situații termină nivelul, care poate fi reluat cu Undo sau Restart.

Găurile nu se văd niciodată: sunt desenate exact ca podeaua, deci jucătorul nu știe pe unde trebuie să ocolească. Nici după ce inima sau cheia cade într-o gaură, aceasta nu devine vizibilă; jucătorul trebuie să țină minte singur unde a căzut. Mesajul de pierdere spune doar cine a căzut (inima sau cheia).

Dificultatea fiecărui nivel este măsurată de testul `LevelProgressionTests`, care rezolvă harta cu BFS folosind chiar regulile din `GameModel`:

- **mutări**: lungimea celei mai scurte soluții;
- **împingeri**: câte mutări din soluție împing cheia;
- **ocoliri**: de câte ori cheia trebuie împinsă într-o direcție nouă, adică de câte ori inima trebuie să ocolească cheia;
- **capcane**: câți pași din soluție au o mutare greșită care aruncă inima sau cheia într-o gaură. Cum găurile sunt invizibile, sunt locurile în care jucătorul poate cădea fără avertisment.

| # | Nivel | Treaptă | Dimensiune | Gropi | Mutări | Împingeri | Ocoliri | Capcane |
|---:|---|---|---|---:|---:|---:|---:|---:|
| 1 | The First Key | EASY | 5×9 | 2 | 4 | 4 | 1 | 1 |
| 2 | The Dark Pit | EASY | 7×9 | 2 | 5 | 5 | 1 | 2 |
| 3 | The Long Hall | EASY | 6×9 | 2 | 9 | 5 | 2 | 2 |
| 4 | The Sunken Lock | MEDIUM | 7×7 | 2 | 13 | 7 | 3 | 3 |
| 5 | Crooked Cellar | MEDIUM | 7×9 | 3 | 17 | 8 | 4 | 4 |
| 6 | The Pit Gallery | MEDIUM | 7×9 | 3 | 21 | 8 | 5 | 5 |
| 7 | Edge of the Abyss | HARD | 7×9 | 3 | 26 | 10 | 6 | 6 |
| 8 | Winding Vault | HARD | 8×10 | 3 | 31 | 13 | 7 | 7 |
| 9 | The Hollow Halls | HARD | 9×12 | 3 | 36 | 13 | 8 | 8 |
| 10 | Maze of Pits | EXPERT | 10×11 | 3 | 42 | 14 | 9 | 9 |
| 11 | The Broken Bridge | EXPERT | 10×13 | 3 | 48 | 18 | 10 | 10 |
| 12 | Heart of the Dungeon | EXPERT | 9×14 | 3 | 57 | 26 | 11 | 11 |

Testul cere ca numărul de mutări să crească strict de la un nivel la altul și ca împingerile, ocolirile și capcanele să nu scadă niciodată. Treapta afișată în joc (EASY/MEDIUM/HARD/EXPERT) împarte lista ordonată în patru benzi egale. Nivelurile 1–3 sunt desenate manual. Nivelurile 4–12 au fost obținute cu o căutare locală care a modificat hărțile spre ținta de dificultate a fiecărei trepte, apoi au fost verificate cu solver-ul.

Fiecare nivel are doar 2 gropi ascunse (nivelurile 1–4) sau 3 (nivelurile 5–12). Restul gropilor din hărțile generate au devenit pereți vizibili, iar soluțiile au rămas aceleași, pentru că pentru soluție o groapă și un perete sunt echivalente. Gropile rămase au fost alese cu solver-ul dintre celulele de lângă traseul optim, ca să încurce: stau acolo unde o mutare firească te aruncă în gol. Au fost respectate trei condiții: nu schimbă soluția optimă, nu izolează nicio zonă de podea și sunt depărtate una de alta. `LevelProgressionTests.EveryLevelHidesOnlyTwoOrThreeHoles` verifică limita de gropi.

## Capturi de ecran

![Selectarea nivelului](docs/screenshots/level-select.png)

![Nivelul 1 Dungeon Heart](docs/screenshots/level1.png)

![Nivelul 12 Dungeon Heart](docs/screenshots/level12.png)

## Arhitectură și documentație

- [MVC și fluxul jocului](docs/Architecture.md)
- [Cele cinci șabloane GoF](docs/DesignPatterns.md)
- [Analiza stabilității](docs/StabilityAnalysis.md)
- [Planul și rezultatele testelor](docs/TestPlan.md)
