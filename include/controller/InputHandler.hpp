#pragma once
#include "controller/GameController.hpp"
#include "view/GraphicalView.hpp"
namespace dungeon::controller {
// MVC controller side: maps keyboard and mouse input to GameController calls.
class InputHandler {
public:
    void process(GameController& controller, view::GraphicalView& view) const;
};
}
