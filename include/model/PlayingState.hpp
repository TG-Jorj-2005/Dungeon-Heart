#pragma once
#include "model/GameState.hpp"
namespace dungeon::model {
// State (ConcreteState): moves follow the game rules (GameModel::applyMove).
class PlayingState final : public GameState {
public:
    bool move(GameModel& model, Direction direction) override;
    GameStatus status() const noexcept override;
};
}
