#include "command/CommandHistory.hpp"
#include "command/MoveCommand.hpp"
#include "command/RestartCommand.hpp"
#include "command/UndoCommand.hpp"
#include "controller/GameController.hpp"
#include <gtest/gtest.h>
using namespace dungeon;
namespace {
model::Level simpleWin() { return model::Level::fromText("win", {"#######", "#@KL..#", "#######"}); }
model::Level simpleLoss() { return model::Level::fromText("loss", {"#######", "#@KO.L#", "#######"}); }
}
TEST(CommandTests, InvalidMovesNeverEnterHistory) {
    model::GameModel model(model::Level::fromText("blocked", {"#####", "#@K##", "#..L#", "#####"}));
    command::CommandHistory history;
    EXPECT_FALSE(history.execute(std::make_unique<command::MoveCommand>(model, model::Direction::Right)));
    EXPECT_EQ(history.size(), 0U);
    EXPECT_FALSE(command::UndoCommand(history).execute());
}
TEST(CommandTests, UndoRestoresExactMemento) {
    model::GameModel model(model::Level::fromText("undo", {"#######", "#@..KL#", "#######"}));
    command::CommandHistory history;
    ASSERT_TRUE(history.execute(std::make_unique<command::MoveCommand>(model, model::Direction::Right)));
    ASSERT_TRUE(history.execute(std::make_unique<command::MoveCommand>(model, model::Direction::Right)));
    ASSERT_TRUE(command::UndoCommand(history).execute());
    EXPECT_EQ(model.player(), (model::Position{1, 2}));
    EXPECT_EQ(model.moves(), 1U);
}
TEST(CommandTests, UndoAfterWinRestoresPlayingState) {
    controller::GameController game({simpleWin()}); game.handle(controller::UiAction::Play);
    ASSERT_TRUE(game.move(model::Direction::Right));
    ASSERT_EQ(game.model().status(), model::GameStatus::Won);
    ASSERT_TRUE(game.undo());
    EXPECT_EQ(game.model().status(), model::GameStatus::Playing);
    EXPECT_EQ(game.screen(), controller::Screen::Playing);
    EXPECT_EQ(game.model().key(), (model::Position{1, 2}));
}
TEST(CommandTests, UndoAfterLossRestoresPlayingState) {
    controller::GameController game({simpleLoss()}); game.handle(controller::UiAction::Play);
    ASSERT_TRUE(game.move(model::Direction::Right));
    ASSERT_EQ(game.model().status(), model::GameStatus::Lost);
    ASSERT_TRUE(game.undo());
    EXPECT_EQ(game.model().status(), model::GameStatus::Playing);
    EXPECT_EQ(game.model().key(), (model::Position{1, 2}));
}
TEST(CommandTests, UndoAfterHeartFallsRestoresPlayingState) {
    controller::GameController game({model::Level::fromText("heart", {"#######", "#@O.KL#", "#.....#", "#######"})});
    game.handle(controller::UiAction::Play);
    ASSERT_TRUE(game.move(model::Direction::Right));
    ASSERT_EQ(game.screen(), controller::Screen::Lost);
    ASSERT_TRUE(game.model().heartFell());
    ASSERT_TRUE(game.undo());
    EXPECT_EQ(game.screen(), controller::Screen::Playing);
    EXPECT_EQ(game.model().player(), (model::Position{1, 1}));
    EXPECT_FALSE(game.model().heartFell());
    EXPECT_EQ(game.model().moves(), 0U);
}
TEST(CommandTests, UndoRestartRestoresPreRestartStateWithoutRecursiveHistory) {
    controller::GameController game({model::Level::fromText("restart", {"#######", "#@..KL#", "#######"})});
    game.handle(controller::UiAction::Play); ASSERT_TRUE(game.move(model::Direction::Right));
    game.restart(); ASSERT_EQ(game.model().moves(), 0U);
    ASSERT_TRUE(game.undo());
    EXPECT_EQ(game.model().player(), (model::Position{1, 2}));
    EXPECT_EQ(game.model().moves(), 1U);
}
