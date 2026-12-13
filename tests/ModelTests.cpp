#include "model/GameModel.hpp"
#include <gtest/gtest.h>
using namespace dungeon::model;
namespace {
Level straightLevel() { return Level::fromText("test", {"#######", "#@..KL#", "#######"}); }
Level pushWallLevel() { return Level::fromText("wall", {"#######", "#@K#L.#", "#######"}); }
Level holeLevel() { return Level::fromText("hole", {"#######", "#@KO.L#", "#######"}); }
Level lockLevel() { return Level::fromText("lock", {"#######", "#@KL..#", "#######"}); }
Level heartHoleLevel() { return Level::fromText("heart-hole", {"########", "#@O..KL#", "#......#", "########"}); }
struct CountObserver final : Observer { int calls{0}; void update() override { ++calls; } };
}
TEST(ModelTests, T1MoveOnFloor) {
    GameModel model(straightLevel());
    EXPECT_TRUE(model.move(Direction::Right));
    EXPECT_EQ(model.player(), (Position{1, 2}));
    EXPECT_EQ(model.moves(), 1U);
}
TEST(ModelTests, T2KeyCannotBePushedIntoWall) {
    GameModel model(pushWallLevel());
    const auto before = model.save();
    EXPECT_FALSE(model.move(Direction::Right));
    EXPECT_EQ(model.save().player, before.player);
    EXPECT_EQ(model.save().key, before.key);
    EXPECT_EQ(model.moves(), 0U);
}
TEST(ModelTests, T3PushingKeyIntoHoleLoses) {
    GameModel model(holeLevel());
    EXPECT_TRUE(model.move(Direction::Right));
    EXPECT_EQ(model.status(), GameStatus::Lost);
    EXPECT_FALSE(model.move(Direction::Right));
}
TEST(ModelTests, T4PushingKeyIntoLockWins) {
    GameModel model(lockLevel());
    EXPECT_TRUE(model.move(Direction::Right));
    EXPECT_EQ(model.status(), GameStatus::Won);
    EXPECT_FALSE(model.move(Direction::Right));
}
TEST(ModelTests, T6HeartWalkingIntoHoleLoses) {
    GameModel model(heartHoleLevel()); CountObserver observer; model.attach(observer);
    EXPECT_TRUE(model.move(Direction::Right));
    EXPECT_EQ(model.player(), (Position{1, 2}));
    EXPECT_EQ(model.status(), GameStatus::Lost);
    EXPECT_TRUE(model.heartFell());
    EXPECT_EQ(model.moves(), 1U);
    EXPECT_EQ(observer.calls, 1);
    EXPECT_FALSE(model.move(Direction::Down));
}
TEST(ModelTests, KeyFallingIntoHoleIsNotReportedAsHeartFall) {
    GameModel model(holeLevel());
    ASSERT_TRUE(model.move(Direction::Right));
    ASSERT_EQ(model.status(), GameStatus::Lost);
    EXPECT_FALSE(model.heartFell());
}
TEST(ModelTests, HeartCanWalkAroundHolesAndStillWin) {
    GameModel model(heartHoleLevel());
    for (Direction d : {Direction::Down, Direction::Right, Direction::Right, Direction::Right, Direction::Up, Direction::Right})
        ASSERT_TRUE(model.move(d));
    EXPECT_EQ(model.status(), GameStatus::Won);
    EXPECT_FALSE(model.heartFell());
}
TEST(ModelTests, HeartStillCannotWalkOntoLock) {
    GameModel model(Level::fromText("lock-wall", {"######", "#K.@L#", "######"}));
    EXPECT_FALSE(model.move(Direction::Right));
    EXPECT_EQ(model.player(), (Position{1, 3}));
    EXPECT_EQ(model.status(), GameStatus::Playing);
}
TEST(ModelTests, T5ObserverIsNotifiedOnceForValidMove) {
    GameModel model(straightLevel()); CountObserver observer; model.attach(observer);
    EXPECT_TRUE(model.move(Direction::Right));
    EXPECT_EQ(observer.calls, 1);
}
TEST(ModelTests, InvalidMoveDoesNotNotifyObserver) {
    GameModel model(pushWallLevel()); CountObserver observer; model.attach(observer);
    EXPECT_FALSE(model.move(Direction::Right));
    EXPECT_EQ(observer.calls, 0);
}
TEST(ModelTests, RestartRestoresInitialSnapshot) {
    GameModel model(straightLevel());
    model.move(Direction::Right); model.move(Direction::Right);
    model.restart();
    EXPECT_EQ(model.player(), (Position{1, 1}));
    EXPECT_EQ(model.key(), (Position{1, 4}));
    EXPECT_EQ(model.moves(), 0U);
    EXPECT_EQ(model.status(), GameStatus::Playing);
}
