#include "controller/GameController.hpp"
#include <gtest/gtest.h>
using namespace dungeon;
namespace {
model::Level winningLevel() { return model::Level::fromText("win", {"#######", "#@KL..#", "#######"}); }
model::Level losingLevel() { return model::Level::fromText("loss", {"#######", "#@KO.L#", "#######"}); }
model::Level walkingLevel() { return model::Level::fromText("walk", {"#######", "#@..KL#", "#######"}); }
}
TEST(ControllerTests, RestartAfterWinRestoresInitialState) {
    controller::GameController game({winningLevel()}); game.handle(controller::UiAction::Play);
    ASSERT_TRUE(game.move(model::Direction::Right)); ASSERT_EQ(game.model().status(), model::GameStatus::Won);
    game.restart();
    EXPECT_EQ(game.model().status(), model::GameStatus::Playing);
    EXPECT_EQ(game.model().player(), (model::Position{1, 1}));
    EXPECT_EQ(game.model().key(), (model::Position{1, 2}));
    EXPECT_EQ(game.model().moves(), 0U);
}
TEST(ControllerTests, RestartAfterLossRestoresInitialState) {
    controller::GameController game({losingLevel()}); game.handle(controller::UiAction::Play);
    ASSERT_TRUE(game.move(model::Direction::Right)); ASSERT_EQ(game.model().status(), model::GameStatus::Lost);
    game.restart();
    EXPECT_EQ(game.model().status(), model::GameStatus::Playing);
    EXPECT_EQ(game.model().key(), (model::Position{1, 2}));
    EXPECT_EQ(game.model().moves(), 0U);
}
TEST(ControllerTests, NextLevelStartsCleanAndClearsUndoHistory) {
    controller::GameController game({winningLevel(), walkingLevel()}); game.handle(controller::UiAction::Play);
    ASSERT_TRUE(game.move(model::Direction::Right)); ASSERT_EQ(game.screen(), controller::Screen::Won);
    game.handle(controller::UiAction::NextLevel);
    EXPECT_EQ(game.selectedLevel(), 1U);
    EXPECT_EQ(game.screen(), controller::Screen::Playing);
    EXPECT_EQ(game.model().moves(), 0U);
    EXPECT_EQ(game.model().player(), (model::Position{1, 1}));
    EXPECT_FALSE(game.undo());
}
TEST(ControllerTests, PauseAndResumeReturnToTheCorrectScene) {
    controller::GameController game({walkingLevel()}); game.handle(controller::UiAction::Play);
    game.handle(controller::UiAction::Pause); EXPECT_EQ(game.screen(), controller::Screen::Paused);
    game.handle(controller::UiAction::Resume); EXPECT_EQ(game.screen(), controller::Screen::Playing);
}
TEST(ControllerTests, LevelSelectStartsTheChosenLevel) {
    controller::GameController game({winningLevel(), losingLevel(), walkingLevel()});
    game.handle(controller::UiAction::LevelSelect); ASSERT_EQ(game.screen(), controller::Screen::LevelSelect);
    game.handle(controller::UiAction::SelectLevel, 2);
    EXPECT_EQ(game.selectedLevel(), 2U);
    EXPECT_EQ(game.screen(), controller::Screen::Playing);
    EXPECT_EQ(game.model().level().name(), "walk");
}
TEST(ControllerTests, SelectingAMissingLevelIsIgnored) {
    controller::GameController game({winningLevel(), walkingLevel()});
    game.handle(controller::UiAction::LevelSelect);
    game.handle(controller::UiAction::SelectLevel, 7);
    EXPECT_EQ(game.screen(), controller::Screen::LevelSelect);
    EXPECT_EQ(game.selectedLevel(), 0U);
}
TEST(ControllerTests, LevelNamesFollowLevelOrder) {
    controller::GameController game({winningLevel(), losingLevel(), walkingLevel()});
    EXPECT_EQ(game.levelNames(), (std::vector<std::string>{"win", "loss", "walk"}));
}
TEST(ControllerTests, HeartFallingIntoHoleShowsLostScreen) {
    controller::GameController game({model::Level::fromText("heart", {"######", "#.@O.#", "#K..L#", "######"})});
    game.handle(controller::UiAction::Play);
    ASSERT_TRUE(game.move(model::Direction::Right));
    EXPECT_EQ(game.screen(), controller::Screen::Lost);
    EXPECT_FALSE(game.move(model::Direction::Left));
}
