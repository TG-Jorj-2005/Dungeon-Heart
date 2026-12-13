#pragma once
#include "factory/LevelFactory.hpp"
namespace dungeon::factory {
// Factory Method (ConcreteCreator): builds the same levels from maps compiled into the program.
class BuiltInLevelFactory final : public LevelFactory {
public:
    std::vector<model::Level> createLevels() const override;
};
}
