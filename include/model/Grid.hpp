#pragma once
#include "model/CellType.hpp"
#include "model/Position.hpp"
#include <vector>
namespace dungeon::model {
class Grid {
public:
    explicit Grid(std::vector<std::vector<CellType>> cells);
    int rows() const noexcept;
    int cols() const noexcept;
    CellType at(Position position) const noexcept;
    bool contains(CellType type) const noexcept;
private:
    std::vector<std::vector<CellType>> cells_;
};
}
