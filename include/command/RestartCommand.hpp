#pragma once
#include "command/Command.hpp"
#include "model/GameModel.hpp"
namespace dungeon::command {
// Command (ConcreteCommand): a restart that can itself be undone.
class RestartCommand final : public Command {
public:
    explicit RestartCommand(model::GameModel& model);
    bool execute() override;
    void undo() override;
private:
    model::GameModel& model_;
    model::Memento before_{}; // Memento of the position before the restart
};
}
