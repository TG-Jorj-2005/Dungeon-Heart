#include "controller/InputHandler.hpp"
namespace dungeon::controller {
void InputHandler::process(GameController& controller, view::GraphicalView& view) const {
    for (int key = GetKeyPressed(); key != 0; key = GetKeyPressed()) {
        const Screen screen = controller.screen();
        if (key == KEY_ESCAPE) {
            if (screen == Screen::Playing) controller.handle(UiAction::Pause);
            else if (screen == Screen::Paused) controller.handle(UiAction::Resume);
            else if (screen == Screen::LevelSelect) controller.handle(UiAction::Back);
            continue;
        }
        const bool inGame = screen == Screen::Playing || screen == Screen::Won || screen == Screen::Lost;
        if (inGame && key == KEY_R) controller.restart();
        else if (inGame && (key == KEY_U || (key == KEY_Z && (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL))))) controller.undo();
        else if (screen == Screen::Playing && !view.isAnimating()) {
            if (key == KEY_W || key == KEY_UP) controller.move(model::Direction::Up);
            else if (key == KEY_S || key == KEY_DOWN) controller.move(model::Direction::Down);
            else if (key == KEY_A || key == KEY_LEFT) controller.move(model::Direction::Left);
            else if (key == KEY_D || key == KEY_RIGHT) controller.move(model::Direction::Right);
        }
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        const auto [action, level] = view.hitTest(GetMousePosition());
        controller.handle(action, level);
    }
    if (WindowShouldClose()) controller.handle(UiAction::Exit);
}
}
