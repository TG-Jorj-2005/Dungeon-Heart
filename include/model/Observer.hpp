#pragma once
namespace dungeon::model {
// Observer (Observer): GameModel calls update() after every change.
class Observer {
public:
    virtual ~Observer() = default;
    virtual void update() = 0;
};
}
