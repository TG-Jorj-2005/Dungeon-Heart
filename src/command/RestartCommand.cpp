#include "command/RestartCommand.hpp"
namespace dungeon::command {
RestartCommand::RestartCommand(model::GameModel& model) : model_(model) {}
bool RestartCommand::execute() { before_ = model_.save(); model_.restart(); return true; }
void RestartCommand::undo() { model_.restore(before_); }
}
