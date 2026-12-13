#pragma once
#include "command/CommandHistory.hpp"
#include "model/GameModel.hpp"
#include "controller/UiAction.hpp"
#include <string>
#include <vector>
namespace dungeon::controller {
// MVC controller and Command invoker: every player action runs through history_ as a command.
class GameController {
public:
    explicit GameController(std::vector<model::Level> levels);
    model::GameModel& model() noexcept;
    const model::GameModel& model() const noexcept;
    Screen screen() const noexcept;
    std::size_t selectedLevel() const noexcept;
    std::size_t levelCount() const noexcept;
    std::vector<std::string> levelNames() const;
    bool move(model::Direction direction);
    void restart();
    bool undo();
    void handle(UiAction action, std::size_t level = 0);
    bool shouldExit() const noexcept;
private:
    void startLevel(std::size_t index);
    void syncTerminalScreen();
    std::vector<model::Level> levels_;
    model::GameModel model_;
    command::CommandHistory history_;
    Screen screen_{Screen::MainMenu};
    std::size_t selectedLevel_{0};
    bool exit_{false};
};
}
