#pragma once
#include "command/Command.hpp"
#include "command/CommandHistory.hpp"
namespace dungeon::command {
// Command (ConcreteCommand): asks the history to undo; it is never stored in it.
class UndoCommand final : public Command {
public:
    explicit UndoCommand(CommandHistory& history);
    bool execute() override;
    void undo() override;
private:
    CommandHistory& history_;
};
}
