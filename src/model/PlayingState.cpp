#include "model/PlayingState.hpp"
#include "model/GameModel.hpp"
namespace dungeon::model {
bool PlayingState::move(GameModel& model, Direction direction) { return model.applyMove(direction); }
GameStatus PlayingState::status() const noexcept { return GameStatus::Playing; }
}
