#include "app/Application.hpp"
#include "controller/GameController.hpp"
#include "controller/InputHandler.hpp"
#include "factory/BuiltInLevelFactory.hpp"
#include "factory/TextLevelFactory.hpp"
#include "view/GraphicalView.hpp"
#include <raylib.h>
#include <exception>
#include <stdexcept>
#include <utility>
#include <vector>
#include <iostream>
#ifndef DUNGEON_HEART_LEVELS_DIR
#define DUNGEON_HEART_LEVELS_DIR "levels"
#endif
namespace dungeon::app {
int Application::run(bool startInGame) const {
    try {
        std::vector<model::Level> levels;
        // Factory Method: level files first, built-in maps as the fallback.
        try { levels = factory::TextLevelFactory(DUNGEON_HEART_LEVELS_DIR).createLevels(); }
        catch (const std::exception& error) {
            std::cerr << "Level files unavailable, using built-in maps: " << error.what() << '\n';
            levels = factory::BuiltInLevelFactory().createLevels();
        }
        controller::GameController game(std::move(levels));
        SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
        InitWindow(1040, 740, "Dungeon Heart");
        if (!IsWindowReady()) throw std::runtime_error("Could not create the game window");
        SetExitKey(KEY_NULL);
        SetTargetFPS(60);
        view::GraphicalView view(game.model());
        game.model().attach(view); // Observer: the view subscribes to the model
        view.setLevelNames(game.levelNames());
        if (startInGame) game.handle(controller::UiAction::Play);
        controller::InputHandler input;
        while (!WindowShouldClose() && !game.shouldExit()) {
            input.process(game, view);
            view.setScreen(game.screen(), static_cast<int>(game.selectedLevel()), static_cast<int>(game.levelCount()));
            BeginDrawing();
            view.draw();
            EndDrawing();
        }
        CloseWindow();
    } catch (const std::exception& error) {
        if (IsWindowReady()) CloseWindow();
        std::cerr << "Dungeon Heart failed: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
}
