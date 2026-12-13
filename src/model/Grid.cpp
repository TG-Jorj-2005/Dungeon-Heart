#include "model/Grid.hpp"
#include <stdexcept>
#include <utility>
namespace dungeon::model {
Grid::Grid(std::vector<std::vector<CellType>> cells) : cells_(std::move(cells)) {
    if (cells_.empty() || cells_.front().empty()) throw std::invalid_argument("Grid cannot be empty");
    const auto width = cells_.front().size();
    for (const auto& row : cells_) if (row.size() != width) throw std::invalid_argument("Grid rows must have equal width");
}
int Grid::rows() const noexcept { return static_cast<int>(cells_.size()); }
int Grid::cols() const noexcept { return cells_.empty() ? 0 : static_cast<int>(cells_.front().size()); }
CellType Grid::at(Position p) const noexcept {
    if (p.row < 0 || p.row >= rows() || p.col < 0 || p.col >= cols()) return CellType::Wall;
    return cells_[static_cast<std::size_t>(p.row)][static_cast<std::size_t>(p.col)];
}
bool Grid::contains(CellType type) const noexcept {
    for (const auto& row : cells_) for (CellType cell : row) if (cell == type) return true;
    return false;
}
}
