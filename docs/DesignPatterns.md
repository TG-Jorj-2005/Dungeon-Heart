# Șabloane de proiectare

MVC este arhitectura, nu un al șaselea GoF. Implementarea folosește exact cele cinci șabloane cerute.

## Factory Method

`factory::LevelFactory` definește `createLevels()`. `TextLevelFactory` încarcă și validează fișierele numerotate `levels/level1.txt`, `level2.txt`, … până la primul număr lipsă, citind numele nivelului din primul comentariu `;`. `BuiltInLevelFactory` produce aceleași 12 niveluri, compilate în program. Produsul este `model::Level`. App poate schimba fabrica fără să schimbe modelul sau jocul.

## Command

`Command` declară `execute()` și `undo()`. `MoveCommand` păstrează un Memento înainte de mișcare; `RestartCommand` păstrează poziția anterioară restartului; `UndoCommand` cere caretaker-ului să execute undo și nu este adăugată în istoric. `CommandHistory` păstrează doar comenzile al căror `execute()` reușește. `GameController` este invoker, iar `GameModel` receiver.

## Observer

`GameModel` notifică interfața `Observer` după orice schimbare validă/restaurare. `GameView` extinde Observer; `GraphicalView` este observatorul concret și pornește animația de la starea vizuală curentă spre pozițiile actualizate. Modelul nu cunoaște raylib sau view-ul concret.

## State

`GameModel` deține o stare polimorfică. `PlayingState` delegă mutarea la regulile modelului; `WonState` și `LostState` refuză mutările normale. Tranziția spre `WonState` se face la împingerea cheii pe lacăt. Tranziția spre `LostState` are loc când cheia este împinsă într-o gaură sau când inima pășește într-o gaură.

## Memento

`GameModel::save()` produce un `Memento` cu pozițiile, starea și contorul mutărilor. Pozițiile sunt valori, fără aliasing. `MoveCommand` și `RestartCommand` păstrează snapshot-uri; `CommandHistory` este caretaker-ul. Restart resetează la Memento-ul inițial; Undo poate restaura și starea Won/Lost.
