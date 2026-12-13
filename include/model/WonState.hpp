#pragma once
#include "model/GameState.hpp"
namespace dungeon::model {
// State (ConcreteState): the level is won, moves are ignored.
class WonState final : public GameState {
public:
    bool move(GameModel&, Direction) override;
    GameStatus status() const noexcept override;
};
}
