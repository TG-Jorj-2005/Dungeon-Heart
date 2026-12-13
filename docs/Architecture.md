# Arhitectură

## Jocul

Dungeon Heart este un puzzle pe grilă. Jucătorul împinge o singură cheie către lacăt. Nu poate trage cheia, nu trece prin pereți și nu poate păși pe lacăt. Nivelul este pierdut dacă cheia este împinsă într-o gaură sau dacă inima pășește într-o gaură (`GameModel::heartFell()` spune care dintre ele a căzut). Găurile sunt invizibile: modelul le cunoaște (`CellType::Hole`) și aplică regula, dar `GraphicalView` le desenează mereu exact ca podeaua, inclusiv după o cădere. Cheia ajunsă la lacăt câștigă nivelul. Undo și restart fac parte din modelul proiectului.

Jocul are 12 niveluri ordonate după dificultate. Ecranul de selecție le grupează în patru trepte (EASY, MEDIUM, HARD, EXPERT), iar `LevelProgressionTests` verifică automat că fiecare are soluție și că dificultatea măsurată crește (vezi tabelul din `README.md`).

## MVC

- **Model** (`include/model`, `src/model`) deține grila, pozițiile, regulile, numărul mutărilor și starea `Playing/Won/Lost`. Nu include raylib și nu citește input.
- **View** (`include/view`, `src/view`) desenează meniurile, grila, HUD-ul și animațiile. `GraphicalView` observă modelul și nu schimbă regulile.
- **Controller** (`include/controller`, `src/controller`) mapează evenimente raylib și acțiunile de UI în comenzi; decide tranzițiile între scene.
- **App** construiește fabrica, controllerul și fereastra, apoi rulează game loop-ul.

```mermaid
flowchart LR
  app[app::Application] --> controller[controller::GameController]
  app --> input[controller::InputHandler]
  app --> view[view::GraphicalView]
  app --> factory[factory::TextLevelFactory / BuiltInLevelFactory]
  input --> controller
  input --> view
  controller --> model[model::GameModel]
  controller --> command[command::CommandHistory + Commands]
  view --> model
  factory --> model
  command --> model
```

## Game loop și animație

`Application::run()` procesează evenimente, desenează cadrul și repetă la 60 FPS. Comanda schimbă imediat pozițiile discrete din model. Observer-ul păstrează poziția vizuală anterioară și GraphicalView interpolează către noua poziție în 150 ms. Inputul repetat de mișcare este ignorat pe durata animației; undo și restart rămân disponibile.

## Diagrama de clase

```mermaid
classDiagram
  namespace model {
    class Level
    class Grid
    class GameModel
    class Memento
    class Observer { <<interface>> }
    class GameState { <<interface>> }
    class PlayingState
    class WonState
    class LostState
  }
  namespace command {
    class Command { <<interface>> }
    class MoveCommand
    class RestartCommand
    class UndoCommand
    class CommandHistory
  }
  namespace factory {
    class LevelFactory { <<interface>> }
    class TextLevelFactory
    class BuiltInLevelFactory
  }
  namespace view {
    class GameView { <<abstract>> }
    class GraphicalView
  }
  namespace controller {
    class GameController
    class InputHandler
  }
  Observer <|-- GameView
  GameView <|-- GraphicalView
  GameState <|.. PlayingState
  GameState <|.. WonState
  GameState <|.. LostState
  GameModel o-- Level
  GameModel --> GameState
  GameModel ..> Memento
  GameModel --> Observer
  Command <|.. MoveCommand
  Command <|.. RestartCommand
  Command <|.. UndoCommand
  CommandHistory o-- Command
  MoveCommand --> GameModel
  RestartCommand --> GameModel
  LevelFactory <|-- TextLevelFactory
  LevelFactory <|-- BuiltInLevelFactory
  LevelFactory ..> Level
  GameController --> GameModel
  GameController --> CommandHistory
  InputHandler --> GameController
  InputHandler --> GraphicalView
  GraphicalView --> GameModel
```

## Diagrama de secvență: împingerea cheii

```mermaid
sequenceDiagram
  participant I as InputHandler
  participant C as GameController
  participant H as CommandHistory
  participant M as GameModel
  participant S as PlayingState
  participant V as GraphicalView
  I->>C: move(Right)
  C->>H: execute(MoveCommand)
  H->>M: save() apoi move(Right)
  M->>S: move(model, Right)
  S->>M: applyMove(Right)
  M->>V: update() (Observer)
  M-->>H: mutare validă
  H-->>C: păstrează comanda
  C-->>I: actualizează scena dacă a câștigat/pierdut
  I->>V: draw() în cadrele următoare
```

## Captură reală

Capturile `screenshots/level-select.png`, `screenshots/level1.png` și `screenshots/level12.png` sunt randate de `GraphicalView` cu raylib, într-o fereastră ascunsă, pe aceeași rezoluție implicită de 1040×740.
