# Analiza stabilității pachetelor

Numărăm tipurile interne `class`/`struct`; enumerările, funcțiile libere și tipurile din raylib/GoogleTest nu intră în numitor. `Ca` numără tipurile externe distincte care folosesc pachetul; `Ce` numără tipurile externe distincte folosite de acel pachet. Dependențele între tipuri din același pachet nu intră în `Ca/Ce`.

| Pachet | Tipuri / abstracte | Dependențe externe (`Ce`) | `Ce` | Tipuri externe dependente (`Ca`) | `Ca` | `I=Ce/(Ce+Ca)` | `A` | `D=|A+I-1|` |
|---|---:|---|---:|---|---:|---:|---:|---:|
| model | 11 / 2 (`Observer`, `GameState`) | — | 0 | `MoveCommand`, `RestartCommand`, `LevelFactory`, `BuiltInLevelFactory`, `TextLevelFactory`, `GameView`, `GraphicalView`, `GameController`, `InputHandler`, `Application` | 10 | 0.00 | 0.18 | 0.82 |
| command | 5 / 1 (`Command`) | `GameModel`, `Memento` | 2 | `GameController` | 1 | 0.67 | 0.20 | 0.13 |
| factory | 3 / 1 (`LevelFactory`) | `Level` | 1 | `Application` | 1 | 0.50 | 0.33 | 0.17 |
| view | 2 / 1 (`GameView`) | `Observer`, `GameModel`, `Level`, `Grid` | 4 | `InputHandler`, `Application` | 2 | 0.67 | 0.50 | 0.17 |
| controller | 2 / 0 | `GameModel`, `Level`, `CommandHistory`, `MoveCommand`, `RestartCommand`, `UndoCommand`, `GraphicalView` | 7 | `Application` | 1 | 0.88 | 0.00 | 0.12 |
| app | 1 / 0 (`Application`) | `GameController`, `InputHandler`, `TextLevelFactory`, `BuiltInLevelFactory`, `GraphicalView`, `Level` | 6 | — | 0 | 1.00 | 0.00 | 0.00 |

Valorile se bazează pe referințele de tip din implementare (`include/` și `src/`), nu pe simpla prezență a unui `#include`. `Direction`, `CellType`, `GameStatus`, `Screen` și `UiAction` sunt enumerări; `Delta` este inclus în totalul de 11 tipuri din `model`, dar nu apare în lista dependențelor externe, fiind folosit doar în interiorul pachetului. Biblioteca raylib este o dependență externă a view/app; GoogleTest este doar pentru teste, iar ambele sunt excluse din matricea internă.

## Stable Dependencies Principle

Dependențele interne merg spre pachete cu instabilitate mai mică: `app` (1.00) către `controller` (0.88), `view` (0.67) și `factory` (0.50); `controller`, `view`, `command` și `factory` către `model` (0.00). Modelul nu depinde de UI, input, fabrici sau comenzi. În aceste dependențe nu apare o încălcare a Stable Dependencies Principle.

`model` are D ridicat fiindcă este foarte stabil și are puține interfețe abstracte. Este o observație de poziționare în secvența principală, nu un defect funcțional; extragerea interfețelor model într-un pachet separat ar schimba metrica, dar nu este necesară pentru acest prototip.
