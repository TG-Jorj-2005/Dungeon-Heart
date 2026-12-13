#include "command/UndoCommand.hpp"
namespace dungeon::command {
UndoCommand::UndoCommand(CommandHistory& history) : history_(history) {}
bool UndoCommand::execute() { return history_.undo(); }
void UndoCommand::undo() {}
}
