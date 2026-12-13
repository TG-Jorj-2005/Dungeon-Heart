#pragma once
#include "model/GameStatus.hpp"
#include "model/Position.hpp"
namespace dungeon::model {
// Memento: a value snapshot of the model (positions, status, moves) for undo and restart.
struct Memento {
    Position player;
    Position key;
    GameStatus status;
    unsigned int moves;
};
}
