#include "factory/BuiltInLevelFactory.hpp"
#include "factory/TextLevelFactory.hpp"
#include "model/GameModel.hpp"
#include "model/Direction.hpp"
#include "model/GameStatus.hpp"
#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#ifndef DUNGEON_HEART_LEVELS_DIR
#define DUNGEON_HEART_LEVELS_DIR "levels"
#endif
using namespace dungeon;
namespace {
std::filesystem::path freshDirectory(const char* name) {
    const auto dir = std::filesystem::temp_directory_path() / name;
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir);
    return dir;
}
void expectSameLevel(const model::Level& a, const model::Level& b) {
    EXPECT_EQ(a.name(), b.name());
    ASSERT_EQ(a.grid().rows(), b.grid().rows()) << a.name();
    ASSERT_EQ(a.grid().cols(), b.grid().cols()) << a.name();
    for (int r = 0; r < a.grid().rows(); ++r)
        for (int c = 0; c < a.grid().cols(); ++c)
            EXPECT_EQ(a.grid().at({r, c}), b.grid().at({r, c})) << a.name() << " at " << r << "," << c;
    EXPECT_EQ(a.playerStart(), b.playerStart()) << a.name();
    EXPECT_EQ(a.keyStart(), b.keyStart()) << a.name();
}
}
TEST(FactoryTests, BuiltInFactoryProvidesTwelveValidLevels) {
    const auto levels = factory::BuiltInLevelFactory().createLevels();
    ASSERT_EQ(levels.size(), 12U);
    for (const auto& level : levels) {
        EXPECT_GT(level.grid().rows(), 2);
        EXPECT_GT(level.grid().cols(), 2);
        EXPECT_LE(level.grid().cols(), 15) << level.name() << " would not fit the window";
        EXPECT_LE(level.grid().rows(), 12) << level.name() << " would not fit the window";
        EXPECT_TRUE(level.grid().contains(model::CellType::Lock));
    }
}
TEST(FactoryTests, TextFactoryLoadsNumberedFilesUntilTheFirstGap) {
    const auto dir = freshDirectory("dungeon_heart_factory_test");
    for (int i : {1, 2, 3, 5}) {
        std::ofstream out(dir / ("level" + std::to_string(i) + ".txt"));
        out << "#####\n#@KL#\n#####\n";
    }
    const auto levels = factory::TextLevelFactory(dir).createLevels();
    EXPECT_EQ(levels.size(), 3U);
    EXPECT_EQ(levels[0].playerStart(), (model::Position{1, 1}));
    EXPECT_EQ(levels[0].name(), "Level 1");
    std::filesystem::remove_all(dir);
}
TEST(FactoryTests, TextFactoryReadsTheLevelNameFromTheFirstComment) {
    const auto dir = freshDirectory("dungeon_heart_factory_name_test");
    {
        std::ofstream out(dir / "level1.txt");
        out << ";   The Named Room  \r\n; second comment is ignored\n#####\n#@KL#\n#####\n";
    }
    const auto levels = factory::TextLevelFactory(dir).createLevels();
    ASSERT_EQ(levels.size(), 1U);
    EXPECT_EQ(levels[0].name(), "The Named Room");
    EXPECT_EQ(levels[0].grid().rows(), 3);
    std::filesystem::remove_all(dir);
}
TEST(FactoryTests, TextFactoryWithoutLevelFilesThrows) {
    const auto dir = freshDirectory("dungeon_heart_factory_empty_test");
    EXPECT_THROW(factory::TextLevelFactory(dir).createLevels(), std::runtime_error);
    std::filesystem::remove_all(dir);
}
TEST(FactoryTests, ShippedLevelFilesMatchBuiltInLevels) {
    const auto files = factory::TextLevelFactory(DUNGEON_HEART_LEVELS_DIR).createLevels();
    const auto builtIn = factory::BuiltInLevelFactory().createLevels();
    ASSERT_EQ(files.size(), builtIn.size());
    for (std::size_t i = 0; i < files.size(); ++i) expectSameLevel(files[i], builtIn[i]);
}
TEST(FactoryTests, InvalidRaggedOrIncompleteMapsAreRejected) {
    EXPECT_THROW(model::Level::fromText("ragged", {"#####", "#@KL#", "####"}), std::invalid_argument);
    EXPECT_THROW(model::Level::fromText("no-lock", {"#####", "#@K.#", "#####"}), std::invalid_argument);
    EXPECT_THROW(model::Level::fromText("no-key", {"#####", "#@.L#", "#####"}), std::invalid_argument);
}
TEST(FactoryTests, HandMadeLevelsKeepTheirKnownRoutes) {
    const auto levels = factory::BuiltInLevelFactory().createLevels();
    using model::Direction;
    {
        model::GameModel game(levels[0]);
        for (int i = 0; i < 4; ++i) ASSERT_TRUE(game.move(Direction::Right));
        EXPECT_EQ(game.status(), model::GameStatus::Won);
    }
    {
        model::GameModel game(levels[1]);
        for (int i = 0; i < 5; ++i) ASSERT_TRUE(game.move(Direction::Right));
        EXPECT_EQ(game.status(), model::GameStatus::Won);
    }
    {
        model::GameModel game(levels[2]);
        const Direction route[] = {Direction::Up, Direction::Right, Direction::Down, Direction::Down, Direction::Left,
            Direction::Down, Direction::Right, Direction::Right, Direction::Right};
        for (auto direction : route) ASSERT_TRUE(game.move(direction));
        EXPECT_EQ(game.status(), model::GameStatus::Won);
    }
}
TEST(FactoryTests, DarkPitDemonstratesBothHoleLosses) {
    const auto levels = factory::BuiltInLevelFactory().createLevels();
    using model::Direction;
    {   // the key is pushed into the pit below the hall
        model::GameModel game(levels[1]);
        for (auto direction : {Direction::Right, Direction::Right, Direction::Right, Direction::Up, Direction::Right, Direction::Down})
            ASSERT_TRUE(game.move(direction));
        EXPECT_EQ(game.status(), model::GameStatus::Lost);
        EXPECT_FALSE(game.heartFell());
    }
    {   // the heart steps into the pit right above its start
        model::GameModel game(levels[1]);
        ASSERT_TRUE(game.move(Direction::Up));
        EXPECT_EQ(game.status(), model::GameStatus::Lost);
        EXPECT_TRUE(game.heartFell());
    }
}
