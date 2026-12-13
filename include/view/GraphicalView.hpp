#pragma once
#include "controller/UiAction.hpp"
#include "view/GameView.hpp"
#include "model/GameModel.hpp"
#include <raylib.h>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>
namespace dungeon::view {
// MVC view and Observer (ConcreteObserver): update() animates toward the model's new positions.
class GraphicalView final : public GameView {
public:
    // Clicked action plus the level index used by UiAction::SelectLevel.
    using Hit = std::pair<controller::UiAction, std::size_t>;
    explicit GraphicalView(const model::GameModel& model);
    void update() override;
    void draw() override;
    void setScreen(controller::Screen screen, int levelIndex, int levelCount);
    void setLevelNames(std::vector<std::string> names);
    Hit hitTest(Vector2 point) const;
    bool isAnimating() const;
private:
    void drawBackground() const;
    void drawMenu();
    void drawLevelSelect();
    void drawGame();
    void drawOverlay();
    void drawLevelCard(std::size_t index, Rectangle bounds);
    void drawButton(const char* label, Rectangle bounds, controller::UiAction action, Color color = {58, 104, 111, 255});
    void drawCell(int row, int col, float x, float y, float size) const;
    void drawHeart(Vector2 center, float size, float pulse, unsigned char alpha = 255) const;
    void drawKey(Vector2 center, float size, float pulse, unsigned char alpha = 255) const;
    void drawLock(Vector2 center, float size, bool opened) const;
    void drawTextCentered(const char* text, int y, int fontSize, Color color) const;
    Vector2 cellCenter(float row, float col, float size, Vector2 origin) const;
    const model::GameModel& model_;
    controller::Screen screen_{controller::Screen::MainMenu};
    int levelIndex_{0};
    int levelCount_{1};
    std::vector<std::string> levelNames_;
    std::vector<std::pair<Rectangle, Hit>> buttons_;
    float playerRow_{0}, playerCol_{0}, playerFromRow_{0}, playerFromCol_{0}, playerToRow_{0}, playerToCol_{0};
    float keyRow_{0}, keyCol_{0}, keyFromRow_{0}, keyFromCol_{0}, keyToRow_{0}, keyToCol_{0};
    double animationStarted_{0};
    static constexpr double AnimationSeconds = 0.15;
};
}
