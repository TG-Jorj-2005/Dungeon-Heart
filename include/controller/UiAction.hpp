#pragma once
namespace dungeon::controller {
// SelectLevel carries the level index as a separate argument (GameController::handle).
enum class UiAction { None, Play, LevelSelect, Exit, Back, SelectLevel, NextLevel, Restart, Undo, Resume, Pause, MainMenu };
enum class Screen { MainMenu, LevelSelect, Playing, Paused, Won, Lost };
}
