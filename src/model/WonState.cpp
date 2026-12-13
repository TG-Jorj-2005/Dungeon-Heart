#include "model/WonState.hpp"
namespace dungeon::model {
bool WonState::move(GameModel&, Direction) { return false; }
GameStatus WonState::status() const noexcept { return GameStatus::Won; }
}
