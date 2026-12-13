# Teste

Testele GoogleTest rulează pe `dungeon_heart_core`, fără inițializarea ferestrei raylib.

| Cerință | Test |
|---|---|
| T1 mutare pe podea și contor | `ModelTests.T1MoveOnFloor` |
| T2 împingere spre perete refuzată | `ModelTests.T2KeyCannotBePushedIntoWall` |
| T3 gaură -> LostState și mișcare blocată | `ModelTests.T3PushingKeyIntoHoleLoses` |
| T4 lacăt -> WonState și mișcare blocată | `ModelTests.T4PushingKeyIntoLockWins` |
| T5 un update pentru o mutare validă | `ModelTests.T5ObserverIsNotifiedOnceForValidMove` |
| T6 inima intră în gaură -> LostState | `ModelTests.T6HeartWalkingIntoHoleLoses`, `ControllerTests.HeartFallingIntoHoleShowsLostScreen` |
| cauza pierderii (inimă vs. cheie) | `ModelTests.KeyFallingIntoHoleIsNotReportedAsHeartFall`, `FactoryTests.DarkPitDemonstratesBothHoleLosses` |
| ocolirea găurilor și lacătul blocat pentru inimă | `ModelTests.HeartCanWalkAroundHolesAndStillWin`, `ModelTests.HeartStillCannotWalkOntoLock` |
| restart la snapshot inițial | `ModelTests.RestartRestoresInitialSnapshot` |
| mutări invalide fără notificare/istoric | `ModelTests.InvalidMoveDoesNotNotifyObserver`, `CommandTests.InvalidMovesNeverEnterHistory` |
| undo exact și undo fără istoric | `CommandTests.UndoRestoresExactMemento`, `CommandTests.InvalidMovesNeverEnterHistory` |
| undo după câștig/pierdere | `CommandTests.UndoAfterWinRestoresPlayingState`, `CommandTests.UndoAfterLossRestoresPlayingState`, `CommandTests.UndoAfterHeartFallsRestoresPlayingState` |
| undo după restart | `CommandTests.UndoRestartRestoresPreRestartStateWithoutRecursiveHistory` |
| restart după câștig/pierdere | `ControllerTests.RestartAfterWinRestoresInitialState`, `ControllerTests.RestartAfterLossRestoresInitialState` |
| nivel următor curăță istoricul | `ControllerTests.NextLevelStartsCleanAndClearsUndoHistory` |
| pauză/continuare | `ControllerTests.PauseAndResumeReturnToTheCorrectScene` |
| selectarea oricărui nivel, index invalid ignorat, nume în ordine | `ControllerTests.LevelSelectStartsTheChosenLevel`, `ControllerTests.SelectingAMissingLevelIsIgnored`, `ControllerTests.LevelNamesFollowLevelOrder` |
| fabrică built-in și fișiere text (12 niveluri, nume din `;`, oprire la primul fișier lipsă, director gol) | `FactoryTests.*` |
| fișierele din `levels/` sunt identice cu nivelurile built-in | `FactoryTests.ShippedLevelFilesMatchBuiltInLevels` |
| minimum 10 niveluri | `LevelProgressionTests.GameShipsAtLeastTenLevels` |
| fiecare nivel are doar 2–3 gropi ascunse | `LevelProgressionTests.EveryLevelHidesOnlyTwoOrThreeHoles` |
| fiecare nivel are soluție, jucată prin controller | `LevelProgressionTests.EveryLevelIsWinnableThroughTheController` |
| dificultate crescătoare: mutări strict crescătoare; împingeri, ocoliri și capcane care nu scad | `LevelProgressionTests.DifficultyGrowsFromLevelToLevel` |
| solver-ul tratează gaura ca mortală pentru inimă | `LevelProgressionTests.SolverSeesHeartHolesAsDeadly` |

Rulează `ctest --test-dir build --output-on-failure`. Rezultat în mediul de dezvoltare: aplicația principală și raylib 6.2 se configurează și se compilează integral, iar **38/38 teste trec**. `LevelProgressionTests` rezolvă cu BFS fiecare dintre cele 12 niveluri folosind `GameModel`, rejoacă soluția prin `GameController` și afișează metricile de dificultate (`./build/dungeon_heart_tests --gtest_filter=LevelProgressionTests.*`). Testele nu inițializează raylib. Invizibilitatea găurilor ține doar de desenare (`GraphicalView::drawCell` nu desenează niciodată o gaură) și a fost verificată pe capturi, nu prin teste automate. Capturile din `docs/screenshots/` sunt randate de `GraphicalView` într-o fereastră raylib ascunsă. Nu au fost automatizate clickurile/tastatura în fereastră.
