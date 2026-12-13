#pragma once
#include "model/Level.hpp"
#include <vector>
namespace dungeon::factory {
// Factory Method (Creator): createLevels() is the factory method; the Product is model::Level.
class LevelFactory {
public:
    virtual ~LevelFactory() = default;
    virtual std::vector<model::Level> createLevels() const = 0;
};
}
