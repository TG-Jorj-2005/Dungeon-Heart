#pragma once
#include "model/Direction.hpp"
#include "model/GameStatus.hpp"
namespace dungeon::model {
class GameModel;
// State (State): the same move behaves differently in each phase of the game.
class GameState {
public:
    virtual ~GameState() = default;
    virtual bool move(GameModel& model, Direction direction) = 0;
    virtual GameStatus status() const noexcept = 0;
};
}
