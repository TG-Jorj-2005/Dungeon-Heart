#include "model/LostState.hpp"
namespace dungeon::model {
bool LostState::move(GameModel&, Direction) { return false; }
GameStatus LostState::status() const noexcept { return GameStatus::Lost; }
}
