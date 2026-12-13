#pragma once
namespace dungeon::app {
// Wires the MVC parts together and picks the Factory Method ConcreteCreator.
class Application {
public:
    int run(bool startInGame = false) const;
};
}
