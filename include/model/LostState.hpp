#pragma once
#include "model/GameState.hpp"
namespace dungeon::model {
// State (ConcreteState): the heart or the key fell, moves are ignored.
class LostState final : public GameState {
public:
    bool move(GameModel&, Direction) override;
    GameStatus status() const noexcept override;
};
}
