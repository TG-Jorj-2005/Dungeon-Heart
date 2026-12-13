#include "model/Level.hpp"
#include <optional>
#include <stdexcept>
#include <utility>
namespace dungeon::model {
Level::Level(std::string name, Grid grid, Position playerStart, Position keyStart)
    : name_(std::move(name)), grid_(std::move(grid)), playerStart_(playerStart), keyStart_(keyStart) {
    if (name_.empty()) throw std::invalid_argument("Level name cannot be empty");
    if (grid_.at(playerStart_) != CellType::Floor || grid_.at(keyStart_) != CellType::Floor)
        throw std::invalid_argument("Player and key must start on floor cells");
    if (playerStart_ == keyStart_) throw std::invalid_argument("Player and key cannot share a cell");
    if (!grid_.contains(CellType::Lock)) throw std::invalid_argument("Level needs at least one lock");
}
Level Level::fromText(const std::string& name, const std::vector<std::string>& rows) {
    if (rows.empty() || rows.front().empty()) throw std::invalid_argument("Level text is empty");
    const auto width = rows.front().size();
    std::optional<Position> player, key;
    std::vector<std::vector<CellType>> cells;
    for (std::size_t r = 0; r < rows.size(); ++r) {
        if (rows[r].size() != width) throw std::invalid_argument("Level rows must have equal width");
        std::vector<CellType> line;
        line.reserve(width);
        for (std::size_t c = 0; c < width; ++c) {
            const char ch = rows[r][c];
            const Position pos{static_cast<int>(r), static_cast<int>(c)};
            switch (ch) {
                case '#': line.push_back(CellType::Wall); break;
                case '.': line.push_back(CellType::Floor); break;
                case 'O': line.push_back(CellType::Hole); break;
                case 'L': line.push_back(CellType::Lock); break;
                case '@':
                    if (player) throw std::invalid_argument("Level has more than one player");
                    player = pos; line.push_back(CellType::Floor); break;
                case 'K':
                    if (key) throw std::invalid_argument("Level has more than one key");
                    key = pos; line.push_back(CellType::Floor); break;
                default: throw std::invalid_argument(std::string("Unknown level character: ") + ch);
            }
        }
        cells.push_back(std::move(line));
    }
    if (!player || !key) throw std::invalid_argument("Level needs one player (@) and one key (K)");
    return Level(name, Grid(std::move(cells)), *player, *key);
}
const std::string& Level::name() const noexcept { return name_; }
const Grid& Level::grid() const noexcept { return grid_; }
Position Level::playerStart() const noexcept { return playerStart_; }
Position Level::keyStart() const noexcept { return keyStart_; }
}
