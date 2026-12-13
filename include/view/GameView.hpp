#pragma once
#include "model/Observer.hpp"
namespace dungeon::view {
// MVC view; every view is an Observer of the model.
class GameView : public model::Observer {
public:
    ~GameView() override = default;
    virtual void draw() = 0;
};
}
