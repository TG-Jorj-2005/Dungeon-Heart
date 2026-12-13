#pragma once
#include "model/Grid.hpp"
#include <string>
#include <vector>
namespace dungeon::model {
// Factory Method (Product): what every LevelFactory creates.
class Level {
public:
    Level(std::string name, Grid grid, Position playerStart, Position keyStart);
    static Level fromText(const std::string& name, const std::vector<std::string>& rows);
    const std::string& name() const noexcept;
    const Grid& grid() const noexcept;
    Position playerStart() const noexcept;
    Position keyStart() const noexcept;
private:
    std::string name_;
    Grid grid_;
    Position playerStart_;
    Position keyStart_;
};
}
