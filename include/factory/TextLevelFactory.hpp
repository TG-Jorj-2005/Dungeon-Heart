#pragma once
#include "factory/LevelFactory.hpp"
#include <filesystem>
namespace dungeon::factory {
// Factory Method (ConcreteCreator): builds the levels from levels/levelN.txt.
class TextLevelFactory final : public LevelFactory {
public:
    explicit TextLevelFactory(std::filesystem::path directory);
    std::vector<model::Level> createLevels() const override;
private:
    std::filesystem::path directory_;
};
}
