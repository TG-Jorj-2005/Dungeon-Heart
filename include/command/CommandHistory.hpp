#pragma once
#include "command/Command.hpp"
#include <memory>
#include <vector>
namespace dungeon::command {
// Command history and Memento caretaker: keeps the executed commands, which hold the snapshots.
class CommandHistory {
public:
    bool execute(std::unique_ptr<Command> command);
    bool undo();
    void clear() noexcept;
    std::size_t size() const noexcept;
private:
    std::vector<std::unique_ptr<Command>> history_;
};
}
