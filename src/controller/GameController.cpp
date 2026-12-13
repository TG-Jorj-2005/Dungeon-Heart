#include "controller/GameController.hpp"
#include "command/MoveCommand.hpp"
#include "command/RestartCommand.hpp"
#include "command/UndoCommand.hpp"
#include <stdexcept>
namespace dungeon::controller {
GameController::GameController(std::vector<model::Level> levels)
    : levels_(std::move(levels)), model_(levels_.empty() ? model::Level::fromText("Fallback", {"#####", "#@KL#", "#####"}) : levels_.front()) {
    if (levels_.empty()) levels_.push_back(model_.level());
}
model::GameModel& GameController::model() noexcept { return model_; }
const model::GameModel& GameController::model() const noexcept { return model_; }
Screen GameController::screen() const noexcept { return screen_; }
std::size_t GameController::selectedLevel() const noexcept { return selectedLevel_; }
std::size_t GameController::levelCount() const noexcept { return levels_.size(); }
std::vector<std::string> GameController::levelNames() const {
    std::vector<std::string> names;
    names.reserve(levels_.size());
    for (const auto& level : levels_) names.push_back(level.name());
    return names;
}
bool GameController::move(model::Direction direction) {
    if (screen_ != Screen::Playing) return false;
    // Command: the invoker wraps the move and executes it through the history.
    const bool moved = history_.execute(std::make_unique<command::MoveCommand>(model_, direction));
    syncTerminalScreen(); return moved;
}
void GameController::restart() {
    if (screen_ != Screen::Playing && screen_ != Screen::Won && screen_ != Screen::Lost) return;
    history_.execute(std::make_unique<command::RestartCommand>(model_)); screen_ = Screen::Playing;
}
bool GameController::undo() {
    if (screen_ != Screen::Playing && screen_ != Screen::Won && screen_ != Screen::Lost) return false;
    const bool changed = command::UndoCommand(history_).execute(); syncTerminalScreen(); return changed;
}
void GameController::startLevel(std::size_t index) {
    if (index >= levels_.size()) return;
    selectedLevel_ = index; model_.loadLevel(levels_[index]); history_.clear(); screen_ = Screen::Playing;
}
void GameController::syncTerminalScreen() {
    if (model_.status() == model::GameStatus::Won) screen_ = Screen::Won;
    else if (model_.status() == model::GameStatus::Lost) screen_ = Screen::Lost;
    else if (screen_ == Screen::Won || screen_ == Screen::Lost) screen_ = Screen::Playing;
}
bool GameController::shouldExit() const noexcept { return exit_; }
void GameController::handle(UiAction action, std::size_t level) {
    switch (action) {
        case UiAction::Play: startLevel(selectedLevel_); break;
        case UiAction::LevelSelect: screen_ = Screen::LevelSelect; break;
        case UiAction::Exit: exit_ = true; break;
        case UiAction::Back: screen_ = Screen::MainMenu; break;
        case UiAction::SelectLevel: startLevel(level); break;
        case UiAction::NextLevel:
            if (selectedLevel_ + 1 < levels_.size()) startLevel(selectedLevel_ + 1);
            else screen_ = Screen::LevelSelect;
            break;
        case UiAction::Restart: restart(); break;
        case UiAction::Undo: undo(); break;
        case UiAction::Resume: if (screen_ == Screen::Paused) screen_ = Screen::Playing; break;
        case UiAction::Pause: if (screen_ == Screen::Playing) screen_ = Screen::Paused; break;
        case UiAction::MainMenu: screen_ = Screen::MainMenu; break;
        case UiAction::None: break;
    }
}
}
