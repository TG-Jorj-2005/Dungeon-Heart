// Solves every shipped level with a breadth-first search that drives the real GameModel rules,
// then checks that the levels are winnable and ordered from easiest to hardest.
#include "controller/GameController.hpp"
#include "factory/BuiltInLevelFactory.hpp"
#include "model/GameModel.hpp"
#include <gtest/gtest.h>
#include <array>
#include <deque>
#include <iostream>
#include <optional>
#include <vector>
using namespace dungeon;
using model::Direction;
using model::GameStatus;
using model::Position;
namespace {
constexpr std::array<Direction, 4> Directions{Direction::Up, Direction::Down, Direction::Left, Direction::Right};

struct Difficulty {
    unsigned int moves{0};  // shortest winning route
    unsigned int pushes{0}; // moves on that route that push the key
    unsigned int turns{0};  // times the key must be pushed in a new direction (heart walks around it)
    unsigned int traps{0};  // steps on that route where one wrong move drops heart or key into a hole
    std::vector<Direction> route;
};

model::Memento at(Position player, Position key) { return {player, key, GameStatus::Playing, 0}; }

std::optional<Difficulty> analyse(const model::Level& level) {
    model::GameModel game(level);
    const int cells = level.grid().rows() * level.grid().cols();
    const auto index = [&](Position p) { return p.row * level.grid().cols() + p.col; };
    const auto stateOf = [&](Position player, Position key) { return index(player) * cells + index(key); };
    struct Parent { int state; Direction direction; };
    std::vector<std::optional<Parent>> parent(static_cast<std::size_t>(cells * cells));
    std::vector<bool> seen(parent.size(), false);
    std::vector<std::pair<Position, Position>> positions(parent.size());
    std::deque<int> queue;
    const int start = stateOf(level.playerStart(), level.keyStart());
    seen[static_cast<std::size_t>(start)] = true;
    positions[static_cast<std::size_t>(start)] = {level.playerStart(), level.keyStart()};
    queue.push_back(start);
    std::optional<Parent> winning;
    while (!queue.empty() && !winning) {
        const int state = queue.front(); queue.pop_front();
        const auto [player, key] = positions[static_cast<std::size_t>(state)];
        for (Direction direction : Directions) {
            game.restore(at(player, key));
            if (!game.move(direction) || game.status() == GameStatus::Lost) continue;
            if (game.status() == GameStatus::Won) { winning = Parent{state, direction}; break; }
            const int next = stateOf(game.player(), game.key());
            if (seen[static_cast<std::size_t>(next)]) continue;
            seen[static_cast<std::size_t>(next)] = true;
            parent[static_cast<std::size_t>(next)] = Parent{state, direction};
            positions[static_cast<std::size_t>(next)] = {game.player(), game.key()};
            queue.push_back(next);
        }
    }
    if (!winning) return std::nullopt;
    Difficulty result;
    result.route.push_back(winning->direction);
    for (int state = winning->state; parent[static_cast<std::size_t>(state)]; state = parent[static_cast<std::size_t>(state)]->state)
        result.route.insert(result.route.begin(), parent[static_cast<std::size_t>(state)]->direction);
    result.moves = static_cast<unsigned int>(result.route.size());
    model::GameModel replay(level);
    std::optional<Direction> lastPush;
    for (Direction direction : result.route) {
        const model::Memento before = replay.save();
        for (Direction probe : Directions) {
            replay.restore(before);
            if (replay.move(probe) && replay.status() == GameStatus::Lost) { ++result.traps; break; }
        }
        replay.restore(before);
        const Position keyBefore = replay.key();
        replay.move(direction);
        if (replay.key() != keyBefore) {
            ++result.pushes;
            if (lastPush != direction) ++result.turns;
            lastPush = direction;
        }
    }
    return result;
}

std::vector<Difficulty> analyseAll(const std::vector<model::Level>& levels) {
    std::vector<Difficulty> all;
    for (const auto& level : levels) {
        const auto difficulty = analyse(level);
        EXPECT_TRUE(difficulty.has_value()) << level.name() << " has no winning route";
        all.push_back(difficulty.value_or(Difficulty{}));
    }
    return all;
}
}

TEST(LevelProgressionTests, GameShipsAtLeastTenLevels) {
    EXPECT_GE(factory::BuiltInLevelFactory().createLevels().size(), 10U);
}

TEST(LevelProgressionTests, EveryLevelHidesOnlyTwoOrThreeHoles) {
    for (const auto& level : factory::BuiltInLevelFactory().createLevels()) {
        int holes = 0;
        for (int r = 0; r < level.grid().rows(); ++r)
            for (int c = 0; c < level.grid().cols(); ++c)
                if (level.grid().at({r, c}) == model::CellType::Hole) ++holes;
        EXPECT_GE(holes, 2) << level.name();
        EXPECT_LE(holes, 3) << level.name();
    }
}

TEST(LevelProgressionTests, EveryLevelIsWinnableThroughTheController) {
    const auto levels = factory::BuiltInLevelFactory().createLevels();
    const auto difficulty = analyseAll(levels);
    controller::GameController game(levels);
    for (std::size_t i = 0; i < levels.size(); ++i) {
        game.handle(controller::UiAction::SelectLevel, i);
        ASSERT_EQ(game.selectedLevel(), i);
        for (Direction direction : difficulty[i].route) ASSERT_TRUE(game.move(direction)) << levels[i].name();
        EXPECT_EQ(game.screen(), controller::Screen::Won) << levels[i].name();
        EXPECT_EQ(game.model().moves(), difficulty[i].moves);
    }
}

TEST(LevelProgressionTests, DifficultyGrowsFromLevelToLevel) {
    const auto levels = factory::BuiltInLevelFactory().createLevels();
    const auto d = analyseAll(levels);
    for (std::size_t i = 0; i < d.size(); ++i) {
        const auto& lvl = d[i];
        std::cout << "[ level " << (i + 1) << " ] " << levels[i].name() << ": moves=" << lvl.moves << " pushes=" << lvl.pushes
                  << " turns=" << lvl.turns << " traps=" << lvl.traps << '\n';
    }
    for (std::size_t i = 1; i < d.size(); ++i) {
        SCOPED_TRACE(levels[i].name());
        EXPECT_GT(d[i].moves, d[i - 1].moves);
        EXPECT_GE(d[i].pushes, d[i - 1].pushes);
        EXPECT_GE(d[i].turns, d[i - 1].turns);
        EXPECT_GE(d[i].traps, d[i - 1].traps);
    }
    ASSERT_GE(d.size(), 10U);
    EXPECT_GE(d.front().traps, 1U); // even the first level has a hole next to its route
    EXPECT_GE(d.back().moves, 5 * d.front().moves);
    EXPECT_GE(d.back().turns, 10U);
}

TEST(LevelProgressionTests, SolverSeesHeartHolesAsDeadly) {
    // The only short route walks through the hole; the safe route goes around it.
    const auto level = model::Level::fromText("detour", {"#######", "#@O.KL#", "#.....#", "#######"});
    const auto d = analyse(level);
    ASSERT_TRUE(d.has_value());
    EXPECT_EQ(d->moves, 5U);
    EXPECT_GE(d->traps, 1U);
}
