#include "command/CommandHistory.hpp"
namespace dungeon::command {
bool CommandHistory::execute(std::unique_ptr<Command> command) {
    if (!command || !command->execute()) return false;
    history_.push_back(std::move(command)); return true;
}
bool CommandHistory::undo() {
    if (history_.empty()) return false;
    auto command = std::move(history_.back()); history_.pop_back(); command->undo(); return true;
}
void CommandHistory::clear() noexcept { history_.clear(); }
std::size_t CommandHistory::size() const noexcept { return history_.size(); }
}
