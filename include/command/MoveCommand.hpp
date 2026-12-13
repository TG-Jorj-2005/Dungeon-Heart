#pragma once
#include "command/Command.hpp"
#include "model/GameModel.hpp"
namespace dungeon::command {
// Command (ConcreteCommand): one step of the heart; the Receiver is GameModel.
class MoveCommand final : public Command {
public:
    MoveCommand(model::GameModel& model, model::Direction direction);
    bool execute() override;
    void undo() override;
private:
    model::GameModel& model_;
    model::Direction direction_;
    model::Memento before_{}; // Memento taken in execute(), restored by undo()
    bool executed_{false};
};
}
