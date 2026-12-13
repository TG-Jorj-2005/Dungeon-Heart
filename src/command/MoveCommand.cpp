#include "command/MoveCommand.hpp"
namespace dungeon::command {
MoveCommand::MoveCommand(model::GameModel& model, model::Direction direction) : model_(model), direction_(direction) {}
// Memento: snapshot before the move, so undo() can restore it.
bool MoveCommand::execute() { before_ = model_.save(); executed_ = model_.move(direction_); return executed_; }
void MoveCommand::undo() { if (executed_) model_.restore(before_); }
}
